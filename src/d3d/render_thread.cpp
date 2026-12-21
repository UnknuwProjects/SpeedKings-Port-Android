// The Vulkan backend on a thread of its own. The title's render thread records each call with what the console
// takes at call time (state changes, resource headers, indices, rects) and goes on; vertex, texture and surface memory
// are read when the draw runs, as the console's GPU reads them after the call returns. The XDK's fences, busy checks
// and locks wait for that.
#include <arm_neon.h>
#include <pthread.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "common/loading.h"
#include "common/ui_tick.h"
#include "core/diag.h"
#include "core/log.h"
#include "gpu/backend.h"
#include "gpu/shaders.h"
#include "gpu/texture.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace gpu {

namespace {

// commands handed over at once, so the render thread keeps close behind and a wait is short
constexpr uint32_t kBatchCommands = 64;

// resource headers the render thread reads: common, data, lock, format, size
constexpr uint32_t kHeaderBytes = 20;
constexpr uint32_t kHeaderSlot = 32;
constexpr uint32_t kHeaderRing = 32u << 20;  // guest memory for header + texture-data copies; renewed after half a ring

enum class WaitFor : uint8_t { ReadBack, Resource, Fence, Flush, Copy, Frame, Count };

enum class Op : uint8_t {
    State, Draw, Clear, Copy, Present, RePresent, Sync, RecordLate, Flush, Gamma, ClearReport, GetReport
};

struct Cmd {
    Op op;
    uint32_t a = 0;
    uint32_t b = 0;
    uint32_t c = 0;
    uint32_t d = 0;
    float f = 0;
    // data and size: bytes in Batch::bytes
    uint32_t data = 0;
    uint32_t size = 0;
    // index in Batch::vs / ps: the shader changed
    int32_t vs = -1;
    int32_t ps = -1;
    Surface s1;
    Surface s2;
};

struct Batch {
    uint64_t id = 0;
    std::vector<Cmd> cmds;
    std::vector<uint8_t> bytes;
    std::vector<std::shared_ptr<VertexShader>> vs;
    std::vector<std::shared_ptr<PixelShader>> ps;
};

// the plain data in State, around its shader pointers and the resource headers (sent as copies); of the transforms only
// view, projection, texture and world are drawn with, of the simple render states only those native/vulkan.cpp and
// MakePixelKey read: alpha test to depth offset, the combiner constants and the final combiner constants
struct Range {
    size_t off;
    size_t len;
};
size_t At(const State& s, const void* p) {
    return size_t(static_cast<const uint8_t*>(p) - reinterpret_cast<const uint8_t*>(&s));
}
// bytes of the simple render states from method first to method last
size_t SimpleBytes(uint32_t first, uint32_t last) { return size_t(last - first) + sizeof(uint32_t); }
std::vector<Range> StateRanges() {
    static const State s;
    return {
        {At(s, &s.simple[kMAlphaTestEnable >> 2]), SimpleBytes(kMAlphaTestEnable, kMDepthOffset)},
        {At(s, &s.simple[kMPsConstant0 >> 2]), SimpleBytes(kMPsConstant0, kMPsAlphaOutputs - 4)},
        {At(s, &s.simple[kMPsFinalConstant0 >> 2]), SimpleBytes(kMPsFinalConstant0, kMPsFinalConstant1)},
        {At(s, &s.rs), At(s, &s.textures) - At(s, &s.rs)},
        {At(s, &s.index_buffer), At(s, &s.vs) - At(s, &s.index_buffer)},
        {At(s, &s.vsc), At(s, &s.rt) - At(s, &s.vsc)},
        {At(s, &s.scissor_count), At(s, &s.transforms) - At(s, &s.scissor_count)},
        {At(s, &s.transforms[2]), 2 * sizeof(s.transforms[0])},
        {At(s, &s.transforms[16]), 4 * sizeof(s.transforms[0])},
        {At(s, &s.transforms[256]), sizeof(s.transforms[0])},
        {At(s, &s.material), sizeof(State) - At(s, &s.material)},
    };
}

// equal bytes, 16 at a time: most of the state is compared on every draw
bool Same(const uint8_t* a, const uint8_t* b, size_t n) {
    size_t i = 0;
    uint8x16_t diff = vdupq_n_u8(0);
    for (; i + 16 <= n; i += 16) diff = vorrq_u8(diff, veorq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
    if (vmaxvq_u8(diff)) return false;
    return i == n || !std::memcmp(a + i, b + i, n - i);
}

constexpr size_t kPiece = 64;  // bytes compared and sent at once

// equal 64 byte pieces, the scan over the state on every draw
bool SamePiece(const uint8_t* a, const uint8_t* b) {
    uint8x16_t diff = vdupq_n_u8(0);
    for (size_t i = 0; i < kPiece; i += 16) diff = vorrq_u8(diff, veorq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
    return vmaxvq_u8(diff) == 0;
}

using Clock = std::chrono::steady_clock;
uint64_t Ns(Clock::time_point t) {
    return uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - t).count());
}

class Threaded final : public Backend {
public:
    explicit Threaded(std::unique_ptr<Backend> inner) : inner_(std::move(inner)), ranges_(StateRanges()) {
        ring_ = mem::AllocSystem(kHeaderRing, 64);
        tick_header_ = mem::AllocSystem(64, 64);  // pinned front header for overlay ticks
        cur_ = NewBatch();
        std::thread([this] { Run(); }).detach();
        ticker_ = std::thread([this] { TickLoop(); });
    }
    ~Threaded() override {
        ticker_stop_ = true;
        if (ticker_.joinable()) ticker_.join();
        {
            std::lock_guard lock(m_);
            stop_ = true;
        }
        cv_.notify_all();
        std::unique_lock lock(m_);
        // at exit the worker may be gone mid-batch: then the inner backend is left, not freed under it
        if (!done_cv_.wait_for(lock, std::chrono::milliseconds(500), [&] { return exited_; })) (void)inner_.release();
    }

    bool Init(uint32_t width, uint32_t height) override { return inner_->Init(width, height); }

    void Draw(const State& s, uint32_t prim, uint32_t start, uint32_t count, const uint8_t* indices) override {
        auto t = Clock::now();
        MarkEverWritten(s.rt);  // before SendState, so its header is never snapshotted
        MarkEverWritten(s.zs);  // depth data aliased as colour must keep its guest address too
        SendState(s);
        Cmd c{Op::Draw};
        c.a = prim;
        c.b = start;
        c.c = count;
        if (indices) {
            c.d = 1;
            c.data = Put(indices, size_t(count) * 2);
        }
        cur_->cmds.push_back(c);
        for (uint32_t tex : s.textures) Use(tex);
        for (uint32_t pal : s.palettes) Use(pal);
        for (const auto& st : s.streams) Use(st.vb);
        Use(s.rt.header);
        Use(s.zs.header);
        Written(s.rt);
        if (cur_->cmds.size() >= kBatchCommands) Submit();
        g_perf_capture_ns += Ns(t);
    }

    void Clear(const State& s, uint32_t count, const uint8_t* rects, uint32_t flags, uint32_t color, float z,
               uint32_t stencil) override {
        auto t = Clock::now();
        MarkEverWritten(s.rt);
        MarkEverWritten(s.zs);
        SendState(s);
        Cmd c{Op::Clear};
        c.a = count;
        c.b = flags;
        c.c = color;
        c.d = stencil;
        c.f = z;
        if (count && rects) {
            c.data = Put(rects, size_t(count) * 16);
            c.size = count * 16;
        }
        cur_->cmds.push_back(c);
        Use(s.rt.header);
        Use(s.zs.header);
        if (flags & kClearTarget) Written(s.rt);
        g_perf_capture_ns += Ns(t);
    }

    // rects and points are taken now; the copy itself, CPU or GPU, runs in order like the console's
    void Copy(const Surface& src, const Surface& dst, uint32_t count, uint32_t src_rects,
              uint32_t dst_points) override {
        auto t = Clock::now();
        Cmd c{Op::Copy};
        c.a = count;
        // guest rect/point arrays through ReadSafe (0.1.13 audit): unreadable = whole-surface copy
        auto scratch_guest = [&](uint32_t va, uint32_t n) -> uint32_t {
            if (!count || !va || n > (1u << 20)) return 0;
            std::vector<uint8_t> buf(n);
            if (!mem::ReadSafe(va, buf.data(), n)) {
                LOG_FIRST(16, "render thread: unreadable copy rects %08X dropped", va);
                return 0;
            }
            return Scratch(buf.data(), n);
        };
        c.b = scratch_guest(src_rects, count * 16);
        c.c = scratch_guest(dst_points, count * 8);
        MarkEverWritten(dst);  // before Header(dst), so it is never snapshotted
        c.s1 = src;
        c.s1.header = Header(src.header, "copy-src");
        c.s2 = dst;
        c.s2.header = Header(dst.header, "copy-dst");
        cur_->cmds.push_back(c);
        Use(src.header);
        Use(dst.header);
        Written(dst);
        g_perf_capture_ns += Ns(t);
    }

    void Present(const Surface& front) override {
        frame_gen_++;
        if (frame_gen_ % 300 == 0 && (snap_hash_calls_ || snap_copy_calls_)) {
            LOGI("texsnap: 300 presents hashed %.2f MB in %llu, copied %.2f MB in %llu, palette %llu calls %llu hashed, "
                 "header %llu calls %llu memo hits, use %llu skipped",
                 snap_hashed_bytes_ / 1048576.0, (unsigned long long)snap_hash_calls_,
                 snap_copied_bytes_ / 1048576.0, (unsigned long long)snap_copy_calls_,
                 (unsigned long long)pal_calls_, (unsigned long long)pal_hash_calls_,
                 (unsigned long long)hdr_calls_, (unsigned long long)hdr_memo_hits_,
                 (unsigned long long)use_skips_);
            snap_hashed_bytes_ = snap_copied_bytes_ = snap_hash_calls_ = snap_copy_calls_ = 0;
            pal_calls_ = pal_hash_calls_ = 0;
            hdr_calls_ = hdr_memo_hits_ = use_skips_ = 0;
        }
        auto t = Clock::now();
        Cmd c{Op::Present};
        MarkEverWritten(front);
        c.s1 = front;
        c.s1.header = Header(front.header, "front");
        {
            // the front an overlay tick re-presents while the guest
            // loads; its header copy is pinned outside the ring, which
            // a long load could otherwise wrap over
            std::lock_guard lock(front_m_);
            last_front_ = c.s1;
            if (tick_header_ && c.s1.header) {
                std::memcpy(kernel::HostPtr(tick_header_), kernel::HostPtr(c.s1.header), kHeaderBytes);
                last_front_.header = tick_header_;
            }
            have_front_ = c.s1.header != 0;
            last_present_ms_ = NowMs();
        }
        cur_->cmds.push_back(c);
        Use(front.header);
        uint64_t id = Submit();
        g_perf_capture_ns += Ns(t);
        // the title records one frame while the one before it draws
        Wait(last_present_, WaitFor::Frame, nullptr);
        last_present_ = id;
    }

    void Sync(uint32_t data, uint32_t) override { ReadBack(data, false); }

    void SyncLate(uint32_t data) override {
        if (!inner_->DeliverLate(data)) {
            if (diag::Perf()) {
                LOG_FIRST(16, "render thread: no finished copy of %08X for a NOOVERWRITE lock, reading it back now", data);
            }
            written_.insert(data);
            ReadBack(data, true);
        }
        Cmd c{Op::RecordLate};
        c.a = data;
        cur_->cmds.push_back(c);
    }

    void Flush() override {
        cur_->cmds.push_back(Cmd{Op::Flush});
        Wait(Submit(), WaitFor::Flush, "flush");
    }

    void SetGamma(const uint8_t* ramp) override {
        Cmd c{Op::Gamma};
        c.data = Put(ramp, 768);
        cur_->cmds.push_back(c);
    }

    void ClearReport() override { cur_->cmds.push_back(Cmd{Op::ClearReport}); }
    void GetReport(uint32_t report) override {
        Cmd c{Op::GetReport};
        c.a = report;
        cur_->cmds.push_back(c);
    }

    uint32_t Fence() override { return uint32_t(cur_->id); }
    bool FencePending(uint32_t fence) override { return fence > done_.load(); }
    void WaitFence(uint32_t fence) override { Wait(fence, WaitFor::Fence, "fence"); }
    bool Busy(uint32_t resource) override {
        auto it = last_use_.find(resource);
        return it != last_use_.end() && it->second > done_.load();
    }
    void WaitResource(uint32_t resource) override {
        auto it = last_use_.find(resource);
        if (it != last_use_.end()) Wait(it->second, WaitFor::Resource, "resource");
    }

private:
    Batch* NewBatch() {
        Batch* b;
        {
            std::lock_guard lock(m_);
            if (free_.empty()) {
                b = new Batch;
            } else {
                b = free_.back();
                free_.pop_back();
            }
        }
        b->id = ++next_id_;
        return b;
    }

    uint32_t Put(const void* p, size_t n) {
        size_t at = (cur_->bytes.size() + 3) & ~size_t(3);
        cur_->bytes.resize(at + n);
        std::memcpy(cur_->bytes.data() + at, p, n);
        return uint32_t(at);
    }

    void ReadBack(uint32_t data, bool late) {
        // only surfaces the GPU wrote since the last read-back hold anything newer than guest memory
        if (!written_.erase(data)) return;
        written_cache_valid_ = false;  // the next Written() must really insert again
        (late ? g_perf_sync_late : g_perf_sync_block)++;
        if (diag::Perf() && logged_.insert(uint64_t(data) << 1 | (late ? 1 : 0)).second) {
            const char* why = late ? "a NOOVERWRITE lock without a finished copy" : "a lock / BlockOnResource";
            LOGI("render thread: read-back of %08X for %s", data, why);
        }
        Cmd c{Op::Sync};
        c.a = data;
        cur_->cmds.push_back(c);
        Wait(Submit(), WaitFor::ReadBack, "read-back");
    }

    // bytes the render thread reads through a guest address, in the header ring
    uint32_t Scratch(const void* p, uint32_t n) {
        uint32_t size = (n + kHeaderSlot - 1) & ~(kHeaderSlot - 1);
        if (ring_pos_ % kHeaderRing + size > kHeaderRing) ring_pos_ += kHeaderRing - ring_pos_ % kHeaderRing;
        uint32_t at = ring_ + uint32_t(ring_pos_ % kHeaderRing);
        ring_pos_ += size;
        std::memcpy(kernel::HostPtr(at), p, n);
        return at;
    }

    // Guest bytes readable in place: the physical windows are mapped
    // whole, so a texture there needs no ReadSafe copy (a syscall and a
    // full copy) before hashing. Anything else falls back to ReadSafe.
    static const uint8_t* DirectPtr(uint32_t va, uint32_t n) {
        for (uint32_t base : {mem::kMirrorBase, mem::kContiguousBase, mem::kWriteCombineBase})
            if (va >= base && uint64_t(va - base) + n <= mem::kPhysicalSize)
                return static_cast<const uint8_t*>(kernel::HostPtr(va));
        return nullptr;
    }

    // Cheap change probe over spread 32-byte blocks: catches a guest
    // rewrite of a texture/palette without hashing megabytes per draw.
    // A change hiding between blocks is caught by the periodic full
    // hash in Header(), at most 16 frames later.
    static uint64_t SampleHash(const uint8_t* src, uint32_t total) {
        if (total <= 512) return Hash(src, total) | 1;
        uint64_t h = 1469598103934665603ull ^ total;
        for (uint32_t i = 0; i < 16; i++) {
            uint32_t off = uint32_t((uint64_t(total - 32) * i) / 15);
            h = Hash(src + off, 32, h);
        }
        return h | 1;
    }

    // Frames until a stable texture's next scheduled full hash:
    // small textures ramp 1 -> 2 -> 4 -> 8 -> 16 as unchanged full
    // hashes accumulate, large ones stay at the 16 they already
    // had. The gap is spread by header (half to full interval) so
    // ~80 headers that all went stable in the same race section do
    // not come due on the same frame.
    static uint64_t CheckGap(uint32_t total, uint32_t stable, uint32_t header) {
        uint64_t interval = 16;
        if (total <= (128u << 10)) {
            uint32_t shift = stable > 1 ? stable - 1 : 0;
            interval = shift >= 4 ? 16 : 1ull << shift;
        }
        if (interval == 1) return 1;
        // splitmix64 of the header: heap headers arrive in aligned
        // runs whose low bits repeat, which bunched due hashes onto
        // one frame when the spread was header>>4 (host test)
        // stable in the seed too: a fixed per-header gap kept the
        // phases a common start gave them and due hashes still
        // bunched (host test); varying the gap each cycle diffuses
        uint64_t z = uint64_t(header) + uint64_t(stable) * 0x9E3779B97F4A7C15ull;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return interval / 2 + 1 + ((z ^ (z >> 31)) % (interval / 2));
    }

    // one census line per excluded/included class, so a device log names
    // any surface the snapshot still cannot cover (remaining rainbow)
    void SnapCensus(const char* why, uint32_t type, const TextureDesc& d, uint32_t total) {
        uint64_t key = Hash(why, std::strlen(why)) ^ (uint64_t(type) << 48) ^ (uint64_t(d.format) << 40) ^
                       (uint64_t(d.width) << 24) ^ (uint64_t(d.height) << 12) ^ (uint64_t(d.levels) << 1) ^
                       (d.linear ? 1 : 0);
        // render-target exclusions and reused-VA inclusions are
        // per-VA: name each allocation the pool recycled
        if (std::strstr(why, "render-target") || std::strstr(why, "reused-va")) key ^= uint64_t(d.data) << 8;
        if (snap_census_.size() >= 256 || !snap_census_.insert(key).second) return;
        LOGI("texsnap: %s type %05X fmt %02X %ux%u levels %u linear %d total %u data %08X", why, type, d.format,
             d.width, d.height, d.levels, d.linear ? 1 : 0, total, d.data);
    }

    // A header as it is now. The console's push buffer takes a texture's format and address, and a surface's or vertex
    // buffer's address, when they are set; the title points the same header elsewhere before the GPU gets there.
    uint32_t Header(uint32_t header, const char* what = "state", uint64_t* hash_out = nullptr) {
        if (hash_out) *hash_out = 0;
        if (!header || !ring_) return header;
        hdr_calls_++;
        // 0.1.13: a stale/garbage header in state (fault 0x1838434 in Clear ->
        // SendState) must not fault the host; unreadable = no resource.
        // One ReadSafe for the whole header; the 12-byte retry keeps
        // vertex/index/palette headers at a heap end readable.
        uint8_t now[kHeaderBytes] = {};
        bool full = mem::ReadSafe(header, now, kHeaderBytes);
        if (!full && !mem::ReadSafe(header, now, 12)) {
            LOG_FIRST(16, "render thread: unreadable %s header %08X dropped", what, header);
            return 0;
        }
        uint32_t first;
        std::memcpy(&first, now, 4);
        const uint32_t type = first & 0x70000;  // 0 vertex, 0x10000 index, 0x30000 palette, 0x40000 texture, 0x50000 surface
        if (!full && !(type < 0x20000 || type == 0x30000)) {
            LOG_FIRST(16, "render thread: unreadable %s header %08X dropped", what, header);
            return 0;
        }
        Recent<HeaderCopy>& r = recent_headers_[(header >> 3) & 63];
        HeaderCopy& c = r.key == header ? *r.value : headers_[header];
        r = {header, &c};
        const bool same_header = c.made && !std::memcmp(c.bytes, now, kHeaderBytes);
        const bool ring_fresh = c.made && ring_pos_ - c.made < kHeaderRing / 2;
        // Same header again: the recorded copy stands only after the
        // sampled change probe below passes -- the guest can rewrite
        // texture/palette bytes mid-frame under an unchanged header,
        // and the 0.1.27 per-frame memo served those stale bytes
        // (rainbow regression). Non-resource headers return at once.
        if (same_header && ring_fresh && type != 0x30000 && type != 0x40000 && type != 0x50000) return c.at;

        // A palette's colours are taken now, beside its header: the guest
        // cycles four header slots over one colour buffer and rewrites the
        // buffer for the next palette, so reading the colours when the draw
        // executes can decode a P8 texture with another palette entirely
        // (rainbow ground/wall). The header copy's Data points at the
        // snapshot in the ring. Fast hash in place, copy only on change:
        // the old byte-at-a-time FNV over 4 stages x every draw was a
        // large slice of the 0.1.26 frame time.
        uint8_t colours[1024];
        const uint8_t* colours_src = nullptr;
        uint64_t palette_hash = 0;
        bool palette = type == 0x30000;
        if (palette) {
            pal_calls_++;
            uint32_t data;
            std::memcpy(&data, now + 4, 4);
            uint32_t va = mem::VirtualFromPhysical(data & 0x0FFFFFFFu);
            colours_src = va ? DirectPtr(va, sizeof(colours)) : nullptr;
            if (!colours_src && va && mem::ReadSafe(va, colours, sizeof(colours))) colours_src = colours;
            if (!colours_src) {
                palette = false;
            } else if (same_header && ring_fresh && c.palette_hash) {
                // Exact compare against this header's own snapshot
                // (its ring header copy's Data): a mid-frame rewrite
                // of the colour buffer, even one hiding between
                // sample-probe blocks, differs somewhere in the
                // 1 KB and falls through to the full hash below.
                // memcmp over 1 KB is far cheaper than the serial
                // 128-bit-multiply hash plus sample probe this ran
                // on every palette stage of every draw (0.1.31).
                uint32_t snap_va;
                std::memcpy(&snap_va, static_cast<const uint8_t*>(kernel::HostPtr(c.at)) + 4, 4);
                if (snap_va && !std::memcmp(colours_src, kernel::HostPtr(snap_va), sizeof(colours))) {
                    c.data_gen = frame_gen_;
                    if (hash_out) *hash_out = c.palette_hash;
                    return c.at;
                }
            }
            if (palette) {
                palette_hash = Hash(colours_src, sizeof(colours)) | 1;
                pal_hash_calls_++;
            }
        }

        // A texture's bytes are taken now, beside its header, the same
        // way palette colours are: texture data read when the draw
        // executes, a frame later, can be bytes the guest rewrote for
        // another texture -- wrong bytes under the recorded format
        // decode as vivid rainbow noise.
        // Swizzled, compressed and P8 textures are snapshotted; the
        // linear class is not. A snapshot replaces the header's Data
        // with a ring address, and the backend finds a render target
        // (and its texture cache entry) by the guest data address, so
        // snapshotting a surface the GPU rendered into forces the
        // stale guest-memory decode instead of the rendered image.
        // Linear textures are exactly that surface class (render
        // targets, the YUY2 video tiles), and ever_written_ cannot
        // cover every writer (copy sources, overlay/video surfaces),
        // so the class stays out whole: snapshotting it regressed the
        // rainbow twice (0.1.27, and 0.1.29 with the ever_written_
        // guard), while excluding it (0.1.26, 0.1.28) mostly healed.
        // The bytes themselves decode identically either way -- same
        // pitch, same TotalSize, verbatim copy -- so this is the
        // address identity, not the format decode. ever_written_,
        // marked at record time for every draw/clear/copy/present
        // target before its header is taken, additionally keeps
        // GPU-written swizzled/surface data out -- but only at the
        // shape that was rendered into: the streaming pool reuses
        // those VAs for diffuse textures of other shapes, and
        // excluding those read foreign level-0 bytes a frame late
        // (0.1.42 log: DXT1 128x64 at a photo surface's VA).
        // Change detection is a sampled probe per call plus a full
        // hash on a per-header schedule. Small textures (the P8
        // class included) used to full-hash every frame: the 0.1.31
        // race log shows ~80 distinct small headers bound per frame,
        // ~2 MB hashed per frame, copied almost nothing -- every
        // hash came back unchanged. A header whose full hash keeps
        // coming back unchanged now backs off (gap 1, 2, 4, 8, then
        // 9-16 frames, spread by header so the due hashes do not
        // land on one frame); a sample-probe miss still full-hashes
        // on the spot, so a mid-frame rewrite is caught the same
        // call unless it hides between the probe's blocks, which
        // the scheduled full hash then catches within 16 frames --
        // the bound large textures already had. Any change resets
        // the schedule to next frame.
        uint64_t data_hash = 0;
        uint64_t data_sample = 0;
        uint32_t snapshot_va = 0;
        bool tex_snapshot = false;
        if (type == 0x40000 || type == 0x50000) {
            uint32_t w[5];
            std::memcpy(w, now, sizeof(w));
            TextureDesc d;
            if (!DescribeHeader(w, d) || !d.data) {
                SnapCensus("excluded undescribed", type, d, 0);
            } else if (Format(d.format).depth) {
                SnapCensus("excluded depth", type, d, TotalSize(d));
            } else {
                uint32_t total = TotalSize(d);
                if (!total || total > (2u << 20)) {
                    SnapCensus("excluded too-large", type, d, total);
                } else if (d.linear) {
                    SnapCensus("excluded linear", type, d, total);
                } else if (auto written = ever_written_.find(d.data);
                           written != ever_written_.end() && !Format(d.format).compressed &&
                           RenderTargetShapeMatches(written->second, d)) {
                    SnapCensus("excluded render-target", type, d, total);
                } else {
                    // a VA the GPU once rendered into, now carrying a
                    // texture of another shape: the pool reused the
                    // allocation, so its bytes snapshot like any
                    // other texture instead of being read a frame
                    // late from guest memory (foreign level 0)
                    if (ever_written_.count(d.data)) SnapCensus("included reused-va", type, d, total);
                    if (type == 0x50000) SnapCensus("included surface", type, d, total);
                    std::vector<uint8_t> fallback;
                    const uint8_t* src = DirectPtr(d.data, total);
                    if (!src) {
                        fallback.resize(total);
                        if (mem::ReadSafe(d.data, fallback.data(), total)) src = fallback.data();
                    }
                    if (!src) {
                        SnapCensus("excluded unreadable", type, d, total);
                    } else {
                        data_sample = SampleHash(src, total);
                        // 0.1.42: a snapshot taken while the guest was
                        // still streaming can hold foreign level-0
                        // bytes; force a fresh copy every ~600 frames
                        // so it self-heals instead of persisting.
                        const bool snap_stale = frame_gen_ - c.snap_gen > 600;
                        if (same_header && ring_fresh && c.data_hash && c.data_sample == data_sample &&
                            frame_gen_ < c.next_check_gen && !snap_stale) {
                            c.data_gen = frame_gen_;
                            if (hash_out) *hash_out = c.data_hash;
                            return c.at;
                        }
                        data_hash = Hash(src, total) | 1;
                        {  // PROBE 0.1.49: same guest VA+shape, new content
                           // hash = pool reuse / streaming rewrite; authored
                           // textures stay stable. Separates foreign-byte
                           // classes in one session log.
                            static std::unordered_map<uint64_t, uint64_t> va_hash;
                            static uint32_t va_logged = 0;
                            uint64_t vkey = (uint64_t(d.data) << 32) ^ (uint64_t(d.format) << 24) ^
                                            (uint64_t(d.width) << 12) ^ d.height;
                            auto vit = va_hash.find(vkey);
                            if (vit == va_hash.end()) {
                                if (va_hash.size() < 8192) va_hash[vkey] = data_hash;
                            } else if (vit->second != data_hash) {
                                if (va_logged < 512) {
                                    va_logged++;
                                    LOGI("probe: texva149 va %08X fmt %02X %ux%u hash %016llX -> %016llX gen %llu",
                                         d.data, d.format, d.width, d.height,
                                         (unsigned long long)vit->second, (unsigned long long)data_hash,
                                         (unsigned long long)frame_gen_);
                                }
                                vit->second = data_hash;
                            }
                        }
                        snap_hashed_bytes_ += total;
                        snap_hash_calls_++;
                        if (same_header && ring_fresh && c.data_hash == data_hash && !snap_stale) {
                            c.data_sample = data_sample;
                            c.check_gen = frame_gen_;
                            c.stable++;
                            c.next_check_gen = frame_gen_ + CheckGap(total, c.stable, header);
                            c.data_gen = frame_gen_;
                            if (hash_out) *hash_out = data_hash;
                            return c.at;
                        }
                        uint64_t key = data_hash ^ (uint64_t(d.data) << 1) ^ total;
                        auto hit = snap_cache_.find(key);
                        // Cache-hit age limit is a quarter ring, not
                        // half: the rebuilt header copy gets a fresh
                        // half-ring freshness window (ring_fresh), so
                        // a hit aged just under half a ring could be
                        // served until its snapshot bytes were already
                        // overwritten by ring churn -- foreign level 0
                        // that no guest-hash check ever re-verifies,
                        // and each hit refreshed snap_gen so the
                        // 600-frame resnapshot never fired. Quarter +
                        // half stays inside the full ring with margin.
                        if (!snap_stale && hit != snap_cache_.end() && hit->second.hash == data_hash &&
                            hit->second.data == d.data && hit->second.total == total &&
                            ring_pos_ - hit->second.made < kHeaderRing / 4) {
                            snapshot_va = hit->second.va;
                        } else {
                            snapshot_va = Scratch(src, total);
                            // Identity from the copied bytes, not the
                            // guest bytes hashed before the copy: a
                            // rewrite between hash and copy otherwise
                            // caches foreign bytes under the authored
                            // hash for good (0.1.49 glyph ground).
                            const uint8_t* ring = static_cast<const uint8_t*>(kernel::HostPtr(snapshot_va));
                            data_hash = Hash(ring, total) | 1;
                            data_sample = SampleHash(ring, total);
                            snap_copied_bytes_ += total;
                            snap_copy_calls_++;
                            if (snap_cache_.size() > 16384) snap_cache_.clear();
                            snap_cache_[key] = {data_hash, d.data, total, snapshot_va, ring_pos_};
                        }
                        tex_snapshot = true;
                        // PROBE 0.1.52: join guest header + data VA to
                        // the content hash the backend logs
                        // (texprobe150/texbind152). The 0.1.51 rainbow
                        // carriers (DXT1 c0=0, sat 68-76, no archive
                        // match) could not be named: texprobe carried
                        // only the snapshot ring VA. Deduped by
                        // header+hash, capped.
                        {
                            static std::unordered_set<uint64_t> seen_rec;
                            uint64_t rkey = data_hash ^ (uint64_t(header) << 1);
                            if (seen_rec.size() < 1024 && seen_rec.insert(rkey).second) {
                                LOGI("probe: texrec152 header %08X data %08X fmt %02X %ux%u levels %u linear %d "
                                     "pitch %u hash %016llX everwritten %d",
                                     header, d.data, d.format, d.width, d.height, d.levels, d.linear ? 1 : 0,
                                     d.pitch, (unsigned long long)data_hash,
                                     ever_written_.count(d.data) ? 1 : 0);
                                // PROBE 0.1.53: raw header words + first/last
                                // bytes of a DXT1 chain at first registration.
                                // 0.1.52 named the carriers (uniq 54-57, c0=0,
                                // alpha0 ~37%, guest bytes already foreign at
                                // first bind, pool-contiguous with authored
                                // neighbours); the byte pattern separates
                                // 32-bit colour data, text/float data and a
                                // torn DXT stream in one log.
                                if (d.format == 0x0C && total >= 64) {
                                    char head[97], tail[97];
                                    for (int i = 0; i < 32; i++) {
                                        std::snprintf(head + i * 3, 4, "%02X ", src[i]);
                                        std::snprintf(tail + i * 3, 4, "%02X ", src[total - 32 + i]);
                                    }
                                    LOGI("probe: texdump153 header %08X data %08X %ux%u total %u hdr %08X %08X %08X "
                                         "%08X %08X head %s tail %s",
                                         header, d.data, d.width, d.height, total, w[0], w[1], w[2], w[3], w[4],
                                         head, tail);
                                    // PROBE 0.1.54: name the carrier class
                                    // directly (BGRA32 in a DXT1 allocation)
                                    // and any ever-written range it overlaps.
                                    if (LooksLike32bppPixels(src, total))
                                        LOGI("probe: tex32bpp154 header %08X data %08X %ux%u total %u alphaFF %u",
                                             header, d.data, d.width, d.height, total,
                                             AlphaFfPermille(src, total));
                                    for (auto& r : ever_ranges_)
                                        if (RangesOverlap(d.data, d.data + total, r.first, r.second))
                                            LOGI("probe: overlap154 header %08X data %08X total %u range %08X-%08X",
                                                 header, d.data, total, r.first, r.second);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (!palette && !tex_snapshot && same_header && ring_fresh && !c.palette_hash && !c.data_hash) {
            c.data_gen = frame_gen_;
            return c.at;
        }
        std::memcpy(c.bytes, now, kHeaderBytes);  // cache compares guest bytes
        if (palette) {
            uint32_t snapshot = Scratch(colours_src, sizeof(colours));
            palette_hash = Hash(kernel::HostPtr(snapshot), sizeof(colours)) | 1;
            std::memcpy(now + 4, &snapshot, 4);
            // PROBE 0.1.52: guest palette header -> colours hash, so
            // a P8 decode flip (same index hash, two palette means
            // in the 0.1.51 log) names which palette header paired
            // with the texture. Deduped by header+hash, capped.
            static std::unordered_set<uint64_t> seen_pal;
            uint64_t pkey = palette_hash ^ (uint64_t(header) << 1);
            if (seen_pal.size() < 1024 && seen_pal.insert(pkey).second) {
                uint32_t data_word;
                std::memcpy(&data_word, c.bytes + 4, 4);
                LOGI("probe: palrec152 header %08X data %08X hash %016llX", header, data_word,
                     (unsigned long long)palette_hash);
            }
        }
        if (tex_snapshot) std::memcpy(now + 4, &snapshot_va, 4);
        if (tex_snapshot) c.snap_gen = frame_gen_;
        c.data_hash = tex_snapshot ? data_hash : 0;
        c.data_sample = tex_snapshot ? data_sample : 0;
        c.check_gen = frame_gen_;
        if (tex_snapshot) {
            c.stable = 0;
            c.next_check_gen = frame_gen_ + 1;
        }
        c.data_gen = frame_gen_;
        c.at = Scratch(now, kHeaderBytes);
        c.made = ring_pos_;
        c.palette_hash = palette ? palette_hash : 0;
        if (hash_out) *hash_out = tex_snapshot ? data_hash : (palette ? palette_hash : 0);
        return c.at;
    }

    // a field of the render thread's State, when it differs from what was sent
    void Delta(const void* field, const void* value, size_t n) {
        uint8_t* sent = reinterpret_cast<uint8_t*>(&sent_) + At(sent_, field);
        if (Same(sent, static_cast<const uint8_t*>(value), n)) return;
        std::memcpy(sent, value, n);
        uint32_t head[2] = {uint32_t(At(sent_, field)), uint32_t(n)};
        size_t at = cur_->bytes.size();
        cur_->bytes.resize(at + 8 + n);
        std::memcpy(cur_->bytes.data() + at, head, 8);
        std::memcpy(cur_->bytes.data() + at + 8, value, n);
    }

    // the pieces of a range that changed, the last one shorter when the range ends inside it
    void SendRange(const uint8_t* now, const Range& r) {
        const uint8_t* sent = reinterpret_cast<const uint8_t*>(&sent_);
        size_t off = r.off;
        size_t end = r.off + r.len;
        for (; off + kPiece <= end; off += kPiece) {
            if (!SamePiece(sent + off, now + off)) Delta(sent + off, now + off, kPiece);
        }
        if (off < end) Delta(sent + off, now + off, end - off);
    }

    // what changed since the last command, in 64 byte pieces
    void SendState(const State& s) {
        const uint8_t* now = reinterpret_cast<const uint8_t*>(&s);
        Cmd c{Op::State};
        size_t first = cur_->bytes.size();
        for (const Range& r : ranges_) SendRange(now, r);
        // per-call header memo (see above): up to 4+4+16+2 lookups
        struct Memo { uint32_t header; uint32_t at; uint64_t hash; };
        Memo memo[26];
        int memo_n = 0;
        auto header_memo = [&](uint32_t header, const char* what, uint64_t* hash_out = nullptr) -> uint32_t {
            if (hash_out) *hash_out = 0;
            if (!header) return 0;
            for (int i = 0; i < memo_n; i++)
                if (memo[i].header == header) {
                    hdr_memo_hits_++;
                    if (hash_out) *hash_out = memo[i].hash;
                    return memo[i].at;
                }
            uint64_t hash = 0;
            uint32_t at = Header(header, what, &hash);
            memo[memo_n++] = {header, at, hash};
            if (hash_out) *hash_out = hash;
            return at;
        };
        std::array<uint32_t, 4> textures;
        std::array<uint64_t, 4> tex_hash;
        for (size_t i = 0; i < 4; i++) textures[i] = header_memo(s.textures[i], "texture", &tex_hash[i]);
        Delta(&sent_.textures, &textures, sizeof(textures));
        Delta(&sent_.tex_hash, &tex_hash, sizeof(tex_hash));
        std::array<uint32_t, 4> palettes;
        std::array<uint64_t, 4> pal_hash;
        for (size_t i = 0; i < 4; i++) palettes[i] = header_memo(s.palettes[i], "palette", &pal_hash[i]);
        Delta(&sent_.palettes, &palettes, sizeof(palettes));
        Delta(&sent_.pal_hash, &pal_hash, sizeof(pal_hash));
        auto streams = s.streams;
        for (auto& st : streams) st.vb = header_memo(st.vb, "stream");
        Delta(&sent_.streams, &streams, sizeof(streams));
        Surface rt = s.rt;
        Surface zs = s.zs;
        rt.header = header_memo(rt.header, "rt");
        zs.header = header_memo(zs.header, "zs");
        Delta(&sent_.rt, &rt, sizeof(rt));
        Delta(&sent_.zs, &zs, sizeof(zs));
        if (s.vs.get() != sent_.vs.get()) {
            sent_.vs = s.vs;
            c.vs = int32_t(cur_->vs.size());
            cur_->vs.push_back(s.vs);
        }
        if (s.ps.get() != sent_.ps.get()) {
            sent_.ps = s.ps;
            c.ps = int32_t(cur_->ps.size());
            cur_->ps.push_back(s.ps);
        }
        if (cur_->bytes.size() == first && c.vs < 0 && c.ps < 0) return;
        c.data = uint32_t(first);
        c.size = uint32_t(cur_->bytes.size() - first);
        cur_->cmds.push_back(c);
    }

    // resources by guest header: the batch that last read them
    void Use(uint32_t header) {
        if (!header) return;
        // already recorded for this batch: last_use_ would only be
        // rewritten with the same id (a draw names ~14 headers, most
        // repeats of the draw before). A ring miss just falls through.
        Recent<uint64_t>& seen = recent_seen_[(header >> 3) & 63];
        if (seen.key == header && seen.value && *seen.value == cur_->id) {
            use_skips_++;
            return;
        }
        Recent<uint64_t>& r = recent_uses_[(header >> 3) & 63];
        if (r.key != header) r = {header, &last_use_[header]};
        *r.value = cur_->id;
        seen = {header, r.value};
    }
    // GPU-rendered data must keep its guest address when later bound
    // as a texture (the backend finds the target by it), so it is
    // never snapshotted; CPU-written textures still are
    void MarkEverWritten(const Surface& s) {
        if (!s.header || !s.data) return;
        // re-marking the same surface (rt/zs on every draw) is a
        // pure no-op: remember the last few and skip the map
        // inserts. Format/size ride in the key so a header recycled
        // onto the same data VA with another shape still re-marks.
        uint64_t key = (uint64_t(s.header) << 32) | s.data ^ (uint64_t(s.format) << 8) ^ s.size;
        for (uint64_t k : ever_cache_)
            if (k == key) return;
        ever_cache_[ever_cache_next_++ & 3] = key;
        // the shape that was rendered into, so a later texture of
        // another shape at this VA reads as pool reuse, not as the
        // target itself (see RenderTargetShapeMatches)
        TextureDesc d;
        uint64_t shape = DescribeSurface(s, d) ? TextureShapeKey(d.format, d.width, d.height) : 0;
        ever_written_[mem::VirtualFromPhysical(s.data)] = shape;
        ever_written_[s.data] = shape;
        // PROBE 0.1.54: ever-written as ranges, not just start VAs.
        // The 0.1.53 carriers sat inside a former linear surface
        // range (831D4000-83204000) at offsets, so the start-VA
        // check read everwritten 0 for every one of them.
        if (shape && ever_ranges_.size() < 4096) {
            uint32_t base = mem::VirtualFromPhysical(s.data);
            ever_ranges_.push_back({base, base + TotalSize(d)});
        }
    }
    void Written(const Surface& s) {
        if (!s.header) return;
        // same surface drawn again with no read-back since: both sets
        // already hold it. ReadBack clears the flag when it erases,
        // so the insert after a read-back always really happens.
        uint64_t key = (uint64_t(s.header) << 32) | s.data;
        if (written_cache_valid_ && written_cache_key_ == key) return;
        written_cache_valid_ = true;
        written_cache_key_ = key;
        written_.insert(mem::VirtualFromPhysical(s.data));
        MarkEverWritten(s);
    }

    static uint64_t NowMs() {
        return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch())
                            .count());
    }

    // Loading squares animate from the clock in the overlay, but the
    // overlay only redraws on a guest present and the guest presents
    // nothing while it loads (0.1.26: squares on present 573, off 579,
    // ~3 s held static). While the loading latch is up and no guest
    // present has landed for 50 ms, re-present the held front at
    // ~30 Hz through the same queue, so the render thread stays the
    // only thread touching the backend. Tick batches carry id 0: they
    // must not advance done_ past a title batch still being recorded.
    // 0.1.72: the same tick also runs while interactive UI is up -
    // at the Tekan A prompt the loading latch is off and the guest
    // presents ~nothing, so an open panel froze (0.1.71, FPS 1).
    void TickLoop() {
        pthread_setname_np(pthread_self(), "loadtick");
        uint64_t last_tick = 0;
        int ticks = 0;
        while (!ticker_stop_) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            if (!game::LoadingActive() && !game::UiActive()) {
                if (ticks) LOGI("loading: overlay ticks %d, squares animated while guest loaded", ticks);
                ticks = 0;
                continue;
            }
            uint64_t now = NowMs();
            Surface front;
            {
                std::lock_guard lock(front_m_);
                if (!game::UiTickWanted(game::LoadingActive(), game::UiActive(),
                                        have_front_,
                                        (long long)(now - last_present_ms_),
                                        (long long)(now - last_tick)))
                    continue;
                front = last_front_;
            }
            last_tick = now;
            Batch* b;
            {
                std::lock_guard lock(m_);
                if (free_.empty()) {
                    b = new Batch;
                } else {
                    b = free_.back();
                    free_.pop_back();
                }
                b->id = 0;
                b->cmds.clear();
                Cmd c{Op::RePresent};
                c.s1 = front;
                b->cmds.push_back(c);
                queue_.push_back(b);
            }
            cv_.notify_one();
            if (!ticks) LOGI("loading: overlay tick on, guest present idle, squares animate");
            ticks++;
        }
    }

    uint64_t Submit() {
        uint64_t id = cur_->id;
        {
            std::lock_guard lock(m_);
            queue_.push_back(cur_);
        }
        cv_.notify_one();
        cur_ = NewBatch();
        return id;
    }

    void Wait(uint64_t id, WaitFor kind, const char* why) {
        if (!id || done_.load() >= id) return;
        if (id >= cur_->id) id = Submit();
        auto t = Clock::now();
        {
            std::unique_lock lock(m_);
            done_cv_.wait(lock, [&] { return done_.load() >= id; });
        }
        uint64_t ns = Ns(t);
        g_perf_wait_ns += ns;
        g_perf_wait_kind_ns[size_t(kind)] += ns;
        if (why) {
            g_perf_waits++;
            if (diag::Perf()) LOG_FIRST(32, "render thread: the title waited %.2f ms for a %s", ns / 1e6, why);
        }
    }

    void Run() {
        pthread_setname_np(pthread_self(), "render");
        for (;;) {
            Batch* b;
            {
                std::unique_lock lock(m_);
                cv_.wait(lock, [&] { return stop_ || !queue_.empty(); });
                if (queue_.empty()) break;
                b = queue_.front();
                queue_.pop_front();
            }
            for (const Cmd& c : b->cmds) Execute(*b, c);
            uint64_t id = b->id;
            b->cmds.clear();
            b->bytes.clear();
            b->vs.clear();
            b->ps.clear();
            {
                std::lock_guard lock(m_);
                free_.push_back(b);
                if (id) done_.store(id);  // id 0: an overlay tick, not title work
            }
            done_cv_.notify_all();
        }
        std::lock_guard lock(m_);
        exited_ = true;
        done_cv_.notify_all();
    }

    void Execute(const Batch& b, const Cmd& c) {
        const uint8_t* data = b.bytes.data() + c.data;
        switch (c.op) {
            case Op::State: {
                uint8_t* s = reinterpret_cast<uint8_t*>(&state_);
                for (const uint8_t* p = data; p < data + c.size;) {
                    uint32_t head[2];
                    std::memcpy(head, p, 8);
                    std::memcpy(s + head[0], p + 8, head[1]);
                    p += 8 + head[1];
                }
                if (c.vs >= 0) state_.vs = b.vs[size_t(c.vs)];
                if (c.ps >= 0) state_.ps = b.ps[size_t(c.ps)];
                break;
            }
            case Op::Draw: inner_->Draw(state_, c.a, c.b, c.c, c.d ? data : nullptr); break;
            case Op::Clear: inner_->Clear(state_, c.a, c.size ? data : nullptr, c.b, c.c, c.f, c.d); break;
            case Op::Copy: inner_->Copy(c.s1, c.s2, c.a, c.b, c.c); break;
            case Op::Present: inner_->Present(c.s1); break;
            // rechecked here, not only when queued: a tick that lands
            // after the first real frame must not show the held loading
            // card (or its squares) over race/title/legal
            case Op::RePresent:
                if (game::LoadingActive() || game::UiActive()) inner_->RePresent(c.s1);
                break;
            case Op::Sync: inner_->Sync(c.a, 0); break;
            case Op::RecordLate: inner_->RecordLate(c.a); break;
            case Op::Flush: inner_->Flush(); break;
            case Op::Gamma: inner_->SetGamma(data); break;
            case Op::ClearReport: inner_->ClearReport(); break;
            case Op::GetReport: inner_->GetReport(c.a); break;
        }
    }

    std::unique_ptr<Backend> inner_;
    std::vector<Range> ranges_;

    // the title's thread
    struct HeaderCopy {
        uint32_t at = 0;
        uint64_t made = 0;  // ring_pos_ after it was written
        uint64_t palette_hash = 0;
        uint64_t data_hash = 0;     // texture bytes snapshot beside a texture header copy
        uint64_t data_gen = ~0ull;  // frame generation the data hash was taken in
        uint64_t data_sample = 0;   // sampled change probe of the snapshot bytes
        uint64_t check_gen = 0;       // frame of the last full texture hash
        uint64_t snap_gen = 0;        // frame the snapshot copy was taken
        uint64_t next_check_gen = 0;  // frame the next scheduled full hash is due
        uint32_t stable = 0;     // consecutive full hashes with no change
        uint8_t bytes[kHeaderBytes];
    };
    std::unordered_map<uint32_t, HeaderCopy> headers_;
    // the last few lookups, in front of the maps (their elements stay put)
    template <typename T>
    struct Recent {
        uint32_t key = 0;
        T* value = nullptr;
    };
    std::array<Recent<HeaderCopy>, 64> recent_headers_{};
    std::array<Recent<uint64_t>, 64> recent_uses_{};
    std::array<Recent<uint64_t>, 64> recent_seen_{};  // Use() batch memo
    uint64_t ever_cache_[4] = {};
    uint32_t ever_cache_next_ = 0;
    uint64_t written_cache_key_ = 0;
    bool written_cache_valid_ = false;
    uint32_t ring_ = 0;
    uint64_t ring_pos_ = 0;
    Batch* cur_ = nullptr;
    State sent_;  // the state as the render thread will have it
    std::unordered_map<uint32_t, uint64_t> last_use_;
    std::unordered_set<uint32_t> written_;       // surfaces drawn since their last read-back, by data address
    // data VA -> shape the GPU rendered into there; a texture of
    // that shape is never snapshotted, another shape is pool reuse
    std::unordered_map<uint32_t, uint64_t> ever_written_;
    std::vector<std::pair<uint32_t, uint32_t>> ever_ranges_;  // probe 0.1.54
    std::unordered_set<uint64_t> logged_;        // perf diagnostic: read-backs named once, by address and kind
    struct Snap {
        uint64_t hash = 0;
        uint32_t data = 0, total = 0, va = 0;
        uint64_t made = 0;
    };
    std::unordered_map<uint64_t, Snap> snap_cache_;  // identical bytes already in the ring, by content
    std::unordered_set<uint64_t> snap_census_;
    uint64_t snap_hashed_bytes_ = 0, snap_copied_bytes_ = 0, snap_hash_calls_ = 0, snap_copy_calls_ = 0;
    uint64_t pal_calls_ = 0, pal_hash_calls_ = 0;
    uint64_t hdr_calls_ = 0, hdr_memo_hits_ = 0, use_skips_ = 0;
    uint64_t next_id_ = 0;
    uint64_t frame_gen_ = 0;
    uint64_t last_present_ = 0;

    // the loading overlay tick (title writes, ticker reads)
    std::thread ticker_;
    std::atomic<bool> ticker_stop_{false};
    std::mutex front_m_;
    Surface last_front_;
    bool have_front_ = false;
    uint64_t last_present_ms_ = 0;
    uint32_t tick_header_ = 0;

    // the render thread
    State state_;

    std::mutex m_;
    std::condition_variable cv_;
    std::condition_variable done_cv_;
    std::deque<Batch*> queue_;
    std::vector<Batch*> free_;
    std::atomic<uint64_t> done_{0};
    bool stop_ = false;
    bool exited_ = false;
};

}  // namespace

std::unique_ptr<Backend> CreateThreadedBackend(std::unique_ptr<Backend> inner) {
    return std::make_unique<Threaded>(std::move(inner));
}

}  // namespace gpu
