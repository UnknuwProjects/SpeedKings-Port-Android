// Direct3D 8 (XDK 5849) entry points the title calls, implemented on the host renderer.
// Resource creation, locking and the XG helpers stay recompiled: they only manage memory.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <array>
#include <map>
#include <set>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "app/app.h"
#include "watchdog.h"
#include "common/text_input.h"
#include "common/loading.h"
#include "core/diag.h"
#include "gpu/backend.h"
#include "gpu/texture.h"
#include "gpu/vertex.h"
#include "xdk/d3d8.h"
#include "xdk/hle.h"
#include "xdk/layout.h"

using namespace kernel;

// configs written before the SDK knew the name
#ifndef SYM_D3DDevice_BeginPush
#define SYM_D3DDevice_BeginPush FFFFFE00
#define HAS_D3DDevice_BeginPush 0
#endif
#ifndef SYM_D3DDevice_EndPush
#define SYM_D3DDevice_EndPush FFFFFE01
#define HAS_D3DDevice_EndPush 0
#endif
#ifndef HAS_D3D_FvfShader
#define HAS_D3D_FvfShader 0
#endif
#ifndef SYM_D3DDevice_SetPalette
#define SYM_D3DDevice_SetPalette FFFFFE02
#define HAS_D3DDevice_SetPalette 0
#endif
#ifndef SYM_D3DDevice_GetVertexShaderFunction
#define SYM_D3DDevice_GetVertexShaderFunction FFFFFE03
#define HAS_D3DDevice_GetVertexShaderFunction 0
#endif

namespace d3d {

namespace {

// A/B switch: 0 draws on the title's thread, as before
#ifndef XBE_RENDER_THREAD
#define XBE_RENDER_THREAD 1
#endif
constexpr bool kRenderThread = XBE_RENDER_THREAD;

// D3D globals of this build
constexpr uint32_t kDevice = SYM(D3D_Device);        // the static CDevice, g_pDevice points at it
constexpr uint32_t kDevicePtr = SYM(D3D_pDevice);
constexpr uint32_t kIndexData = SYM(D3D_IndexData);  // index data base the inline draws read
constexpr uint32_t kDirtyFlags = SYM(D3D_DirtyFlags);
constexpr uint32_t kTextureState = SYM(D3D_DeferredTextureState);  // [4][32]
constexpr uint32_t kRenderState = SYM(D3D_RenderState);            // [166]
constexpr uint32_t kStreams = SYM(D3D_Streams);                    // [16] stride, offset, buffer
constexpr uint32_t kSimpleEncode = SYM(D3D_SimpleRenderStateEncode);

// CDevice fields mirrored so the recompiled getters and resource code see what the XDK would
constexpr uint32_t kDevPush = XDK_CDevice_Push, kDevThreshold = XDK_CDevice_PushThreshold,
                   kDevBaseVertex = XDK_CDevice_BaseVertex, kDevIndexBuffer = XDK_CDevice_IndexBuffer,
                   kDevTextures = XDK_CDevice_Textures, kDevRenderTarget = XDK_CDevice_RenderTarget,
                   kDevDepth = XDK_CDevice_Depth, kDevSwapCount = XDK_CDevice_SwapCount,
                   kDevBackBuffer = XDK_CDevice_BackBuffer, kDevFrontBuffer = XDK_CDevice_FrontBuffer,
                   kDevZScale = XDK_CDevice_ZScale, kDevSuperX = XDK_CDevice_SuperSampleX,
                   kDevSuperY = XDK_CDevice_SuperSampleY, kDevTransforms = XDK_CDevice_Transforms,
                   kDevPalettes = XDK_CDevice_Palettes;
constexpr uint32_t kStageStates = XDK_TextureState_Stage, kStreamSize = XDK_Stream_Size;

gpu::State g_state;
// Last device texture/palette slot SyncDeferred adopted, per stage. File
// scope so the HLE SetTexture/SetPalette can keep them in step: with these
// as SyncDeferred-local statics, inline A -> HLE B -> inline A left
// device A == seen A, so g_state stayed B (wrong texture/palette).
uint32_t g_seen_tex[4] = {}, g_seen_pal[4] = {};
std::unique_ptr<gpu::Backend> g_backend;
std::recursive_mutex g_lock;

std::unordered_map<uint32_t, std::shared_ptr<gpu::VertexShader>> g_vs;
std::unordered_map<uint32_t, std::shared_ptr<gpu::PixelShader>> g_ps;
std::array<uint32_t, 3> g_buffers{};  // front, back surfaces
uint32_t g_buffer_count = 2;
uint32_t g_depth = 0;
uint32_t g_scratch_push = 0, g_scratch_size = 0;
uint32_t g_walk = 0;  // first scratch command not read yet

uint32_t Dev(uint32_t off) { return R32(kDevice + off); }
void SetDev(uint32_t off, uint32_t v) { W32(kDevice + off, v); }

// The device's own references: a count in bits 19 to 22 of the resource's first dword. A surface's first one
// also holds its parent. The library's functions do it when the image has them, inlined ones are done here.
void AddRef(X86Context& ctx, uint32_t res) {
    // 0.1.12: a garbage resource pointer (the SetPalette ABI bug AddRef'd a
    // return address in .text) must not write into guest memory
    if (!res || !mem::IsCommitted(res)) return;
#if HAS_D3D_InternalAddRef
    GUEST_CALL(D3D_InternalAddRef, ctx, {res});
#else
    (void)ctx;
    uint32_t common = R32(res);
    if (!(common & 0x780000) && (common & 0x70000) == 0x50000)
        if (uint32_t parent = R32(res + 0x14)) W32(parent, R32(parent) + 0x80000);
    W32(res, R32(res) + 0x80000);
#endif
}
void Release(X86Context& ctx, uint32_t res) {
    if (!res) return;
#if HAS_D3D_InternalRelease
    GUEST_CALL(D3D_InternalRelease, ctx, {res});
#else
    (void)ctx;
    // the library frees a resource nothing holds any more; without its function the memory stays
    auto drop = [](uint32_t r) {
        W32(r, R32(r) - 0x80000);
        if (!(R32(r) & 0x78FFFF)) LOG_FIRST(8, "d3d: resource %08X is not freed, the image has no D3D_InternalRelease", r);
    };
    uint32_t common = R32(res);
    if ((common & 0x780000) == 0x80000 && (common & 0x70000) == 0x50000)
        if (uint32_t parent = R32(res + 0x14)) drop(parent);
    drop(res);
#endif
}

void Walk(uint32_t end);

// 0.1.8 (Speed Kings title atlas): inline primitives queue in the scratch
// pushbuffer and only execute when Walk drains it. State HLEs must flush
// first, or a queued quad executes at Swap with whatever texture/state was
// bound last (title art quad drawn with the font atlas). Caller holds g_lock
// or takes it here (recursive).
void FlushQueued() {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));
}

// Hardware commands a caller still pushes go to a scratch buffer, rewound at every request once Walk has read it
uint32_t ScratchPush(uint32_t bytes = 0) {
    Walk(Dev(kDevPush));
    uint32_t need = std::max<uint32_t>(0x10000, (bytes + 0x1FFF) & ~0xFFFu);
    if (need > g_scratch_size) {
        if (g_scratch_push) mem::FreeContiguous(g_scratch_push);
        g_scratch_push = mem::AllocContiguous(need, 0, 0xFFFFFFFF, 0x1000);
        g_scratch_size = need;
    }
    SetDev(kDevPush, g_scratch_push);
    SetDev(kDevThreshold, g_scratch_push + g_scratch_size - 0x1000);
    g_walk = g_scratch_push;
    return g_scratch_push;
}

gpu::Surface SurfaceOf(uint32_t header) {
    gpu::Surface s;
    s.header = header;
    if (header) {
        uint32_t w[5] = {};
        if (mem::ReadSafe(header, w, sizeof(w))) {
            s.data = w[1];
            s.format = w[3];
            s.size = w[4];
        }
    }
    return s;
}

uint32_t NewSurface(uint32_t w, uint32_t h, uint32_t fmt, uint32_t bpp) {
    uint32_t pitch = (w * bpp + 63) & ~63u;
    uint32_t data = mem::AllocContiguous(pitch * h, 0, 0xFFFFFFFF, 0x1000);
    uint32_t hdr = mem::AllocSystem(24);
    W32(hdr + 0, 0x000D0001);  // surface, one reference, one internal reference held by the device
    W32(hdr + 4, mem::PhysicalFromVirtual(data));
    W32(hdr + 8, 0);
    W32(hdr + 12, 0x00010021 | (fmt << 8));  // dma A, 2D, one level
    W32(hdr + 16, (w - 1) | (h - 1) << 12 | (pitch / 64 - 1) << 24);
    W32(hdr + 20, 0);
    return hdr;
}

// wide probe (Speed Kings title atlas), rate-limited: the menu's fullscreen
// texture rotates its data pointer every frame, so an unbounded "changed"
// line plus a re-armed 24-draw burst per frame flooded 8 MB and rotated the
// boot section away (3869 draw lines in 4.3 s). Policy: detail lines only
// for the first few sightings of each signature/header under a hard total
// cap, everything else counted and summarised every 300 presents at Swap.
constexpr uint32_t kProbeDrawPerSig = 3;      // detail lines per draw signature
constexpr uint32_t kProbeDrawDetailCap = 192; // detail lines per session
constexpr size_t kProbeDrawSigCap = 512;      // signatures tracked, rest overflow-counted
constexpr uint32_t kProbeTexNewCap = 512;     // "new" header lines per session
constexpr uint32_t kProbeTexChangedPerHeader = 3;  // per header, shape and data-only alike
constexpr uint32_t kProbeTexChangedCap = 192;      // "changed" lines per session

uint32_t g_probe_tex_new_logged = 0, g_probe_tex_changed_logged = 0;
uint64_t g_probe_tex_new_suppressed = 0, g_probe_tex_changed_suppressed = 0;  // since last summary
uint32_t g_probe_presents = 0;  // completed Swaps, mirrored by D3DDevice_Swap for the phase buckets below

void ProbeBind(const char* how, uint32_t stage, uint32_t header) {
    if (!header) return;
    struct Seen {
        std::array<uint32_t, 6> shape{};  // fmt, w, h, levels, pitch, linear|cube<<1 (data kept apart)
        uint32_t data = 0;
        bool ok = false;
        uint32_t shape_logged = 0, data_logged = 0;
    };
    static std::map<uint32_t, Seen> seen;
    gpu::TextureDesc d;
    bool ok = gpu::Describe(header, d);
    Seen now;
    now.ok = ok;
    if (ok) {
        now.shape = {d.format, d.width, d.height, d.levels, d.pitch, (d.linear ? 1u : 0u) | (d.cube ? 2u : 0u)};
        now.data = d.data;
    }
    auto it = seen.find(header);
    bool fresh = it == seen.end();
    bool shape_changed = false;
    if (!fresh) {
        if (it->second.ok == now.ok && it->second.shape == now.shape && it->second.data == now.data) return;
        shape_changed = it->second.ok != now.ok || it->second.shape != now.shape;
    }
    uint32_t& per_header = fresh ? now.shape_logged
                                 : (shape_changed ? it->second.shape_logged : it->second.data_logged);
    bool log = fresh ? g_probe_tex_new_logged < kProbeTexNewCap
                     : per_header < kProbeTexChangedPerHeader && g_probe_tex_changed_logged < kProbeTexChangedCap;
    if (log) {
        if (ok)
            LOGI("probe: texuniq %s %s stage %u header %08X data %08X fmt %02X %ux%u levels %u linear %d pitch %u uniq %zu",
                 fresh ? "new" : "changed", how, stage, header, d.data, d.format, d.width, d.height, d.levels,
                 d.linear ? 1 : 0, d.pitch, seen.size() + (fresh ? 1 : 0));
        else
            LOGI("probe: texuniq %s %s stage %u header %08X (undescribed) uniq %zu", fresh ? "new" : "changed", how,
                 stage, header, seen.size() + (fresh ? 1 : 0));
        if (fresh) g_probe_tex_new_logged++;
        else g_probe_tex_changed_logged++;
        per_header++;
    } else if (fresh)
        g_probe_tex_new_suppressed++;
    else
        g_probe_tex_changed_suppressed++;
    if (fresh) {
        now.shape_logged = per_header;
        seen[header] = now;
    } else {
        it->second.shape = now.shape;
        it->second.data = now.data;
        it->second.ok = now.ok;
    }
}

// fullscreen-quad / glyph census by bound header, summarised at Swap
// milestones (0.1.7): separates "background quad bound to the font every
// frame" from "background drawn, then covered / alpha-killed"
std::map<uint32_t, uint32_t> g_probe_quad, g_probe_glyph;

struct ProbeDrawSig {
    uint32_t prim, ps, vs, stage0, blend_on, src_blend, dst_blend;
    uint32_t zen, zwrite, zfunc, atest, aref, cull;  // 0.1.19 see-through census
    bool operator==(const ProbeDrawSig& o) const {
        return prim == o.prim && ps == o.ps && vs == o.vs && stage0 == o.stage0 && blend_on == o.blend_on &&
               src_blend == o.src_blend && dst_blend == o.dst_blend && zen == o.zen && zwrite == o.zwrite &&
               zfunc == o.zfunc && atest == o.atest && aref == o.aref && cull == o.cull;
    }
};
struct ProbeDrawSigHash {
    size_t operator()(const ProbeDrawSig& s) const {
        uint64_t h = s.prim * 0x9E3779B97F4A7C15ull;
        for (uint32_t v : {s.ps, s.vs, s.stage0, s.blend_on, s.src_blend, s.dst_blend, s.zen, s.zwrite, s.zfunc,
                           s.atest, s.aref, s.cull}) {
            h ^= uint64_t(v) + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
        }
        return size_t(h ^ (h >> 32));
    }
};
struct ProbeDrawCount {
    uint64_t total = 0, window = 0;  // window: since the last summary
    uint32_t logged = 0;
};
std::unordered_map<ProbeDrawSig, ProbeDrawCount, ProbeDrawSigHash> g_probe_draw_sigs;
uint32_t g_probe_draw_detail = 0;
uint64_t g_probe_draw_window = 0, g_probe_draw_overflow = 0;  // since the last summary

// Dark-menu decisive probe (WHITEOUT-MENU-INVESTIGATION.md section 6): the
// combiner scale is ruled out, so one log must separate a stuck fade
// overlay, a vertex-shader constant scale, and half-scale menu art. Three
// rate-limited pieces, all recorded per draw before the signature caps
// above can drop the draw: the last 8 draws before Swap (printed at the
// 300-present milestones, after the pushbuffer drain), the VS constants
// of each program the first time it draws in each present phase (later
// phases print only registers changed since that program's last dump),
// and the content mean/max of fullscreen-quad art headers per phase.
// Phases are present buckets, not game states: 0 title era (<300),
// 1 movie/menu entry (<900), 2 menu era (<1800), 3 after. The present
// count on every line is what ties a bucket to what was on screen.
uint32_t ProbePhase() {
    return g_probe_presents < 300 ? 0 : g_probe_presents < 900 ? 1 : g_probe_presents < 1800 ? 2 : 3;
}

struct ProbeLastDraw {
    uint32_t prim = 0, count = 0, stride = 0, ps = 0, vs = 0, stage0 = 0;
    uint32_t blend_on = 0, src_blend = 0, dst_blend = 0;
    float diffuse[4] = {};  // vertex 0 bytes 16-31, when the draw carries its vertices
    bool diffuse_ok = false;
};
constexpr size_t kProbeLastDraws = 8;
ProbeLastDraw g_probe_last[kProbeLastDraws];
size_t g_probe_last_at = 0;   // next slot to write
uint64_t g_probe_last_n = 0;  // draws recorded, so a short ring prints short

void ProbePrintLastDraws(uint32_t presents) {
    size_t n = size_t(std::min<uint64_t>(g_probe_last_n, kProbeLastDraws));
    for (size_t i = 0; i < n; i++) {
        const ProbeLastDraw& d = g_probe_last[(g_probe_last_at + kProbeLastDraws - n + i) % kProbeLastDraws];
        LOGI("probe: lastdraw present %u -%zu prim %u count %u stride %u stage0 %08X blend %u/%u/%u ps %08X "
             "vs %08X diffuse %d %.3f %.3f %.3f %.3f",
             presents, n - i, d.prim, d.count, d.stride, d.stage0, d.blend_on, d.src_blend, d.dst_blend, d.ps,
             d.vs, d.diffuse_ok ? 1 : 0, d.diffuse[0], d.diffuse[1], d.diffuse[2], d.diffuse[3]);
    }
}

// VS constants, first draw of each program per phase. Caps keep the whole
// probe bounded however many programs a title rotates: at most 4 program
// dumps per phase, 32 register lines per dump, program/decl words once
// per program. Register numbers are vsc indices (hardware order: the
// D3D register + 96, so the viewport pair is vsc58/vsc59).
constexpr uint32_t kProbeVsPerPhase = 4;
constexpr uint32_t kProbeVsRegCap = 32;
std::set<std::pair<uint32_t, uint32_t>> g_probe_vs_phase;  // (handle, phase) dumped
std::map<uint32_t, std::array<std::array<float, 4>, 192>> g_probe_vs_snapshot;  // last dump per program
uint32_t g_probe_vs_dumps[4] = {};

void ProbeVsConstants(uint32_t prim, uint32_t count) {
    uint32_t handle = g_state.vs_handle, phase = ProbePhase();
    if (!(handle & 1) || !g_state.vs) return;
    if (g_probe_vs_phase.count({handle, phase}) || g_probe_vs_dumps[phase] >= kProbeVsPerPhase) return;
    g_probe_vs_phase.insert({handle, phase});
    g_probe_vs_dumps[phase]++;
    auto snap = g_probe_vs_snapshot.find(handle);
    bool first = snap == g_probe_vs_snapshot.end();
    if (first) {
        // the program itself once, so a differing constant can be read
        // against what the program does with it (E1: 8 instructions)
        const auto& decl = g_state.vs->decl;
        const auto& prog = g_state.vs->program;
        for (size_t i = 0; i < decl.size() && i < 64; i += 8)
            LOGI("probe: vsprog vs %08X decl %zu/%zu %08X %08X %08X %08X %08X %08X %08X %08X", handle, i,
                 decl.size(), i + 0 < decl.size() ? decl[i + 0] : 0, i + 1 < decl.size() ? decl[i + 1] : 0,
                 i + 2 < decl.size() ? decl[i + 2] : 0, i + 3 < decl.size() ? decl[i + 3] : 0,
                 i + 4 < decl.size() ? decl[i + 4] : 0, i + 5 < decl.size() ? decl[i + 5] : 0,
                 i + 6 < decl.size() ? decl[i + 6] : 0, i + 7 < decl.size() ? decl[i + 7] : 0);
        for (size_t i = 0; i < prog.size() && i < 128; i += 8)
            LOGI("probe: vsprog vs %08X prog %zu/%zu %08X %08X %08X %08X %08X %08X %08X %08X", handle, i,
                 prog.size(), i + 0 < prog.size() ? prog[i + 0] : 0, i + 1 < prog.size() ? prog[i + 1] : 0,
                 i + 2 < prog.size() ? prog[i + 2] : 0, i + 3 < prog.size() ? prog[i + 3] : 0,
                 i + 4 < prog.size() ? prog[i + 4] : 0, i + 5 < prog.size() ? prog[i + 5] : 0,
                 i + 6 < prog.size() ? prog[i + 6] : 0, i + 7 < prog.size() ? prog[i + 7] : 0);
    }
    uint32_t nonzero = 0, shown = 0, listed = 0;
    for (uint32_t r = 0; r < 192; r++) {
        const auto& v = g_state.vsc[r];
        bool nz = v[0] != 0 || v[1] != 0 || v[2] != 0 || v[3] != 0;
        if (nz) nonzero++;
        bool show = first ? nz : std::memcmp(v.data(), snap->second[r].data(), sizeof(v)) != 0;
        if (!show) continue;
        shown++;
        if (listed < kProbeVsRegCap) {
            listed++;
            LOGI("probe: vsconst vs %08X vsc%u %.4f %.4f %.4f %.4f", handle, r, v[0], v[1], v[2], v[3]);
        }
    }
    LOGI("probe: vsconst present %u phase %u vs %08X prim %u count %u stage0 %08X blend %u/%u/%u %s nonzero %u "
         "shown %u listed %u",
         g_probe_presents, phase, handle, prim, count, g_state.textures[0],
         g_state.simple[gpu::kMBlendEnable >> 2], g_state.simple[gpu::kMSrcBlend >> 2],
         g_state.simple[gpu::kMDestBlend >> 2], first ? "first" : "diff", nonzero, shown, listed);
    g_probe_vs_snapshot[handle] = g_state.vsc;
}

// Fullscreen-quad art content, once per header+phase (not per data: the
// menu quad's data pointer rotates every frame and would flood the cap
// with repeats of one header): is the menu art itself half-scale while
// the title art reaches 255? Level 0 is
// copied through ReadSafe first (a bogus header must not fault the probe)
// and decoded with the renderer's own DecodeLevel; DXT blocks are
// expanded here because DecodeLevel hands them over compressed. Alpha
// mean/max are -1 for DXT3/DXT5, whose alpha blocks are not decoded.
constexpr uint32_t kProbeTexCensusCap = 48;
std::set<std::pair<uint32_t, uint32_t>> g_probe_tex_census_seen;  // header, phase
uint32_t g_probe_tex_census_logged = 0;

void ProbeTexCensus(uint32_t prim, uint32_t count) {
    if (prim != 6 || count != 4 || !g_state.textures[0]) return;
    if (g_probe_tex_census_logged >= kProbeTexCensusCap) return;
    uint32_t header = g_state.textures[0], phase = ProbePhase();
    gpu::TextureDesc d;
    if (!gpu::Describe(header, d) || d.cube || d.depth != 1) return;
    if (!g_probe_tex_census_seen.insert({header, phase}).second) return;
    const gpu::FormatInfo& fi = gpu::Format(d.format);
    bool bgra = fi.host == gpu::Host::BGRA8 && d.format != 0x0B;  // P8 needs its palette to mean anything
    bool bc = fi.host == gpu::Host::BC1 || fi.host == gpu::Host::BC2 || fi.host == gpu::Host::BC3;
    auto pow2 = [](uint32_t v) { return v && (v & (v - 1)) == 0; };
    uint32_t bytes = gpu::LevelSize(d, 0);
    if ((!bgra && !bc) || d.width < 16 || d.height < 16 || d.width > 2048 || d.height > 2048 || !bytes ||
        bytes > 16u << 20 || (d.linear && d.pitch < d.width * fi.bits / 8) ||
        (!d.linear && !bc && (!pow2(d.width) || !pow2(d.height)))) {
        LOGI("probe: texcensus present %u phase %u header %08X data %08X fmt %02X %ux%u skipped", g_probe_presents,
             phase, header, d.data, d.format, d.width, d.height);
        g_probe_tex_census_logged++;
        return;
    }
    std::vector<uint8_t> guest(bytes);
    if (!mem::ReadSafe(d.data, guest.data(), guest.size())) {
        LOGI("probe: texcensus present %u phase %u header %08X data %08X fmt %02X %ux%u unreadable",
             g_probe_presents, phase, header, d.data, d.format, d.width, d.height);
        g_probe_tex_census_logged++;
        return;
    }
    std::vector<uint8_t> px;
    uint32_t pitch = 0;
    gpu::DecodeLevel(d, 0, 0, guest.data(), nullptr, px, pitch);
    uint64_t sum[4] = {};
    uint32_t peak[4] = {}, samples = 0;
    auto add = [&](uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
        sum[0] += r;
        sum[1] += g;
        sum[2] += b;
        sum[3] += a;
        peak[0] = std::max(peak[0], r);
        peak[1] = std::max(peak[1], g);
        peak[2] = std::max(peak[2], b);
        peak[3] = std::max(peak[3], a);
        samples++;
    };
    if (bgra) {
        uint64_t texels = uint64_t(d.width) * d.height;
        uint64_t step = std::max<uint64_t>(1, texels / 65536);
        for (uint64_t i = 0; i < texels; i += step) {
            const uint8_t* p = &px[size_t(i / d.width) * pitch + size_t(i % d.width) * 4];  // B G R A
            add(p[2], p[1], p[0], p[3]);
        }
    } else {
        uint32_t bw = std::max(1u, (d.width + 3) / 4), bh = std::max(1u, (d.height + 3) / 4);
        uint64_t blocks = uint64_t(bw) * bh;
        uint64_t step = std::max<uint64_t>(1, blocks / 16384);
        auto expand = [](uint32_t v, uint32_t bits) { return bits == 5 ? (v << 3) | (v >> 2) : (v << 2) | (v >> 4); };
        for (uint64_t i = 0; i < blocks; i += step) {
            const uint8_t* blk = &px[size_t(i) * fi.bits + (fi.host == gpu::Host::BC1 ? 0 : 8)];
            uint16_t c0, c1;
            uint32_t indices;
            std::memcpy(&c0, blk, 2);
            std::memcpy(&c1, blk + 2, 2);
            std::memcpy(&indices, blk + 4, 4);
            uint32_t pal[4][4];
            for (int k = 0; k < 2; k++) {
                uint16_t c = k ? c1 : c0;
                pal[k][0] = expand(c >> 11 & 31, 5);
                pal[k][1] = expand(c >> 5 & 63, 6);
                pal[k][2] = expand(c & 31, 5);
                pal[k][3] = 255;
            }
            if (fi.host != gpu::Host::BC1 || c0 > c1) {
                for (int ch = 0; ch < 3; ch++) {
                    pal[2][ch] = (2 * pal[0][ch] + pal[1][ch]) / 3;
                    pal[3][ch] = (pal[0][ch] + 2 * pal[1][ch]) / 3;
                }
                pal[2][3] = pal[3][3] = 255;
            } else {
                for (int ch = 0; ch < 3; ch++) pal[2][ch] = (pal[0][ch] + pal[1][ch]) / 2;
                pal[2][3] = 255;
                pal[3][0] = pal[3][1] = pal[3][2] = pal[3][3] = 0;
            }
            for (int t = 0; t < 16; t++) {
                const uint32_t* c = pal[indices >> (2 * t) & 3];
                add(c[0], c[1], c[2], c[3]);
            }
        }
    }
    g_probe_tex_census_logged++;
    if (!samples) return;
    int amean = bc && fi.host != gpu::Host::BC1 ? -1 : int(sum[3] / samples);
    int amax = bc && fi.host != gpu::Host::BC1 ? -1 : int(peak[3]);
    LOGI("probe: texcensus present %u phase %u header %08X data %08X fmt %02X %s %ux%u samples %u mean %llu %llu "
         "%llu amean %d max %u %u %u amax %d",
         g_probe_presents, phase, header, d.data, d.format, fi.name, d.width, d.height, samples,
         (unsigned long long)(sum[0] / samples), (unsigned long long)(sum[1] / samples),
         (unsigned long long)(sum[2] / samples), amean, peak[0], peak[1], peak[2], amax);
}

// 0.1.16 dark-menu root (guest disasm, not a fade timer): the fullscreen
// black quad at alpha 0x80 is hardcoded in guest 0x7AB40 and drawn by
// 0x7AA90 under a stencil test (func LESS 0x201, ref 0, ops KEEP) after the
// scene list walk 0x593E0, so it may only darken stencil-marked pixels.
// Ours darkens the whole menu, so either the stencil state reaching the
// backend is not that, the depth/stencil target is dropped, or the scene
// marks the whole screen. Census every stencil-enabled draw's state
// signature (summarised at the Swap milestones) and log the full state of
// the dim quad itself; the backend censuses the stencil contents.
struct ProbeStencilSig {
    uint32_t func, ref, mask, wmask, fail, zfail, pass, cwmask, zen;
    bool operator<(const ProbeStencilSig& o) const {
        return std::tie(func, ref, mask, wmask, fail, zfail, pass, cwmask, zen) <
               std::tie(o.func, o.ref, o.mask, o.wmask, o.fail, o.zfail, o.pass, o.cwmask, o.zen);
    }
};
std::map<ProbeStencilSig, std::pair<uint64_t, uint64_t>> g_probe_stencil;  // window, total

uint32_t ProbeSimple(uint32_t method) { return g_state.simple[method >> 2]; }

// every draw, before the signature caps: the ring, the VS dump, the art census
void ProbeRecordDraw(uint32_t prim, uint32_t count, uint32_t stride, const void* vertices) {
    ProbeLastDraw& d = g_probe_last[g_probe_last_at];
    d = {prim,
         count,
         stride,
         g_state.ps ? g_state.ps->handle : 0,
         g_state.vs_handle,
         g_state.textures[0],
         g_state.simple[gpu::kMBlendEnable >> 2],
         g_state.simple[gpu::kMSrcBlend >> 2],
         g_state.simple[gpu::kMDestBlend >> 2],
         {},
         vertices && stride >= 32};
    if (d.diffuse_ok) std::memcpy(d.diffuse, static_cast<const uint8_t*>(vertices) + 16, sizeof(d.diffuse));
    g_probe_last_at = (g_probe_last_at + 1) % kProbeLastDraws;
    g_probe_last_n++;
    if (g_state.rs[gpu::kRsStencilEnable]) {
        ProbeStencilSig sig{ProbeSimple(gpu::kMStencilFunc), ProbeSimple(gpu::kMStencilRef),
                            ProbeSimple(gpu::kMStencilMask), ProbeSimple(gpu::kMStencilWriteMask),
                            g_state.rs[gpu::kRsStencilFail], ProbeSimple(gpu::kMStencilZFail),
                            ProbeSimple(gpu::kMStencilPass), ProbeSimple(gpu::kMColorWriteEnable),
                            g_state.rs[gpu::kRsZEnable]};
        auto& c = g_probe_stencil[sig];
        c.first++;
        c.second++;
    }
    // the dim quad: prim 6, 4 verts, stride 64, diffuse 0,0,0,128/255, blend on
    if (prim == 6 && count == 4 && stride == 64 && d.diffuse_ok && d.diffuse[0] == 0 && d.diffuse[1] == 0 &&
        d.diffuse[2] == 0 && d.diffuse[3] > 0.49f && d.diffuse[3] < 0.51f && d.blend_on) {
        static uint32_t logged = 0, last_bucket = ~0u;
        uint32_t bucket = g_probe_presents / 300;
        if (logged < 6 || bucket != last_bucket) {
            logged++;
            last_bucket = bucket;
            uint32_t rtw, rth, zsw, zsh;
            gpu::SurfaceSize(g_state.rt, rtw, rth);
            gpu::SurfaceSize(g_state.zs, zsw, zsh);
            LOGI("probe: dimquad present %u sten %u func %X ref %u mask %X wmask %X fail %X zfail %X pass %X "
                 "cwmask %08X zen %u zwrite %u zfunc %X rt %08X %ux%u zs %08X fmt %08X %ux%u stage0 %08X",
                 g_probe_presents, g_state.rs[gpu::kRsStencilEnable], ProbeSimple(gpu::kMStencilFunc),
                 ProbeSimple(gpu::kMStencilRef), ProbeSimple(gpu::kMStencilMask),
                 ProbeSimple(gpu::kMStencilWriteMask), g_state.rs[gpu::kRsStencilFail],
                 ProbeSimple(gpu::kMStencilZFail), ProbeSimple(gpu::kMStencilPass),
                 ProbeSimple(gpu::kMColorWriteEnable), g_state.rs[gpu::kRsZEnable],
                 ProbeSimple(gpu::kMZWriteEnable), ProbeSimple(gpu::kMZFunc), g_state.rt.header, rtw, rth,
                 g_state.zs.header, g_state.zs.format, zsw, zsh, g_state.textures[0]);
        }
    }
    ProbeVsConstants(prim, count);
    ProbeTexCensus(prim, count);
}

uint32_t g_draws_this_frame = 0;

void ProbeDraw(const char* how, uint32_t prim, uint32_t count, uint32_t stride, const void* vertices) {
    g_draws_this_frame++;
    if (g_probe_presents > 900) return;
    ProbeRecordDraw(prim, count, stride, vertices);
    // 0.1.19 loading-squares probe: the reference animation is ~11 small
    // white squares with a fading trail inside the track; ours is empty.
    // Log bbox + diffuse-alpha range of small sprite batches (first 96 of
    // the session = boot/frontend loading) with the alpha-test state, to
    // separate "squares alpha-tested away" from "never drawn".
    if (vertices && (prim == 5 || prim == 6) && count <= 128 && stride >= 32) {
        static uint32_t logged = 0;
        if (logged < 96) {
            logged++;
            float mnx = 1e9f, mxx = -1e9f, mny = 1e9f, mxy = -1e9f, mna = 1e9f, mxa = -1e9f;
            const uint8_t* p = static_cast<const uint8_t*>(vertices);
            for (uint32_t i = 0; i < count; i++, p += stride) {
                float x, y, a;
                std::memcpy(&x, p, 4);
                std::memcpy(&y, p + 4, 4);
                std::memcpy(&a, p + 28, 4);  // diffuse alpha in the sprite layout
                if (x < mnx) mnx = x;
                if (x > mxx) mxx = x;
                if (y < mny) mny = y;
                if (y > mxy) mxy = y;
                if (a < mna) mna = a;
                if (a > mxa) mxa = a;
            }
            LOGI("probe: loadsq %s prim %u count %u stride %u bbox %.2f..%.2f %.2f..%.2f alpha %.3f..%.3f "
                 "atest %u aref %u blend %u stage0 %08X",
                 how, prim, count, stride, mnx, mxx, mny, mxy, mna, mxa,
                 g_state.simple[gpu::kMAlphaTestEnable >> 2], g_state.simple[gpu::kMAlphaRef >> 2] & 0xFF,
                 g_state.simple[gpu::kMBlendEnable >> 2], g_state.textures[0]);
        }
    }
    ProbeDrawSig sig{prim,
                     g_state.ps ? g_state.ps->handle : 0,
                     g_state.vs_handle,
                     g_state.textures[0],
                     g_state.simple[gpu::kMBlendEnable >> 2],
                     g_state.simple[gpu::kMSrcBlend >> 2],
                     g_state.simple[gpu::kMDestBlend >> 2],
                     g_state.rs[gpu::kRsZEnable],
                     g_state.simple[gpu::kMZWriteEnable >> 2],
                     g_state.simple[gpu::kMZFunc >> 2],
                     g_state.simple[gpu::kMAlphaTestEnable >> 2],
                     g_state.simple[gpu::kMAlphaRef >> 2] & 0xFF,
                     g_state.rs[gpu::kRsCullMode]};
    g_probe_draw_window++;
    if (g_probe_draw_sigs.empty()) g_probe_draw_sigs.reserve(kProbeDrawSigCap);
    auto it = g_probe_draw_sigs.find(sig);
    if (it == g_probe_draw_sigs.end()) {
        if (g_probe_draw_sigs.size() >= kProbeDrawSigCap) {
            g_probe_draw_overflow++;
            return;
        }
        it = g_probe_draw_sigs.emplace(sig, ProbeDrawCount{}).first;
    }
    ProbeDrawCount& c = it->second;
    c.total++;
    c.window++;
    if (c.logged >= kProbeDrawPerSig || g_probe_draw_detail >= kProbeDrawDetailCap) return;
    c.logged++;
    g_probe_draw_detail++;
    float v[8] = {};
    if (vertices && stride >= 8) std::memcpy(v, vertices, std::min<uint32_t>(stride, 32));
    // 0.1.12: args/blend/ps too (dark-menu census: fade quad vs MODULATE2X)
    LOGI("probe: draw %s prim %u count %u stride %u stage0 %08X tss0 addrU %u addrV %u texcoord %u xform %u "
         "colorop %u carg %u/%u alphaop %u aarg %u/%u blend %u/%u/%u tfactor %08X ps %08X vs %08X "
         "v0 %.2f %.2f %.2f %.2f %.3f %.3f %.3f %.3f",
         how, prim, count, stride, g_state.textures[0], g_state.tss[0][gpu::kTssAddressU],
         g_state.tss[0][gpu::kTssAddressV], g_state.tss[0][gpu::kTssTexCoordIndex],
         g_state.tss[0][gpu::kTssTextureTransformFlags], g_state.tss[0][gpu::kTssColorOp],
         g_state.tss[0][gpu::kTssColorArg1], g_state.tss[0][gpu::kTssColorArg2],
         g_state.tss[0][gpu::kTssAlphaOp], g_state.tss[0][gpu::kTssAlphaArg1],
         g_state.tss[0][gpu::kTssAlphaArg2], sig.blend_on, sig.src_blend, sig.dst_blend,
         g_state.rs[gpu::kRsTextureFactor], sig.ps, sig.vs, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
}

// every 300 presents, beside the present census: what the rate limit held back
void ProbeSummary(uint32_t presents) {
    std::vector<std::pair<const ProbeDrawSig*, ProbeDrawCount*>> rows;
    rows.reserve(g_probe_draw_sigs.size());
    for (auto& [sig, c] : g_probe_draw_sigs)
        if (c.window) rows.emplace_back(&sig, &c);
    std::sort(rows.begin(), rows.end(),
              [](const auto& a, const auto& b) { return a.second->window > b.second->window; });
    LOGI("probe: drawsum present %u window %llu sigs %zu detail %u/%u overflow %llu "
         "texchanged-suppressed %llu texnew-suppressed %llu",
         presents, (unsigned long long)g_probe_draw_window, g_probe_draw_sigs.size(), g_probe_draw_detail,
         kProbeDrawDetailCap, (unsigned long long)g_probe_draw_overflow,
         (unsigned long long)g_probe_tex_changed_suppressed, (unsigned long long)g_probe_tex_new_suppressed);
    for (size_t i = 0; i < rows.size() && i < 8; i++) {
        const ProbeDrawSig& sig = *rows[i].first;
        const ProbeDrawCount& c = *rows[i].second;
        LOGI("probe: drawsum prim %u stage0 %08X blend %u/%u/%u zen %u zwrite %u zfunc %X atest %u aref %u cull %u "
             "ps %08X vs %08X window %llu total %llu",
             sig.prim, sig.stage0, sig.blend_on, sig.src_blend, sig.dst_blend, sig.zen, sig.zwrite, sig.zfunc,
             sig.atest, sig.aref, sig.cull, sig.ps, sig.vs,
             (unsigned long long)c.window, (unsigned long long)c.total);
    }
    for (auto& [sig, c] : g_probe_draw_sigs) c.window = 0;
    g_probe_draw_window = g_probe_draw_overflow = 0;
    g_probe_tex_new_suppressed = g_probe_tex_changed_suppressed = 0;
    // 0.1.16: who could mark the stencil the dim quad tests (see above)
    std::vector<std::pair<const ProbeStencilSig*, std::pair<uint64_t, uint64_t>*>> srows;
    for (auto& [sig, c] : g_probe_stencil)
        if (c.first) srows.emplace_back(&sig, &c);
    std::sort(srows.begin(), srows.end(),
              [](const auto& a, const auto& b) { return a.second->first > b.second->first; });
    for (size_t i = 0; i < srows.size() && i < 8; i++) {
        const ProbeStencilSig& sig = *srows[i].first;
        LOGI("probe: stencilsum present %u func %X ref %u mask %X wmask %X fail %X zfail %X pass %X cwmask %08X "
             "zen %u window %llu total %llu",
             presents, sig.func, sig.ref, sig.mask, sig.wmask, sig.fail, sig.zfail, sig.pass, sig.cwmask, sig.zen,
             (unsigned long long)srows[i].second->first, (unsigned long long)srows[i].second->second);
    }
    for (auto& [sig, c] : g_probe_stencil) c.first = 0;
}

// 0.1.51: an adoption that corrects g_state (device slot != g_state when
// adopted) is the stale-bind case the g_seen_* fix catches. Deduped by
// (kind, stage, device, g_state) under a hard cap so a per-frame A/B
// alternation logs once, not per draw.
void ProbeTexBind151(const char* kind, uint32_t stage, uint32_t device, uint32_t gstate) {
    static std::set<std::array<uint32_t, 4>> seen;
    static uint32_t logged = 0;
    constexpr uint32_t kCap = 128;
    if (logged >= kCap) return;
    if (!seen.insert({kind[0] == 't' ? 0u : 1u, stage, device, gstate}).second) return;
    logged++;
    LOGI("probe: texbind151 %s stage %u device %08X gstate %08X", kind, stage, device, gstate);
}

void SyncDeferred() {
    // deferred states live in the title's memory, the inline SetRenderState and SetTextureStageState write them
    for (uint32_t i = gpu::kRsDeferredFirst; i < gpu::kRsComplexFirst; i++) g_state.rs[i] = R32(kRenderState + i * 4);
    // an inlined SetTexture/SetPalette (LTCG) writes the device slots and the
    // dirty flags directly, never reaching the HLE exports: adopt a device
    // slot whenever it changes under us. The HLE exports update g_seen_* too,
    // so inline A -> HLE B -> inline A is seen as a change and re-adopted.
    // SwitchTexture's synthetic header is safe: it touches neither the device
    // slot nor g_seen_*, so no change is seen and it is not overwritten.
    for (uint32_t s = 0; s < 4; s++) {
        uint32_t tex = Dev(kDevTextures + s * 4);
        if (tex != g_seen_tex[s]) {
            g_seen_tex[s] = tex;
            if (tex != g_state.textures[s]) {
                ProbeTexBind151("tex", s, tex, g_state.textures[s]);
                g_state.textures[s] = tex;
                ProbeBind("inline", s, tex);
            }
        }
        uint32_t pal = Dev(kDevPalettes + s * 4);
        if (pal != g_seen_pal[s]) {
            g_seen_pal[s] = pal;
            if (pal != g_state.palettes[s]) {
                ProbeTexBind151("pal", s, pal, g_state.palettes[s]);
                g_state.palettes[s] = pal;
            }
        }
    }
    // section 155/157 audit: trace ONLY the point states (116..123).
    // The first version traced 108..140 and its budget died at 7 s on
    // texture-stage churn, long before any gameplay; these eight slots
    // change rarely, so the trace now survives to the particle draws.
    {
        static uint32_t prev[8] = {};
        static int budget = 400;
        for (uint32_t i = 116; i < 124; i++) {
            const uint32_t v = g_state.rs[i];
            if (v != prev[i - 116] && budget > 0) {
                float f;
                std::memcpy(&f, &v, 4);
                LOGI("d3d: rs %u %08X -> %08X (f %.3f)", i, prev[i - 116], v, f);
                budget--;
            }
            prev[i - 116] = v;
        }
    }
    // section 166 audit: the same treatment for the fog block (92..97 and
    // the fog colour at 138). Fog is implemented in the backend and on by
    // default in our options, yet no level has ever shown it - either the
    // title never enables it in these levels, or it does and the values
    // never reach the backend. Fog states change at level load at most,
    // so a small budget still covers a whole session.
    {
        static uint32_t prev[7] = {};
        static int budget = 200;
        static constexpr uint32_t kFogStates[7] = {92, 93, 94, 95, 96, 97, 138};
        for (int k = 0; k < 7; k++) {
            const uint32_t i = kFogStates[k];
            const uint32_t v = g_state.rs[i];
            if (v != prev[k] && budget > 0) {
                float f;
                std::memcpy(&f, &v, 4);
                LOGI("d3d: fog rs %u %08X -> %08X (f %.3f)", i, prev[k], v, f);
                budget--;
            }
            prev[k] = v;
        }
    }
    for (int s = 0; s < 4; s++)
        for (uint32_t i = 0; i < gpu::kTssBumpEnvMat00; i++) g_state.tss[s][i] = R32(kTextureState + (s * kStageStates + i) * 4);
}

float ZScale(const gpu::Surface& zs) {
    uint32_t f = zs.header ? (zs.format >> 8) & 0xFF : 0x2E;
    return f == 0x2C || f == 0x30 ? 65535.0f : 16777215.0f;
}

bool g_own_constants = false;  // D3DSCM_NORESERVEDCONSTANTS: c-38 and c-37 are the title's

// c-38 and c-37 hold the viewport scale and offset, as D3D_GetViewportOffsetAndScale computes them
void UpdateViewportConstants() {
    auto& v = g_state.viewport;
    g_state.zscale = ZScale(g_state.zs);
    float hw = v.w * 0.5f, hh = v.h * 0.5f;
    if (!g_own_constants) {
        g_state.vsc[58] = {hw, -hh, (v.max_z - v.min_z) * g_state.zscale, 0};
        g_state.vsc[59] = {v.x + g_state.ss_offset_x + hw, v.y + g_state.ss_offset_y + hh, v.min_z * g_state.zscale, 0};
    }
    // the viewport as the library's SetViewport stores it, for inlined readers
    if (XDK_CDevice_Viewport != xdk::kUnknown) {
        uint32_t p = kDevice + XDK_CDevice_Viewport;
        W32(p, v.x);
        W32(p + 4, v.y);
        W32(p + 8, v.w);
        W32(p + 12, v.h);
        std::memcpy(HostPtr(p + 16), &v.min_z, 4);
        std::memcpy(HostPtr(p + 20), &v.max_z, 4);
    }
}

void SetComplex(uint32_t rs, uint32_t v) {
    g_state.rs[rs] = v;
    W32(kRenderState + rs * 4, v);
}

// The library's default render and texture stage states; its pushes land in the scratch buffer
void ApplyDefaultStates(X86Context& ctx) {
#if HAS_D3D_InitDefaultState
    GUEST_CALL(D3D_InitDefaultState, ctx, {});
#else
    (void)ctx;
    LOG_FIRST(1, "d3d: the image has no D3D_InitDefaultState, default states were not applied");
#endif
}

// 0.1.12 (Speed Kings dark main menu): count+event are proven in the 5344
// layout, only the callback offset is unknown. Requiring the callback froze
// the guest vblank count/event forever; a menu fade timed off vblank then
// sticks mid-fade (fullscreen black quad at alpha 0.502 over the menu,
// uniform ~half brightness). Run the thread without the callback.
constexpr bool kVBlank = XDK_CDevice_VBlankCount != xdk::kUnknown && XDK_CDevice_VBlankEvent != xdk::kUnknown;
constexpr bool kVBlankCallback = XDK_CDevice_VBlankCallback != xdk::kUnknown;

// what the library's vertical blank interrupt leaves for the title: count, event, callback
void VerticalBlank(X86Context& ctx) {
    using clock = std::chrono::steady_clock;
    uint32_t info = mem::AllocSystem(12), shown = 0;
    auto next = clock::now();
    for (;;) {
        next = std::max(next + std::chrono::microseconds(16667), clock::now());
        std::this_thread::sleep_until(next);
        uint32_t count = Dev(XDK_CDevice_VBlankCount) + 1, swaps = Dev(kDevSwapCount);
        SetDev(XDK_CDevice_VBlankCount, count);
        ObjectRef event = FromPointer(kDevice + XDK_CDevice_VBlankEvent);
        SetEvent(*event);
        // 0.1.15: the 5344 callback offset is unproven (candidate 0x1988 =
        // VBlankEvent-4) and the frontend fade sticks at alpha 0.502 without
        // it (lastdraw census: fullscreen black quad last every frame).
        // Dump the device words around the event once, and call the
        // candidate only when it holds a plausible guest .text pointer.
        static bool dumped = false;
        if (!dumped && count > 120) {
            dumped = true;
            for (uint32_t off = 0x1980; off <= 0x19D0; off += 0x10)
                LOGI("probe: dev+%04X %08X %08X %08X %08X", off, Dev(off), Dev(off + 4),
                     Dev(off + 8), Dev(off + 12));
        }
        uint32_t callback = kVBlankCallback ? Dev(XDK_CDevice_VBlankCallback) : Dev(0x1988);
        if (callback && (callback < 0x10000 || callback >= 0x300000)) callback = 0;
        if (callback) {
            // blank count, swaps shown, 1 when this blank showed one
            W32(info, count);
            W32(info + 4, swaps);
            W32(info + 8, swaps != shown);
            CallGuest(ctx, callback, {info});
        }
        shown = swaps;
        // the title clears the event in its own memory before a wait, which the host object does not see
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        ResetEvent(*event);
    }
}

}  // namespace

gpu::State& State() { return g_state; }
std::recursive_mutex& Lock() { return g_lock; }

}  // namespace d3d

using namespace d3d;

// device

HLE_STDCALL(Direct3D_CreateDevice, 6) {
    XDK_REQUIRE("d3d", XDK_DATA(D3D_Device), XDK_DATA(D3D_pDevice), XDK_DATA(D3D_DirtyFlags),
                XDK_DATA(D3D_DeferredTextureState), XDK_DATA(D3D_RenderState), XDK_DATA(D3D_Streams),
                XDK_DATA(D3D_SimpleRenderStateEncode));
    XDK_REQUIRE("d3d", XDK_KEY(CDevice_Push), XDK_KEY(CDevice_PushThreshold), XDK_KEY(CDevice_BaseVertex),
                XDK_KEY(CDevice_IndexBuffer), XDK_KEY(CDevice_ZScale), XDK_KEY(CDevice_SuperSampleX),
                XDK_KEY(CDevice_SuperSampleY), XDK_KEY(CDevice_Transforms), XDK_KEY(CDevice_Textures),
                XDK_KEY(CDevice_RenderTarget), XDK_KEY(CDevice_Depth), XDK_KEY(CDevice_BackBuffer),
                XDK_KEY(CDevice_FrontBuffer), XDK_KEY(CDevice_SwapCount), XDK_KEY(CDevice_Size),
                XDK_KEY(DirtyFlags_Texture), XDK_KEY(TextureState_Stage), XDK_KEY(Stream_Size),
                XDK_KEY(Stream_Stride), XDK_KEY(Stream_Buffer));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    uint32_t pp = a[4];  // D3DPRESENT_PARAMETERS
    uint32_t w = R32(pp), h = R32(pp + 4), fmt = R32(pp + 8), count = std::max<uint32_t>(R32(pp + 12), 1);
    uint32_t auto_depth = R32(pp + 0x20), depth_fmt = R32(pp + 0x24), interval = R32(pp + 0x30);
    if (!w) w = 640;
    if (!h) h = 480;
    LOGI("d3d: CreateDevice %ux%u format %X buffers %u depth %u format %X interval %X flags %X", w, h, fmt, count,
         auto_depth, depth_fmt, interval, R32(pp + 0x28));
    std::memset(HostPtr(kDevice), 0, XDK_CDevice_Size);
    W32(kDevicePtr, kDevice);
    ScratchPush();

    uint32_t color_fmt = gpu::LinearColorFormat(fmt);
    g_buffer_count = std::min<uint32_t>(count + 1, 3);
    for (uint32_t i = 0; i < g_buffer_count; i++) g_buffers[i] = NewSurface(w, h, color_fmt, 4);
    g_depth = 0;
    if (auto_depth) {
        uint32_t zf = gpu::LinearDepthFormat(depth_fmt);
        g_depth = NewSurface(w, h, zf, zf == 0x30 || zf == 0x31 ? 2 : 4);  // 0x30 LIN_D16, 0x31 LIN_F16
    }
    if (!g_backend) {
        g_backend = gpu::CreateBackend();
        if (!g_backend->Init(w, h)) LOGE("d3d: renderer init failed");
        if (kRenderThread) g_backend = gpu::CreateThreadedBackend(std::move(g_backend));
    }
    g_state = gpu::State{};
    std::memset(g_seen_tex, 0, sizeof(g_seen_tex));  // device slots were just zeroed too
    std::memset(g_seen_pal, 0, sizeof(g_seen_pal));
    g_state.viewport = {0, 0, w, h, 0.0f, 1.0f};
    SetDev(kDevRenderTarget, g_buffers[1]);
    SetDev(kDevDepth, g_depth);
    SetDev(kDevBackBuffer, g_buffers[1]);
    SetDev(kDevFrontBuffer, g_buffers[1]);
    float one = 1.0f, zs = g_depth && (R32(g_depth + 12) >> 8 & 0xFF) == 0x30 ? 65535.0f : 16777215.0f;
    std::memcpy(HostPtr(kDevice + kDevSuperX), &one, 4);
    std::memcpy(HostPtr(kDevice + kDevSuperY), &one, 4);
    std::memcpy(HostPtr(kDevice + kDevZScale), &zs, 4);
    // fields the library's init sets that inlined library code and the default states read
    if (XDK_CDevice_AutoDepth != xdk::kUnknown) SetDev(XDK_CDevice_AutoDepth, g_depth);
    if (XDK_CDevice_BackBufferScale != xdk::kUnknown) {
        std::memcpy(HostPtr(kDevice + XDK_CDevice_BackBufferScale), &one, 4);
        std::memcpy(HostPtr(kDevice + XDK_CDevice_BackBufferScale + 4), &one, 4);
    }
    // 60 Hz, widescreen
    if (XDK_CDevice_DisplayFlags != xdk::kUnknown) SetDev(XDK_CDevice_DisplayFlags, 0x400000 | (app::Widescreen() ? 0x10000 : 0));
#if HAS_D3D_FvfShader
    if (XDK_CDevice_VertexShader != xdk::kUnknown) SetDev(XDK_CDevice_VertexShader, SYM(D3D_FvfShader));
#endif
    if (kVBlank) {
        // notification event, signalled
        SetDev(XDK_CDevice_VBlankEvent, 0x00040000);
        SetDev(XDK_CDevice_VBlankEvent + 4, 1);
        static bool started = false;
        if (!started) StartHostThread("vertical blank", VerticalBlank);
        started = true;
    }
    g_state.rt = SurfaceOf(g_buffers[1]);
    g_state.zs = SurfaceOf(g_depth);
    UpdateViewportConstants();
    ApplyDefaultStates(ctx);
    if (a[5]) W32(a[5], kDevice);
    return 0;
}

HLE_STDCALL(D3DDevice_Release, 0) { return 1; }

// synchronisation, the renderer never runs behind

HLE_STDCALL(D3D_BlockOnResource, 1) {
    uint32_t res = a[0];
    if (res && g_backend) {
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        uint32_t type = R32(res) & 0x70000;  // 0x40000 texture, 0x50000 surface
        if (type == 0x40000 || type == 0x50000) {
            uint32_t data = mem::VirtualFromPhysical(R32(res + 4));
            // perf diagnostic: who blocks on which surface, once each
            static std::unordered_set<uint32_t> seen;
            if (diag::Perf() && seen.insert(data).second) {
                uint32_t code[4] = {}, n = 0;
                for (uint32_t i = 0; i < 32 && n < 4; i++) {
                    uint32_t v = R32(ctx.esp + i * 4);
                    if (v >= X86CodeBase && v < X86CodeEnd) code[n++] = v;
                }
                LOGI("d3d: BlockOnResource on surface %08X, stack %08X %08X %08X %08X", data, code[0], code[1], code[2], code[3]);
            }
            g_backend->Sync(data, 0);
        } else {
            g_backend->WaitResource(res);
        }
    }
    gpu::MarkDirty(res);
    return 0;
}
// lock(resource, face, level, locked, rect, flags): D3DLOCK_NOOVERWRITE skips the block above, yet a
// title may read what the GPU drew
HLE_WRAP(Lock2DSurface, 6) {
    uint32_t res = a[0];
    // PROBE 0.1.53: who locks which texture surface, at which level,
    // from where. The 0.1.52 carriers were foreign in guest memory at
    // first bind; if authored neighbours lock and carriers never do,
    // the fill path skipped them, and the caller names that path.
    if (res) {
        static std::unordered_set<uint64_t> seen_lock;
        uint64_t lkey = (uint64_t(res) << 8) ^ (uint64_t(a[1]) << 4) ^ a[2];
        if (seen_lock.size() < 2048 && seen_lock.insert(lkey).second) {
            gpu::TextureDesc d;
            bool ok = gpu::Describe(res, d);
            LOGI("probe: lock153 res %08X data %08X fmt %02X %ux%u levels %u face %u level %u flags %X "
                 "caller %08X",
                 res, ok ? d.data : 0, ok ? d.format : 0, ok ? d.width : 0, ok ? d.height : 0,
                 ok ? d.levels : 0, a[1], a[2], a[5], R32(ctx.esp));
        }
    }
    if ((a[5] & 0x20) && res && g_backend) {  // D3DLOCK_NOOVERWRITE
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        g_backend->SyncLate(mem::VirtualFromPhysical(R32(res + 4)));
    }
}
HLE_STDCALL(D3DResource_BlockUntilNotBusy, 1) {
    if (a[0] && g_backend) {
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        g_backend->WaitResource(a[0]);
    }
    gpu::MarkDirty(a[0]);
    return 0;
}
HLE_STDCALL(D3DResource_IsBusy, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    uint32_t res = a[0];
    if (!res) return 0;
    // set on the device, a surface also through its texture
    uint32_t common = R32(res), parent = (common & 0x70000) == 0x50000 ? R32(res + 0x14) : 0;
    if ((common & 0x780000) || (parent && (R32(parent) & 0x780000))) return 1;  // internal reference count
    return g_backend && g_backend->Busy(res) ? 1 : 0;
}
HLE_STDCALL(D3D_BlockOnTime, 2) { return 0; }
// Speed Kings (XDK 5344 LTCG): the title calls the miniport internal
// 0x1C8356 directly (eax = miniport at dev + 0x17F8, stack = fence from
// the device slot at +0x16A8, ebx = channel); its guest body waits on
// GPU registers through a base the HLE device leaves 0, which crashed
// 0.1.3 at guest 0x1C8869. Named in [abi] so the guest pop of 4 stays.
HLE_STDCALL(D3DDevice_BlockOnFence, 2) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    LOG_FIRST(8, "probe: BlockOnFence miniport %08X fence %08X channel %08X", a[0], a[1], ctx.ebx);
    if (g_backend) g_backend->WaitFence(a[1]);
    return 0;
}
HLE_STDCALL(D3DDevice_InsertFence, 0) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    return g_backend ? g_backend->Fence() : 0;
}
// Speed Kings (XDK 5344 LTCG): fence in eax, an out pointer on the stack
// the 5849 prototype does not take; naming it in [abi] keeps the guest
// pop of 4. The out pointer is not written: its semantics are unproven.
HLE_STDCALL(D3DDevice_IsFencePending, 2) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    static std::atomic<uint32_t> calls{0};
    uint32_t n = ++calls;
    bool pending = g_backend && g_backend->FencePending(a[0]);
    if (n <= 3 || n == 100 || n == 10000)
        LOGI("probe: IsFencePending #%u fence %08X out %08X pending %d", n, a[0], a[1], pending ? 1 : 0);
    return pending ? 1 : 0;
}
HLE_STDCALL(D3D_SetFence, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    return g_backend ? g_backend->Fence() : 0;
}
HLE_STDCALL(D3D_KickOffAndWaitForIdle, 0) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    if (g_backend) g_backend->Flush();
    return 0;
}
HLE_FASTCALL(CDevice_KickOff, 0) { return 0; }

HLE_STDCALL(D3DDevice_MakeSpace, 0) {
    LOG_FIRST(16, "d3d: MakeSpace from %08X, some caller still pushes hardware commands", R32(ctx.esp));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    return ScratchPush();
}
HLE_STDCALL(D3D_MakeRequestedSpace, 2) {
    LOG_FIRST(16, "d3d: MakeRequestedSpace from %08X", R32(ctx.esp));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    return ScratchPush();
}

HLE_STDCALL(D3DDevice_BlockUntilVerticalBlank, 0) {
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
    return 0;
}
HLE_STDCALL(D3DDevice_SetFlickerFilter, 1) { return 0; }
HLE_STDCALL(D3DDevice_SetSoftDisplayFilter, 1) { return 0; }
HLE_STDCALL(D3DDevice_EnableOverlay, 1) { return 0; }
// the front buffer, read back at the guest size, is kept for the next instance after a quick reboot, which may
// fade from it at its first frames
HLE_STDCALL(D3DDevice_PersistDisplay, 0) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    uint32_t front = g_buffers[0], size = R32(front + 0x10);
    uint32_t pitch = ((size >> 24 & 0xFF) + 1) * 64, height = (size >> 12 & 0xFFF) + 1, bytes = pitch * height;
    uint32_t data = mem::VirtualFromPhysical(R32(front + 4));
    if (g_backend) g_backend->Sync(data, bytes);
    kernel::SavePersistedDisplay(R32(front), R32(front + 0xC), size, HostPtr(data), bytes);
    LOGI("d3d: PersistDisplay, %u bytes", bytes);
    return 0;
}
HLE_STDCALL(D3DDevice_FlushVertexCache, 0) { return 0; }

HLE_STDCALL(D3DDevice_SetGammaRamp, 2) {
    uint8_t ramp[768];
    std::memcpy(ramp, HostPtr(a[1]), 768);
    if (g_backend) g_backend->SetGamma(ramp);
    return 0;
}

// targets and presentation

HLE_STDCALL(D3DDevice_SetRenderTarget, 2) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();  // queued draws land on the old target
    uint32_t rt = a[0] ? a[0] : Dev(kDevRenderTarget), zs = a[1];
    AddRef(ctx, rt);
    uint32_t old_rt = Dev(kDevRenderTarget), old_zs = Dev(kDevDepth);
    SetDev(kDevRenderTarget, rt);
    SetDev(kDevDepth, zs);
    AddRef(ctx, zs);
    Release(ctx, old_rt);
    Release(ctx, old_zs);
    g_state.rt = SurfaceOf(rt);
    g_state.zs = SurfaceOf(zs);
    // SetRenderTarget resets the viewport to the whole target;
    // the scissor goes with it, or a stale rect from the previous
    // pass cuts the next target's draws (0.1.57 orange audit)
    g_state.scissor_count = 0;
    uint32_t w, h;
    gpu::SurfaceSize(g_state.rt, w, h);
    g_state.viewport = {0, 0, w, h, 0.0f, 1.0f};
    UpdateViewportConstants();
    return 0;
}

HLE_STDCALL(D3DDevice_GetBackBuffer2, 1) {
    int32_t i = int32_t(a[0]);
    uint32_t s = i < 0 ? g_buffers[0] : g_buffers[std::min<uint32_t>(uint32_t(i) + 1, g_buffer_count - 1)];
    W32(s, R32(s) + 1);
    return s;
}

HLE_STDCALL(D3DDevice_GetRenderTarget2, 0) {
    uint32_t s = Dev(kDevRenderTarget);
    if (s) W32(s, R32(s) + 1);
    return s;
}

HLE_STDCALL(D3DDevice_GetDepthStencilSurface2, 0) {
    uint32_t s = Dev(kDevDepth);
    if (s) W32(s, R32(s) + 1);
    return s;
}

namespace {
std::atomic<uint32_t> g_presents{0};
uint32_t g_probe_draws = 0, g_probe_clears = 0, g_probe_clear_color = 0, g_probe_clear_flags = 0;
}  // namespace

HLE_STDCALL(D3DDevice_Swap, 1) {
    app::SplashFirstFrame();
    // the library's own pushbuffer (section 226): whatever its
    // internal clients built this frame is drained before the
    // present, the way the GPU would have taken it at the kick
    d3d::DrainLibPushFrame();
    // frame watchdog (section 196): this thread presents; if it ever
    // stops for five seconds the watchdog samples where it is parked
    watchdog::Beat();
    // handed over from the previous instance: the window opens on the second frame, the first picture with
    // anything drawn over it right after
    if (app::HandingOver() && g_presents >= 2) {
        {
            std::lock_guard<std::recursive_mutex> lock(g_lock);
            if (g_backend) g_backend->Flush();
        }
        app::FinishHandover();
    }
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    g_presents++;
    g_probe_presents = g_presents.load();
    // exact guest loading state (see common/loading.h): this Swap is
    // one of the loading card's own presents while guest 0xE1860 is
    // on the stack (its hook raises the depth); the old guest flag
    // 0x296F58 reads 0 here by construction, the present wrapper
    // 0x7AC80 clears it before Swap.
    {
        bool guest_loading = game::LoadingInside();
        long long now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                               std::chrono::steady_clock::now().time_since_epoch())
                               .count();
        bool on = game::LoadingLatch(game::LoadingActive(), guest_loading,
                                     int(g_draws_this_frame), now_ms);
        if (on != game::LoadingActive())
            LOGI("loading: squares %s present %u draws %u guest %d", on ? "on" : "off",
                 g_presents.load(), g_draws_this_frame, guest_loading ? 1 : 0);
        game::SetLoading(on);
    }
    g_draws_this_frame = 0;
    // wide probe (Speed Kings boot): first presents and milestones, so one
    // log separates "never swapped" from "swapping but black"
    if (g_presents <= 3 || g_presents == 10 || g_presents == 30 || g_presents == 60 ||
        g_presents % 300 == 0) {
        uint32_t tex = 0;
        for (uint32_t v : g_state.textures) tex += v != 0;
        LOGI("probe: present %u swapcount %u vblank %u draws %u clears %u lastclear %08X/%02X "
             "cwmask %08X tex %u ps %d rt %08X stage %08X %08X %08X %08X",
             g_presents.load(), Dev(kDevSwapCount),
             XDK_CDevice_VBlankCount == xdk::kUnknown ? 0 : Dev(XDK_CDevice_VBlankCount), g_probe_draws,
             g_probe_clears, g_probe_clear_color, g_probe_clear_flags,
             g_state.simple[gpu::kMColorWriteEnable >> 2], tex, g_state.ps ? 1 : 0, g_state.rt.header,
             g_state.textures[0], g_state.textures[1], g_state.textures[2], g_state.textures[3]);
        for (uint32_t s = 0; s < 4; s++) {
            gpu::TextureDesc d;
            if (g_state.textures[s] && gpu::Describe(g_state.textures[s], d))
                LOGI("probe: present %u stage%u header %08X data %08X fmt %02X %ux%u levels %u linear %d",
                     g_presents.load(), s, g_state.textures[s], d.data, d.format, d.width, d.height, d.levels,
                     d.linear ? 1 : 0);
        }
        for (auto& [hdr, n] : g_probe_quad)
            LOGI("probe: present %u fullscreen quads header %08X count %u", g_presents.load(), hdr, n);
        for (auto& [hdr, n] : g_probe_glyph)
            LOGI("probe: present %u glyph draws header %08X count %u", g_presents.load(), hdr, n);
        g_probe_quad.clear();
        g_probe_glyph.clear();
        g_probe_draws = g_probe_clears = 0;
        if (g_presents % 300 == 0) ProbeSummary(g_presents.load());
    }
    // the kept display is shown until the title presents its own
    kernel::SetSavedDataAddress(0);
    // the ramp an inlined SetGammaRamp left for the vertical blank that shows this swap
    if (g_backend && XDK_CDevice_GammaPending != xdk::kUnknown && XDK_CDevice_GammaRamps != xdk::kUnknown) {
        uint32_t i = Dev(kDevSwapCount) & 1;
        if (Dev(XDK_CDevice_GammaPending + i * 4) == 1) {
            SetDev(XDK_CDevice_GammaPending + i * 4, 0);
            g_backend->SetGamma(static_cast<const uint8_t*>(HostPtr(kDevice + XDK_CDevice_GammaRamps + i * 0x300)));
        }
    }
    Walk(Dev(kDevPush));  // reports asked for at the end of the frame
    // dark-menu probe: the frame's true last draws, after the drain above
    // executed whatever was queued at the end of the frame (a fade quad)
    if (g_presents % 300 == 0) ProbePrintLastDraws(g_presents.load());
    if (g_backend) g_backend->Present(SurfaceOf(g_buffers[1]));
    app::Pace();
    // like the XDK, the surfaces stay put and their memory rotates: titles keep back buffer pointers and copy its data
    uint32_t last = g_buffers[g_buffer_count - 1], data = R32(last + 4), lk = R32(last + 8);
    for (uint32_t i = g_buffer_count - 1; i > 0; i--) {
        W32(g_buffers[i] + 4, R32(g_buffers[i - 1] + 4));
        W32(g_buffers[i] + 8, R32(g_buffers[i - 1] + 8));
    }
    W32(g_buffers[0] + 4, data);
    W32(g_buffers[0] + 8, lk);
    g_state.rt = SurfaceOf(Dev(kDevRenderTarget));
    uint32_t n = Dev(kDevSwapCount) + 1;
    SetDev(kDevSwapCount, n);
    return n;
}

// XMV overlay: the guest Play loop presents decoded frames through
// UpdateOverlay, whose guest body only records overlay state in the device;
// nothing ever reached the screen. Convert the YUY2 surface (BT.601 limited)
// into the linear back buffer, mark it dirty so Present uploads it, present.
void d3d::PresentOverlay(uint32_t surf, uint32_t src, uint32_t dst) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    if (!surf || !src || !g_backend || !g_buffers[1]) return;
    FlushQueued();
    int32_t sx = int32_t(R32(src)), sy = int32_t(R32(src + 4));
    int32_t sw = int32_t(R32(src + 8)) - sx, sh = int32_t(R32(src + 12)) - sy;
    int32_t dx = 0, dy = 0, dw = sw, dh = sh;
    if (dst) {
        dx = int32_t(R32(dst)); dy = int32_t(R32(dst + 4));
        dw = int32_t(R32(dst + 8)) - dx; dh = int32_t(R32(dst + 12)) - dy;
    }
    uint32_t bw, bh;
    gpu::SurfaceSize(SurfaceOf(g_buffers[1]), bw, bh);
    if (!dst) { dw = int32_t(bw); dh = int32_t(bh); }
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;
    uint32_t sdata = mem::VirtualFromPhysical(R32(surf + 4));
    uint32_t bdata = mem::VirtualFromPhysical(R32(g_buffers[1] + 4));
    if (!sdata || !bdata) return;
    // pitch from the surface header's size encoding (720-wide YUY2 is
    // 1472, not 1440); fall back to 64-byte alignment of the packed row
    uint32_t spitch = (uint32_t(sw) * 2 + 63) & ~63u;
    gpu::TextureDesc sd;
    if (gpu::Describe(surf, sd) && sd.pitch >= uint32_t(sw) * 2) spitch = sd.pitch;
    uint32_t bpitch = (bw * 4 + 63) & ~63u;
    // bounds-check the whole source through ReadSafe first (probe-crash lesson)
    std::vector<uint8_t> in(size_t(spitch) * uint32_t(sh));
    if (!mem::ReadSafe(sdata + uint32_t(sy) * spitch, in.data(), in.size())) return;
    uint8_t* out = static_cast<uint8_t*>(HostPtr(bdata));
    auto clamp = [](int v) { return uint8_t(v < 0 ? 0 : v > 255 ? 255 : v); };
    for (int32_t y = 0; y < dh; y++) {
        int32_t ty = dy + y;
        if (ty < 0 || ty >= int32_t(bh)) continue;
        int32_t syy = y * sh / dh;
        const uint8_t* row = &in[size_t(syy) * spitch];
        for (int32_t x = 0; x < dw; x++) {
            int32_t tx = dx + x;
            if (tx < 0 || tx >= int32_t(bw)) continue;
            int32_t sxx = x * sw / dw;
            const uint8_t* px = row + (sxx & ~1) * 2;
            int yy = (px[sxx & 1 ? 2 : 0] - 16) * 298;
            int u = px[1] - 128, v = px[3] - 128;
            uint8_t* o = out + size_t(ty) * bpitch + size_t(tx) * 4;
            o[0] = clamp((yy + 516 * u + 128) >> 8);        // B
            o[1] = clamp((yy - 100 * u - 208 * v + 128) >> 8);  // G
            o[2] = clamp((yy + 409 * v + 128) >> 8);        // R
            o[3] = 255;
        }
    }
    gpu::MarkDirty(g_buffers[1]);
    watchdog::Beat();  // a long film is not a stall
    g_backend->Present(SurfaceOf(g_buffers[1]));
    app::Pace();
}

HLE_STDCALL(D3DDevice_Clear, 6) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();  // queued draws execute before the clear
    g_probe_clears++;
    g_probe_clear_color = a[3];
    g_probe_clear_flags = a[2];
    LOG_FIRST(8, "probe: Clear count %u flags %02X color %08X z %f stencil %u", a[0], a[2], a[3], ArgF(a, 4), a[5]);
    const uint8_t* rects = a[0] && a[1] ? static_cast<const uint8_t*>(HostPtr(a[1])) : nullptr;
    if (g_backend) g_backend->Clear(g_state, a[0], rects, a[2], a[3], ArgF(a, 4), a[5]);
    return 0;
}

HLE_STDCALL(D3DDevice_CopyRects, 5) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    // PROBE 0.1.54: every CopyRects with both surfaces described.
    // The 0.1.53 carriers are BGRA32 in DXT1 allocations inside a
    // former linear surface range; a GPU-path copy into a DXT dst
    // never writes guest memory, and a memory copy refuses format
    // mismatch -- either way one log line per copy names it.
    {
        gpu::TextureDesc sd, dd;
        bool sok = gpu::Describe(a[0], sd), dok = gpu::Describe(a[3], dd);
        static std::unordered_set<uint64_t> seen_copy;
        uint64_t key = (uint64_t(a[0]) << 32) ^ a[3] ^ (uint64_t(a[2]) << 8);
        if (seen_copy.size() < 1024 && seen_copy.insert(key).second)
            LOGI("probe: copy154 src %08X fmt %02X %ux%u data %08X dst %08X fmt %02X %ux%u data %08X "
                 "count %u caller %08X",
                 a[0], sok ? sd.format : 0, sok ? sd.width : 0, sok ? sd.height : 0, sok ? sd.data : 0,
                 a[3], dok ? dd.format : 0, dok ? dd.width : 0, dok ? dd.height : 0, dok ? dd.data : 0,
                 a[2], R32(ctx.esp));
    }
    if (g_backend) g_backend->Copy(SurfaceOf(a[0]), SurfaceOf(a[3]), a[2], a[1], a[4]);
    return 0;
}

HLE_STDCALL(D3DDevice_SetViewport, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t v = a[0];
    g_state.viewport = {R32(v), R32(v + 4), R32(v + 8), R32(v + 12), GF(v + 16), GF(v + 20)};
    g_state.scissor_count = 0;
    UpdateViewportConstants();
    return 0;
}

HLE_STDCALL(D3DDevice_SetScissors, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    g_state.scissor_count = std::min<uint32_t>(a[0], 8);
    for (uint32_t i = 0; i < g_state.scissor_count * 4; i++) g_state.scissors[i] = R32(a[2] + i * 4);
    return 0;
}

HLE_STDCALL(D3DDevice_SetScreenSpaceOffset, 2) {
    g_state.ss_offset_x = ArgF(a, 0);
    g_state.ss_offset_y = ArgF(a, 1);
    UpdateViewportConstants();
    return 0;
}

// render states

HLE_FASTCALL(D3DDevice_SetRenderState_Simple, 0) {
    FlushQueued();
    // a packet whose writer never commits is drained before
    // this state write lands - the first state change of the
    // next draw is the last moment the packet's own state is
    // still the current one (section 263)
    d3d::DrainPendingLibPush();
    uint32_t method = a[0] & 0x1FFC, value = a[1];
    // PROBE 0.1.54: texture methods written through the simple
    // render-state path never reached ProbePushTex (Walk/Drain
    // only), so an inline OFFSET/FORMAT switch here was silent.
    if (method >= 0x1B00 && method < 0x1C00) {
        static std::unordered_set<uint64_t> seen_simple;
        uint64_t key = (uint64_t(method) << 32) ^ value;
        if (seen_simple.size() < 1024 && seen_simple.insert(key).second)
            LOGI("probe: pushtex154 site 3 method %04X stage %u reg %02X value %08X bound0 %08X bound1 %08X",
                 method, (method - 0x1B00) >> 6, method & 0x3C, value, g_state.textures[0],
                 g_state.textures[1]);
    }
    g_state.simple[method >> 2] = value;
    return 0;
}

HLE_STDCALL(D3DDevice_SetRenderStateNotInline, 2) {
    FlushQueued();
    uint32_t rs = a[0], v = a[1];
    if (rs < gpu::kRsDeferredFirst) {
        uint32_t method = R32(kSimpleEncode + rs * 4) & 0x1FFC;
        g_state.simple[method >> 2] = v;
        W32(kRenderState + rs * 4, v);  // titles read their states back from the library's table
    } else if (rs < gpu::kRsMax) {
        SetComplex(rs, v);
    }
    return 0;
}

#define COMPLEX_STATE(name, rs)                       \
    HLE_STDCALL(D3DDevice_SetRenderState_##name, 1) { \
        FlushQueued();                                \
        SetComplex(rs, a[0]);                         \
        return 0;                                     \
    }
COMPLEX_STATE(PSTextureModes, gpu::kRsPsTextureModes)
COMPLEX_STATE(VertexBlend, gpu::kRsVertexBlend)
COMPLEX_STATE(FogColor, gpu::kRsFogColor)
COMPLEX_STATE(FillMode, gpu::kRsFillMode)
COMPLEX_STATE(BackFillMode, gpu::kRsBackFillMode)
COMPLEX_STATE(TwoSidedLighting, gpu::kRsTwoSidedLighting)
COMPLEX_STATE(NormalizeNormals, gpu::kRsNormalizeNormals)
COMPLEX_STATE(ZEnable, gpu::kRsZEnable)
COMPLEX_STATE(StencilEnable, gpu::kRsStencilEnable)
COMPLEX_STATE(StencilFail, gpu::kRsStencilFail)
COMPLEX_STATE(FrontFace, gpu::kRsFrontFace)
COMPLEX_STATE(CullMode, gpu::kRsCullMode)
COMPLEX_STATE(TextureFactor, gpu::kRsTextureFactor)
COMPLEX_STATE(LogicOp, gpu::kRsLogicOp)
COMPLEX_STATE(EdgeAntiAlias, gpu::kRsEdgeAntiAlias)
COMPLEX_STATE(MultiSampleAntiAlias, gpu::kRsMultiSampleAntiAlias)
COMPLEX_STATE(MultiSampleMask, gpu::kRsMultiSampleMask)
COMPLEX_STATE(MultiSampleMode, gpu::kRsMultiSampleMode)
COMPLEX_STATE(MultiSampleRenderTargetMode, gpu::kRsMultiSampleRenderTargetMode)
COMPLEX_STATE(ShadowFunc, gpu::kRsShadowFunc)
COMPLEX_STATE(LineWidth, gpu::kRsLineWidth)
COMPLEX_STATE(SampleAlpha, gpu::kRsSampleAlpha)
COMPLEX_STATE(Dxt1NoiseEnable, gpu::kRsDxt1NoiseEnable)
COMPLEX_STATE(YuvEnable, gpu::kRsYuvEnable)
COMPLEX_STATE(OcclusionCullEnable, gpu::kRsOcclusionCullEnable)
COMPLEX_STATE(StencilCullEnable, gpu::kRsStencilCullEnable)
COMPLEX_STATE(RopZCmpAlwaysRead, gpu::kRsRopZCmpAlwaysRead)
COMPLEX_STATE(RopZRead, gpu::kRsRopZRead)
COMPLEX_STATE(DoNotCullUncompressed, gpu::kRsDoNotCullUncompressed)

HLE_STDCALL(D3DDevice_SetTextureState_TexCoordIndex, 2) {
    FlushQueued();
    g_state.tss[a[0] & 3][gpu::kTssTexCoordIndex] = a[1];
    W32(kTextureState + ((a[0] & 3) * kStageStates + gpu::kTssTexCoordIndex) * 4, a[1]);
    return 0;
}
HLE_STDCALL(D3DDevice_SetTextureState_BumpEnv, 3) {
    FlushQueued();
    if (a[1] >= gpu::kTssBumpEnvMat00 && a[1] <= gpu::kTssBumpEnvLOffset) g_state.tss[a[0] & 3][a[1]] = a[2];
    return 0;
}
HLE_STDCALL(D3DDevice_SetTextureState_BorderColor, 2) {
    FlushQueued();
    g_state.tss[a[0] & 3][gpu::kTssBorderColor] = a[1];
    return 0;
}
HLE_STDCALL(D3DDevice_SetTextureState_ColorKeyColor, 2) {
    FlushQueued();
    g_state.tss[a[0] & 3][gpu::kTssColorKeyColor] = a[1];
    return 0;
}
HLE_STDCALL(D3DDevice_SetTextureStageStateNotInline, 3) {
    FlushQueued();
    uint32_t stage = a[0] & 3, type = a[1], v = a[2];
    if (type < gpu::kTssCount) {
        g_state.tss[stage][type] = v;
        W32(kTextureState + (stage * kStageStates + type) * 4, v);
    }
    return 0;
}

// the XDK's transform types: view 0, projection 1, texture 2-5, world 6-9; the renderer keeps Direct3D 8's numbers
// (view 2, projection 3, texture 16, world 256). The device copy is what GetTransform reads.
HLE_STDCALL(D3DDevice_SetTransform, 2) {
    FlushQueued();
    uint32_t t = a[0];
    if (t >= 10) return 0;
    std::memcpy(HostPtr(kDevice + kDevTransforms + t * 64), HostPtr(a[1]), 64);
    uint32_t pc = t < 2 ? t + 2 : t < 6 ? t + 14 : t + 250;
    std::memcpy(g_state.transforms[pc].data(), HostPtr(a[1]), 64);
    return 0;
}

HLE_STDCALL(D3DDevice_SetMaterial, 1) {
    FlushQueued();
    std::memcpy(g_state.material.data(), HostPtr(a[0]), 17 * 4);
    return 0;
}

// the XDK keeps its own light lists, the renderer gets a copy
HLE_WRAP(D3DDevice_SetLight, 2) {
    uint32_t i = a[0], l = a[1];
    if (i < 8 && l) {
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        std::memcpy(g_state.lights[i].data(), HostPtr(l), 26 * 4);
    }
}
HLE_WRAP(D3DDevice_LightEnable, 2) {
    uint32_t i = a[0], on = a[1];
    if (i < 8) {
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        g_state.light_enable = on ? g_state.light_enable | 1u << i : g_state.light_enable & ~(1u << i);
    }
}

// resources in use

HLE_STDCALL(D3DDevice_SetTexture, 2) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();  // queued draws keep the texture they were queued with
    uint32_t stage = a[0] & 3, tex = a[1];
    uint32_t old = Dev(kDevTextures + stage * 4);
    AddRef(ctx, tex);
    SetDev(kDevTextures + stage * 4, tex);
    g_seen_tex[stage] = tex;  // keep SyncDeferred's adoption baseline in step (0.1.51)
    Release(ctx, old);
    if (tex != g_state.textures[stage]) ProbeBind("hle", stage, tex);
    g_state.textures[stage] = tex;
    W32(kDirtyFlags, R32(kDirtyFlags) | XDK_DirtyFlags_Texture);
    return 0;
}

// SetPalette(stage, palette): the colours a P8 texture of the stage looks up
HLE_STDCALL(D3DDevice_SetPalette, 2) {
    XDK_REQUIRE("d3d", XDK_KEY(CDevice_Palettes));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t stage = a[0] & 3, pal = a[1];
    uint32_t old = Dev(kDevPalettes + stage * 4);
    AddRef(ctx, pal);
    SetDev(kDevPalettes + stage * 4, pal);
    g_seen_pal[stage] = pal;  // keep SyncDeferred's adoption baseline in step (0.1.51)
    Release(ctx, old);
    g_state.palettes[stage] = pal;
    return 0;
}

// SwitchTexture(method, data, format), fastcall: a swizzled texture of the bound one's shape replaces it. It is
// bound through a header of the stage's own holding the bound texture's fields with the new data and format.
HLE_FASTCALL(D3DDevice_SwitchTexture, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    static uint32_t headers[4];
    // texture methods from 0x1B00, 0x40 per stage
    uint32_t stage = (((a[0] & 0x1FFC) - 0x1B00) >> 6) & 3, cur = g_state.textures[stage];
    uint32_t& h = headers[stage];
    if (!h) h = mem::AllocSystem(20);
    if (cur && cur != h) std::memcpy(HostPtr(h), HostPtr(cur), 20);
    W32(h + 4, a[1]);
    W32(h + 12, a[2]);
    // device slot and g_seen_tex[stage] deliberately untouched: the next
    // SyncDeferred sees no device change and keeps this synthetic header
    g_state.textures[stage] = h;
    return 0;
}

HLE_STDCALL(D3DDevice_SetStreamSource, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t n = a[0] & 15, vb = a[1], stride = a[2];
    uint32_t old = R32(kStreams + n * kStreamSize + XDK_Stream_Buffer);
    AddRef(ctx, vb);
    W32(kStreams + n * kStreamSize + XDK_Stream_Stride, stride);
    W32(kStreams + n * kStreamSize + XDK_Stream_Buffer, vb);
    Release(ctx, old);
    g_state.streams[n] = {vb, stride};
    return 0;
}

HLE_STDCALL(D3DDevice_SetIndices, 2) {
    XDK_REQUIRE("d3d", XDK_DATA(D3D_IndexData));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t ib = a[0];
    uint32_t old = Dev(kDevIndexBuffer);
    AddRef(ctx, ib);
    W32(kIndexData, ib ? R32(ib + 4) : 0);
    SetDev(kDevIndexBuffer, ib);
    SetDev(kDevBaseVertex, a[1]);
    Release(ctx, old);
    g_state.index_buffer = ib;
    g_state.index_data = ib ? R32(ib + 4) : 0;
    g_state.base_vertex = a[1];
    return 0;
}

// shaders

HLE_STDCALL(D3DDevice_CreateVertexShader, 4) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    uint32_t decl = a[0], func = a[1], out = a[2];
    auto vs = std::make_shared<gpu::VertexShader>();
    if (decl) {
        for (uint32_t i = 0; i < 1024; i++) {
            uint32_t t = R32(decl + i * 4);
            vs->decl.push_back(t);
            if (t == 0xFFFFFFFF) break;
        }
    }
    if (func) {
        uint32_t hdr = R32(func);
        vs->program_type = hdr & 0xFFFF;
        uint32_t n = hdr >> 16;
        for (uint32_t i = 0; i < n * 4; i++) vs->program.push_back(R32(func + 4 + i * 4));
    }
    gpu::ParseDeclaration(*vs);
    uint32_t rec = mem::AllocSystem(16, 16);
    vs->handle = rec | 1;
    g_vs[vs->handle] = vs;
    W32(out, vs->handle);
    LOG_FIRST(64, "d3d: vertex shader %08X, %zu decl tokens, %zu instructions, type %X", vs->handle, vs->decl.size(),
              vs->program.size() / 4, vs->program_type);
    return 0;
}

HLE_STDCALL(D3DDevice_DeleteVertexShader, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    auto it = g_vs.find(a[0]);
    if (it != g_vs.end()) {
        mem::FreeSystem(a[0] & ~1u);
        g_vs.erase(it);
    }
    return 0;
}

// (handle, data, size in and out): the program as it was given, the size alone without data or room
HLE_STDCALL(D3DDevice_GetVertexShaderFunction, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    auto it = g_vs.find(a[0]);
    uint32_t words = it == g_vs.end() ? 0 : uint32_t(it->second->program.size());
    uint32_t need = words ? 4 + words * 4 : 0, room = R32(a[2]);
    W32(a[2], need);
    if (need > room) return a[1] ? 0x88760867 : 0;  // D3DERR_MOREDATA
    if (!a[1] || !need) return 0;
    W32(a[1], it->second->program_type | words / 4 << 16);
    for (uint32_t i = 0; i < words; i++) W32(a[1] + 4 + i * 4, it->second->program[i]);
    return 0;
}

HLE_STDCALL(D3DDevice_SetVertexShader, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t h = a[0];
    g_state.vs_handle = h;
    g_state.vs = nullptr;
    if (h & 1) {
        auto it = g_vs.find(h);
        if (it != g_vs.end()) {
            g_state.vs = it->second;
            // constants declared with the shader load when it is selected
            for (auto& [reg, v] : it->second->constants)
                if (reg < 192) g_state.vsc[reg] = v;
        } else {
            LOG_FIRST(8, "d3d: SetVertexShader with unknown handle %08X", h);
        }
    }
    return 0;
}

HLE_FASTCALL(D3DDevice_SetVertexShaderConstant1Fast, 0) {
    uint32_t reg = a[0];
    if (reg < 192) std::memcpy(g_state.vsc[reg].data(), HostPtr(a[1]), 16);
    return 0;
}

HLE_FASTCALL(D3DDevice_SetVertexShaderConstant1, 0) {
    uint32_t reg = a[0];
    if (reg < 192) std::memcpy(g_state.vsc[reg].data(), HostPtr(a[1]), 16);
    return 0;
}

HLE_FASTCALL(D3DDevice_SetVertexShaderConstant4, 0) {
    uint32_t reg = a[0], src = a[1];
    for (uint32_t i = 0; i < 4 && reg + i < 192; i++) std::memcpy(g_state.vsc[reg + i].data(), HostPtr(src + i * 16), 16);
    return 0;
}

HLE_FASTCALL(D3DDevice_SetVertexShaderConstantNotInlineFast, 1) {
    uint32_t reg = a[0], src = a[1], dwords = a[2];
    for (uint32_t i = 0; i < dwords / 4 && reg + i < 192; i++) std::memcpy(g_state.vsc[reg + i].data(), HostPtr(src + i * 16), 16);
    return 0;
}

HLE_STDCALL(D3DDevice_LoadVertexShader, 2) {
    LOG_FIRST(4, "d3d: LoadVertexShader %08X at %u is not supported", a[0], a[1]);
    return 0;
}
HLE_STDCALL(D3DDevice_SelectVertexShader, 2) {
    LOG_FIRST(4, "d3d: SelectVertexShader %08X at %u is not supported", a[0], a[1]);
    return 0;
}
HLE_STDCALL(D3DDevice_SetShaderConstantMode, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    g_own_constants = a[0] & 0x10;  // D3DSCM_NORESERVEDCONSTANTS
    UpdateViewportConstants();
    return 0;
}

HLE_STDCALL(D3DDevice_CreatePixelShader, 2) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    auto ps = std::make_shared<gpu::PixelShader>();
    std::memcpy(ps->def, HostPtr(a[0]), sizeof(ps->def));
    uint32_t rec = mem::AllocSystem(16, 16);
    ps->handle = rec;
    g_ps[rec] = ps;
    W32(a[1], rec);
    return 0;
}

HLE_STDCALL(D3DDevice_DeletePixelShader, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    if (g_ps.erase(a[0])) mem::FreeSystem(a[0]);
    return 0;
}

HLE_STDCALL(D3DDevice_SetPixelShader, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    g_state.ps = nullptr;
    if (!a[0]) return 0;
    auto it = g_ps.find(a[0]);
    if (it != g_ps.end()) {
        g_state.ps = it->second;
    } else if (XDK_PixelShader_Definition != xdk::kUnknown) {
        // made by library code the title inlined: the object points at its definition, handles are reused
        static std::unordered_map<uint32_t, std::shared_ptr<gpu::PixelShader>> made;
        const void* def = HostPtr(R32(a[0] + XDK_PixelShader_Definition));
        auto& ps = made[a[0]];
        if (!ps || std::memcmp(ps->def, def, sizeof(ps->def))) {
            ps = std::make_shared<gpu::PixelShader>();
            ps->handle = a[0];
            std::memcpy(ps->def, def, sizeof(ps->def));
        }
        g_state.ps = ps;
    } else {
        LOG_FIRST(8, "d3d: SetPixelShader with unknown handle %08X", a[0]);
        return 0;
    }
    // the definition loads the combiner state like the XDK pushes it
    const uint32_t* d = g_state.ps->def;
    auto put = [&](uint32_t method, uint32_t v) { g_state.simple[method >> 2] = v; };
    for (int i = 0; i < 8; i++) {
        put(gpu::kMPsAlphaInputs + i * 4, d[0 + i]);
        put(gpu::kMPsConstant0 + i * 4, d[10 + i]);
        put(gpu::kMPsConstant1 + i * 4, d[18 + i]);
        put(gpu::kMPsAlphaOutputs + i * 4, d[26 + i]);
        put(gpu::kMPsRgbInputs + i * 4, d[34 + i]);
        put(gpu::kMPsRgbOutputs + i * 4, d[45 + i]);
    }
    put(gpu::kMPsFinalAbcd, d[8]);
    put(gpu::kMPsFinalEfgh, d[9]);
    put(gpu::kMPsCompareMode, d[42]);
    put(gpu::kMPsFinalConstant0, d[43]);
    put(gpu::kMPsFinalConstant1, d[44]);
    put(gpu::kMPsCombinerCount, d[53]);
    put(gpu::kMPsDotMapping, d[55]);
    put(gpu::kMPsInputTexture, d[56]);
    SetComplex(gpu::kRsPsTextureModes, d[54]);
    // 0.1.13 dark-menu probe: one line per distinct combiner definition, so a
    // title-vs-menu comparison names the stage/final scale that differs
    {
        static std::set<std::array<uint32_t, 60>> seen;
        std::array<uint32_t, 60> key;
        std::memcpy(key.data(), d, sizeof(key));
        if (seen.insert(key).second) {
            LOGI("probe: psdef handle %08X count %08X modes %08X final %08X %08X fc %08X %08X "
                 "rgbin %08X %08X %08X %08X rgbout %08X %08X %08X %08X ain %08X aout %08X "
                 "c0 %08X %08X c1 %08X %08X",
                 a[0], d[53], d[54], d[8], d[9], d[43], d[44], d[34], d[35], d[36], d[37], d[45], d[46], d[47],
                 d[48], d[0], d[26], d[10], d[11], d[18], d[19]);
        }
    }
    return 0;
}

HLE_STDCALL(D3DDevice_SetPixelShaderConstant, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    FlushQueued();
    uint32_t reg = a[0], src = a[1], n = a[2];
    for (uint32_t i = 0; i < n && reg + i < 16; i++) std::memcpy(g_state.psc[reg + i].data(), HostPtr(src + i * 16), 16);
    gpu::ApplyPixelConstants(g_state, reg, n);
    return 0;
}

// drawing

HLE_STDCALL(D3DDevice_DrawVertices, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));  // a visibility test begun since the last draw counts this one
    SyncDeferred();
    g_probe_draws++;
    ProbeDraw("hle", a[0], a[2], 0, nullptr);
    if (g_backend) g_backend->Draw(g_state, a[0], a[1], a[2], nullptr);
    return 0;
}

HLE_STDCALL(D3DDevice_DrawIndexedVertices, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));
    SyncDeferred();
    g_probe_draws++;
    // indexed draws stay out of the drawsum signatures, as before, but the
    // last-draws ring and the dark-menu probe still record them
    ProbeRecordDraw(a[0], a[1], 0, nullptr);
    const uint8_t* indices = a[2] ? static_cast<const uint8_t*>(HostPtr(a[2])) : nullptr;
    if (g_backend) g_backend->Draw(g_state, a[0], 0, a[1], indices);
    return 0;
}

// DrawVerticesUP(prim, count, vertices, stride): the vertices are copied to a ring the render thread reads, stream 0
// points there through a vertex buffer header for the draw. A half of the ring is written again once the draws
// that read it are done.
namespace {
constexpr uint32_t kUpRing = 4u << 20, kUpHalf = kUpRing / 2;
uint32_t g_up_ring = 0, g_up_pos = 0, g_up_header = 0, g_up_fence[2] = {};

uint32_t UpVertices(const void* src, uint32_t bytes) {
    if (!g_up_ring) {
        g_up_ring = mem::AllocContiguous(kUpRing, 0, 0xFFFFFFFF, 0x1000);
        g_up_header = mem::AllocSystem(20);
        std::memset(HostPtr(g_up_header), 0, 20);
        W32(g_up_header, 1);  // a vertex buffer, one reference
    }
    bytes = std::min(bytes, kUpHalf);
    uint32_t room = (bytes + 63) & ~63u;
    uint32_t pos = g_up_pos + room > kUpRing ? 0 : g_up_pos;
    uint32_t from = g_up_pos ? (g_up_pos - 1) / kUpHalf : 1, to = (pos + room - 1) / kUpHalf;
    if (to != from) {
        g_up_fence[from] = g_backend->Fence();
        g_backend->WaitFence(g_up_fence[to]);
    }
    std::memcpy(HostPtr(g_up_ring + pos), src, bytes);
    g_up_pos = pos + room;
    W32(g_up_header + 4, mem::PhysicalFromVirtual(g_up_ring + pos));
    return g_up_header;
}

uint32_t VertexBytes();
void DrawUp(uint32_t prim, uint32_t count, const void* vertices, uint32_t stride) {
    if (!g_backend || !count || !stride) return;
    g_probe_draws++;  // pushbuffer/immediate draws, the HLE DrawVertices pair counts itself
    SyncDeferred();
    if (prim == 6 && count == 4 && stride == 64) g_probe_quad[g_state.textures[0]]++;
    if (prim == 5 && count == 6 && stride == 48) g_probe_glyph[g_state.textures[0]]++;
    ProbeDraw("up", prim, count, stride, vertices);
    auto stream = g_state.streams[0];
    g_state.streams[0] = {UpVertices(vertices, count * stride), stride};
    const uint32_t vs = g_state.vs_handle;
    if (!(vs & 1) && VertexBytes() != stride) {
        if (stride == 24) g_state.vs_handle = 0x142;
        else if (stride == 16) g_state.vs_handle = 0x042;
    }
    if ((prim == 8 || prim == 5 || prim == 6) && stride >= 16 && stride <= 40 && count >= 40) {
        const uint8_t* v = static_cast<const uint8_t*>(vertices);
        float worst = 0; uint32_t wi = 0;
        for (uint32_t q = 0; q + 4 <= count; q += (prim == 5 ? 1 : 4)) {
            float lo[3] = {1e30f,1e30f,1e30f}, hi[3] = {-1e30f,-1e30f,-1e30f};
            for (uint32_t i = q; i < q + (prim == 5 ? 3 : 4); i++)
                for (int c = 0; c < 3; c++) {
                    float f; std::memcpy(&f, v + i * stride + c * 4, 4);
                    if (f < lo[c]) lo[c] = f;
                    if (f > hi[c]) hi[c] = f;
                }
            float d = 0;
            for (int c = 0; c < 3; c++) d += (hi[c]-lo[c])*(hi[c]-lo[c]);
            if (d > worst) { worst = d; wi = q; }
        }
        static uint32_t probe = 0;
        if (worst > 120.0f * 120.0f && (probe++ % 20) == 0) {
            float p0[3], p2[3];
            std::memcpy(p0, v + wi * stride, 12);
            std::memcpy(p2, v + (wi + 2) * stride, 12);
            LOGI("d3d: quad probe prim %u stride %u count %u worst quad %u diag %.0f v0 %.0f %.0f %.0f v2 %.0f %.0f %.0f",
                 prim, stride, count, wi, std::sqrt(worst), p0[0],p0[1],p0[2], p2[0],p2[1],p2[2]);
        }
    }
    g_backend->Draw(g_state, prim, 0, count, nullptr);
    g_state.vs_handle = vs;
    g_state.streams[0] = stream;
}

// bytes per vertex of the bound format: stream 0 of the FVF or of the shader's declaration
uint32_t VertexBytes() {
    if (g_state.vs_handle & 1) return g_state.vs ? g_state.vs->stream_stride[0] : 0;
    gpu::VertexShader fvf;
    gpu::FvfInputs(g_state.vs_handle, fvf);
    return fvf.stream_stride[0];
}

uint32_t g_push_begin = 0;
}  // namespace

// library-segment drain coverage (section 261): counted as
// they happen, summarised once in a while at Swap - the
// LOG_FIRST caps on the individual lines hide exactly the
// counts a coverage question needs
uint32_t g_lib_stats_commit = 0, g_lib_stats_instream = 0, g_lib_stats_scan = 0,
         g_lib_stats_stop = 0, g_lib_stats_resync = 0, g_lib_stats_rescued = 0,
         g_lib_stats_empty = 0;

// Begin/End immediate mode. Titles inline Begin and the vertex data calls, so their commands are read from the scratch buffer.
namespace d3d {
uint32_t PacketBegin(uint32_t p, uint32_t to);  // defined with the packet scanner below
namespace {
uint32_t g_im_prim = 0, g_im_mask = 0;  // open primitive, slots it wrote
float g_im_attr[64];                    // 16 slots of x y z w
std::vector<float> g_im_vertices;       // every slot per vertex
std::vector<uint32_t> g_im_inline;      // vertices sent as one inline array instead of per-slot writes

// visibility tests: depth passing pixels are counted while enabled, a report gets the count since the clear,
// at a physical address in the first 16 MB
void ApplyVisibilityMethod(uint32_t m, uint32_t v) {
    constexpr uint32_t kReportAddressMask = 0xFFFFFF;
    if (m == gpu::kMCountEnable) g_state.simple[gpu::kMCountEnable >> 2] = v;
    if (!g_backend) return;
    if (m == gpu::kMClearReport) g_backend->ClearReport();
    if (m == gpu::kMGetReport) g_backend->GetReport(mem::VirtualFromPhysical(v & kReportAddressMask));
}

// PROBE 0.1.53: NV2A texture methods (0x1B00 + stage*0x40: offset,
// format, address, control, filter, image rect, palette) written
// inline land in simple[] today and never become a bind, so a title
// switching texture data that way keeps the previous texture bound
// with no log line. Name every distinct write; zero lines kills it.
void ProbePushTex(uint32_t m, uint32_t v, int site) {
    if (m < 0x1B00 || m >= 0x1C00) return;
    static std::unordered_set<uint64_t> seen_push;
    uint64_t key = (uint64_t(m) << 32) ^ v;
    if (seen_push.size() < 1024 && seen_push.insert(key).second)
        LOGI("probe: pushtex153 site %d method %04X stage %u reg %02X value %08X bound0 %08X bound1 %08X",
             site, m, (m - 0x1B00) >> 6, m & 0x3C, v, g_state.textures[0], g_state.textures[1]);
}

// draws the open primitive: the slots it wrote are FLOAT4 inputs of the bound program, or of the fixed pipeline
void EndPrimitive() {
    struct Made {
        std::shared_ptr<gpu::VertexShader> from, vs;
    };
    // the render thread tells shaders apart by pointer: one object per program and slot set, the program kept alive
    static std::map<std::pair<gpu::VertexShader*, uint32_t>, Made> made;
    static std::vector<float> packed;
    uint32_t prim = g_im_prim, count = uint32_t(g_im_vertices.size() / 64), handle = g_state.vs_handle;
    g_im_prim = 0;
    if (!prim || !count) return;
    if (!(handle & 1) && (handle & 0xE) == 4) LOG_FIRST(1, "d3d: pretransformed immediate mode vertices are not supported");
    auto bound = g_state.vs, from = handle & 1 ? bound : nullptr;
    Made& m = made[{from.get(), g_im_mask}];
    if (!m.vs) {
        m.from = from;
        m.vs = std::make_shared<gpu::VertexShader>();
        if (from) {
            m.vs->program = from->program;
            m.vs->program_type = from->program_type;
        }
        for (uint32_t s = 0; s < 16; s++)
            if (g_im_mask >> s & 1) {
                m.vs->inputs[s] = {0, m.vs->stream_stride[0], 0x42};
                m.vs->stream_stride[0] += 16;
            }
    }
    packed.clear();
    for (uint32_t v = 0; v < count; v++)
        for (uint32_t s = 0; s < 16; s++)
            if (g_im_mask >> s & 1) packed.insert(packed.end(), &g_im_vertices[v * 64 + s * 4], &g_im_vertices[v * 64 + s * 4] + 4);
    g_state.vs = m.vs;
    g_state.vs_handle = handle | 1;
    DrawUp(prim, count, packed.data(), m.vs->stream_stride[0]);
    g_state.vs = bound;
    g_state.vs_handle = handle;
}

// reads the commands pushed since the last call: vertex data between a begin and an end is drawn, visibility tests
// are run, the rest is skipped
void Walk(uint32_t end) {
    if (!g_walk || end < g_walk || end > g_scratch_push + g_scratch_size) return;
    for (uint32_t p = g_walk; p + 4 <= end;) {
        // count in bits 18 to 28, bit 30 keeps the method for every value
        uint32_t head = R32(p), method = head & 0x1FFC, n = (head >> 18) & 0x7FF;
        p += 4;
        if ((head & 0xA0030003) || n * 4 > end - p) break;  // anything but a method header
        for (uint32_t i = 0; i < n; i++, p += 4) {
            uint32_t m = head & 0x40000000 ? method : method + i * 4, v = R32(p);
            float f, *a = g_im_attr;
            bool last = true;  // the slot's last component
            std::memcpy(&f, &v, 4);
            ApplyVisibilityMethod(m, v);
            if (m == 0x17FC) {  // begin/end, 0 ends
                if (v) {
                    LOG_FIRST(24, "d3d: walk begin prim %u", v);
                    g_im_prim = v;
                    g_im_mask = 0;
                    g_im_vertices.clear();
                    g_im_inline.clear();
                } else if (!g_im_inline.empty()) {
                    // the primitive's vertices came as one inline array: whole vertices in the
                    // bound format, drawn the way the push-buffer export draws them. Particle
                    // systems submit this way - per-slot writes never happen for them, so
                    // without this branch their primitive ended with no vertices at all.
                    uint32_t stride = VertexBytes(), bytes = uint32_t(g_im_inline.size()) * 4;
                    if (g_im_prim == 8 && bytes % 24 == 0) stride = 24;
                    if ((!stride || bytes % stride) && bytes % 24 == 0) stride = 24;
                    LOG_FIRST(16, "d3d: walk inline draw prim %u dwords %u stride %u", g_im_prim, uint32_t(g_im_inline.size()), stride);
                    if (stride && bytes % stride == 0) DrawUp(g_im_prim, bytes / stride, g_im_inline.data(), stride);
                    else LOG_FIRST(8, "d3d: Walk inline primitive %u dropped, %u bytes of vertices of %u", g_im_prim, bytes, stride);
                    g_im_prim = 0;
                    g_im_mask = 0;
                    g_im_vertices.clear();
                    g_im_inline.clear();
                } else {
                    EndPrimitive();
                }
                continue;
            } else if (m == 0x1818) {  // inline vertex array: raw dwords of whole vertices
                if (g_im_prim) g_im_inline.push_back(v);
                continue;
            } else if (m >= 0x1880 && m < 0x1900) {  // 2 floats, z = 0 and w = 1
                a += (m - 0x1880) / 8 * 4;
                last = (m - 0x1880) / 4 & 1;
                a[last] = f;
                a[2] = 0;
                a[3] = 1;
            } else if (m >= 0x1940 && m < 0x1980) {  // 4 bytes
                a += (m - 0x1940) / 4 * 4;
                for (int c = 0; c < 4; c++) a[c] = (v >> c * 8 & 0xFF) / 255.0f;
            } else if (m >= 0x1A00 && m < 0x1B00) {  // 4 floats
                a += (m - 0x1A00) / 16 * 4;
                last = ((m - 0x1A00) / 4 & 3) == 3;
                a[(m - 0x1A00) / 4 & 3] = f;
            } else if (m >= 0x1500 && m < 0x150C) {  // position, 3 floats and w = 1
                last = m == 0x1508;
                a[(m - 0x1500) / 4] = f;
                a[3] = 1;
            } else if (m >= 0x1518 && m < 0x1528) {  // position, 4 floats
                last = m == 0x1524;
                a[(m - 0x1518) / 4] = f;
            } else {
                // State written inline (LTCG library code) into the scratch
                // pushbuffer must land in the simple state, exactly as in
                // DrainPushImpl/EndPush below. Dropping it here (pre-0.1.19)
                // drew per-material state changes (alpha test, zfunc/zwrite,
                // blend) with whatever state was left over - selective
                // see-through objects and, likely, the loading squares
                // alpha-tested away. Vertex ranges are handled above.
                ProbePushTex(m, v, 0);
                if (m >> 2 < g_state.simple.size()) g_state.simple[m >> 2] = v;
                continue;
            }
            if (!g_im_prim) continue;
            g_im_mask |= 1u << (a - g_im_attr) / 4;
            if (a == g_im_attr && last) g_im_vertices.insert(g_im_vertices.end(), g_im_attr, g_im_attr + 64);
        }
    }
    g_walk = end;
}

// the library's own pushbuffer, drained at its commit points: the same method
// stream as the scratch buffer, except that state writes land in the simple
// state (no export carries them for the library's internal clients) and a
// primitive is assembled from per-slot writes or an inline array, whichever
// the stream used. Used by the particle classes' draw, among others.
void DrainPushImpl(uint32_t from, uint32_t to) {
    LOG_FIRST(8, "d3d: lib push drain %08X..%08X (%u bytes)", from, to, to - from);
    g_im_prim = 0;
    g_im_mask = 0;
    g_im_vertices.clear();
    g_im_inline.clear();
    uint32_t pkt_hdr = 0;  // the open primitive's begin header, cleared once it is drawn
    for (uint32_t p = from; p + 4 <= to;) {
        uint32_t head = R32(p), method = head & 0x1FFC, n = (head >> 18) & 0x7FF;
        const uint32_t cmd = p;
        p += 4;
        if ((head & 0xA0030003) || n * 4 > to - p) {
            LOG_FIRST(8, "d3d: lib push stops at command %08X, %u bytes before the end", head, to - p);
            g_lib_stats_stop++;
            // the neighbourhood of the first few stops names
            // the command this parse does not model (section
            // 261): the last good command, the failed dword
            // and what follows it
            {
                static int dumps = 0;
                if (dumps < 12) {
                    dumps++;
                    const uint32_t s = cmd >= from + 16 ? cmd - 16 : from;
                    LOGI("d3d: lib stop %08X at %08X: %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X",
                         head, cmd, R32(s), R32(s + 4), R32(s + 8), R32(s + 12), R32(s + 16), R32(s + 20),
                         R32(s + 24), R32(s + 28), R32(s + 32), R32(s + 36), R32(s + 40), R32(s + 44));
                }
            }
            // resync (section 261): the stream mixes in content
            // this parse does not model, and abandoning the
            // rest of the range cost every packet after the
            // first - on beta-1.71 the walk stopped inside
            // vertex data with whole packets behind it. Scan
            // forward for the next packet that validates and
            // resume the parse there; the trailing scanner
            // stays as the net for ranges with none.
            uint32_t q = cmd + 4;
            for (; q + 16 <= to && !PacketBegin(q, to); q += 4) {
            }
            if (q + 16 > to) break;
            LOG_FIRST(8, "d3d: lib push resync at %08X, %u bytes skipped", q, q - cmd);
            g_lib_stats_resync++;
            pkt_hdr = 0;
            g_im_prim = 0;
            g_im_mask = 0;
            g_im_vertices.clear();
            g_im_inline.clear();
            p = q;
            continue;
        }
        for (uint32_t i = 0; i < n; i++, p += 4) {
            uint32_t m = head & 0x40000000 ? method : method + i * 4, v = R32(p);
            float f, *a = g_im_attr;
            bool last = true;
            std::memcpy(&f, &v, 4);
            ApplyVisibilityMethod(m, v);
            if (m == 0x17FC) {  // begin/end, 0 ends
                if (v) {
                    pkt_hdr = cmd;
                    g_im_prim = v;
                    g_im_mask = 0;
                    g_im_vertices.clear();
                    g_im_inline.clear();
                } else if (!g_im_inline.empty()) {
                    uint32_t stride = VertexBytes(), bytes = uint32_t(g_im_inline.size()) * 4;
                    LOG_FIRST(16, "d3d: lib push inline draw prim %u dwords %u stride %u", g_im_prim, uint32_t(g_im_inline.size()), stride);
                    // the packet writer's vertex is fixed at four
                    // dwords (section 260): when the bound format
                    // does not divide the array, fall back to it
                    // instead of dropping the primitive - at Swap
                    // time the bound format is whatever the frame
                    // drew last, and beta-1.61's walk dropped the
                    // fountain's packet on exactly that
                    if ((!stride || bytes % stride) && bytes % 16 == 0) stride = 16;
                    // quad packets are the particle family at 24
                    // bytes a vertex; at drain time the bound format
                    // is stale and the 16 fallback reinterpreted
                    // diffuse/UV as positions, drawing the flame
                    // trail as a giant ribbon (beta-1.194 log:
                    // prim 8 stride 16 bbox diag 4161)
                    if (g_im_prim == 8 && bytes % 24 == 0) stride = 24;
                    if (stride && bytes % stride == 0) {
                        // flame-trail guard: one packet whose vertices
                        // span an absurd distance draws as a giant
                        // stretched ribbon; log its shape and skip it
                        float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
                        for (uint32_t vi = 0; vi < bytes / stride; vi++)
                            for (int c = 0; c < 3; c++) {
                                float pos;
                                std::memcpy(&pos, g_im_inline.data() + (vi * stride + c * 4) / 4, 4);
                                if (pos < lo[c]) lo[c] = pos;
                                if (pos > hi[c]) hi[c] = pos;
                            }
                        const float dx = hi[0] - lo[0], dy = hi[1] - lo[1], dz = hi[2] - lo[2];
                        const float diag = std::sqrt(dx * dx + dy * dy + dz * dz);
                        // only the particle families: stride 40 packets
                        // are level geometry whose position is not the
                        // first three floats, and the guard skipped
                        // them on a garbage bbox (beta-1.192 log)
                        if (stride <= 24 && diag > 1200.0f) {
                            LOG_FIRST(24, "d3d: lib push packet skipped, prim %u stride %u bytes %u bbox diag %.0f lo %.0f %.0f %.0f hi %.0f %.0f %.0f",
                                      g_im_prim, stride, bytes, diag, lo[0], lo[1], lo[2], hi[0], hi[1], hi[2]);
                        } else {
                            DrawUp(g_im_prim, bytes / stride, g_im_inline.data(), stride);
                        }
                        g_lib_stats_instream++;
                        // drawn in-stream: clear the begin header
                        // so the scanner sharing this drain, and
                        // any later drain of the same range, does
                        // not draw the packet a second time. The
                        // segment is scratch the library never
                        // reads back.
                        if (pkt_hdr) *reinterpret_cast<uint32_t*>(g_base + pkt_hdr) = 0;
                    }
                    else LOG_FIRST(8, "d3d: lib push inline primitive %u dropped, %u bytes of vertices of %u", g_im_prim, bytes, stride);
                    pkt_hdr = 0;
                    g_im_prim = 0;
                    g_im_mask = 0;
                    g_im_vertices.clear();
                    g_im_inline.clear();
                } else {
                    // no inline array: a per-slot primitive, or
                    // an empty packet - a system with no live
                    // particles writes a begin and an end with
                    // nothing between (section 264)
                    if (g_im_vertices.empty()) g_lib_stats_empty++;
                    EndPrimitive();
                }
                continue;
            }
            if (m == 0x1818) {  // inline vertex array
                if (g_im_prim) g_im_inline.push_back(v);
                continue;
            }
            if (m >= 0x1880 && m < 0x1900) {  // 2 floats, z = 0 and w = 1
                a += (m - 0x1880) / 8 * 4;
                last = (m - 0x1880) / 4 & 1;
                a[last] = f;
                a[2] = 0;
                a[3] = 1;
            } else if (m >= 0x1940 && m < 0x1980) {  // 4 bytes
                a += (m - 0x1940) / 4 * 4;
                for (int c = 0; c < 4; c++) a[c] = (v >> c * 8 & 0xFF) / 255.0f;
            } else if (m >= 0x1A00 && m < 0x1B00) {  // 4 floats
                a += (m - 0x1A00) / 16 * 4;
                last = ((m - 0x1A00) / 4 & 3) == 3;
                a[(m - 0x1A00) / 4 & 3] = f;
            } else if (m >= 0x1500 && m < 0x150C) {  // position, 3 floats and w = 1
                last = m == 0x1508;
                a[(m - 0x1500) / 4] = f;
                a[3] = 1;
            } else if (m >= 0x1518 && m < 0x1528) {  // position, 4 floats
                last = m == 0x1524;
                a[(m - 0x1518) / 4] = f;
            } else {
                ProbePushTex(m, v, 1);
                if (m >> 2 < g_state.simple.size()) g_state.simple[m >> 2] = v;
                continue;
            }
            if (!g_im_prim) continue;
            g_im_mask |= 1u << (a - g_im_attr) / 4;
            if (a == g_im_attr && last) g_im_vertices.insert(g_im_vertices.end(), g_im_attr, g_im_attr + 64);
        }
    }
    g_im_prim = 0;
    g_im_mask = 0;
    g_im_vertices.clear();
    g_im_inline.clear();
}
}  // namespace

// a packet begins at p when the rigid head of the shape
// validates: the begin header, a primitive the packet
// writers use and a first inline chunk that fits in the
// range (section 234). Returns the primitive, or 0 when the
// bytes there are not a packet head. The ordered parse
// resyncs on this (section 261); the scanner below
// additionally demands the end marker right after a single
// chunk before it draws the packet itself.
uint32_t PacketBegin(uint32_t p, uint32_t to) {
    if (p + 16 > to || R32(p) != 0x000417FC) return 0;
    const uint32_t prim = R32(p + 4);
    const uint32_t hdr = R32(p + 8);
    const uint32_t n = (hdr >> 18) & 0x7FF;
    // n only has to hold one whole vertex: the scanner's old
    // floor of 17 blinded it to small packets - a system with
    // a single live particle writes a 16-dword packet, and a
    // multi-chunk packet may open with a short first chunk.
    // The primitive set is the writer family's: quad lists
    // (the sprite classes), triangle lists (the trail class)
    // and line lists (section 263's audit of the vtables).
    if (prim != 8 && prim != 5 && prim != 2) return 0;
    return (hdr & 0x1FFC) == 0x1818 && (hdr & 0x40000000) && n >= 4 && p + 12 + n * 4 <= to ? prim : 0;
}

// the particle classes' packets have a rigid shape - begin,
// a primitive, one inline vertex array, begin/end - and the
// ordered parse above can lose its place in the library's
// mixed stream before it reaches them (section 234). Scan
// for the shape directly and draw what validates; a false
// candidate costs four bytes of scanning. A drawn packet's
// header is cleared: the segment is scratch the library
// never reads back, and clearing keeps overlapping scans
// from drawing the same packet twice.
uint32_t ScanLibPackets(uint32_t from, uint32_t to) {
    uint32_t found = 0;
    for (uint32_t p = from; p + 16 <= to;) {
        const uint32_t prim = PacketBegin(p, to);
        if (!prim) { p += 4; continue; }
        const uint32_t n = (R32(p + 8) >> 18) & 0x7FF;
        const uint32_t end = p + 12 + n * 4;
        if (end + 8 > to || R32(end) != 0x000417FC || R32(end + 4) != 0) { p += 4; continue; }
        uint32_t stride = VertexBytes();
        const uint32_t bytes = n * 4;
        if (!stride || bytes % stride) stride = bytes % 16 == 0 ? 16 : 0;
        if (prim == 8 && bytes % 24 == 0) stride = 24;
        LOG_FIRST(8, "d3d: lib packet prim %u dwords %u stride %u", prim, n, stride);
        if (stride) {
            DrawUp(prim, bytes / stride, g_base + p + 12, stride);
            g_lib_stats_scan++;
            *reinterpret_cast<uint32_t*>(g_base + p) = 0;
            found++;
        }
        p = end + 8;
    }
    return found;
}

void DrainPush(uint32_t from, uint32_t to) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    if (to > from) {
        DrainPushImpl(from, to);
        ScanLibPackets(from, to);
        // completeness (section 264): a packet the ordered
        // parse lost - its begin eaten as another command's
        // values, the usual way - keeps its begin header
        // standing, and the scanner above cannot take it when
        // it spans several chunks. Walk from each surviving
        // begin with a clean assembly; a begin the walk also
        // cannot complete ends the pass, so a corrupt
        // candidate costs one extra parse, never a loop.
        for (int pass = 0; pass < 64; pass++) {
            uint32_t p = from;
            while (p + 16 <= to && !PacketBegin(p, to)) p += 4;
            if (p + 16 > to) break;
            const uint32_t before = g_lib_stats_instream + g_lib_stats_empty;
            g_im_prim = 0;
            g_im_mask = 0;
            g_im_vertices.clear();
            g_im_inline.clear();
            DrainPushImpl(p, to);
            const uint32_t done = g_lib_stats_instream + g_lib_stats_empty;
            if (done == before) {
                // a begin that validates but whose packet no
                // parse can complete: name it, so a residual
                // loss is visible in the log instead of silent
                LOG_FIRST(8, "d3d: lib packet at %08X validates but does not complete", p);
                break;
            }
            g_lib_stats_rescued += done - before;
        }
    }
}

// the library pushbuffer's segment (section 226): the base is the
// lowest write pointer the allocator ever hands out, the end is
// the device's own bound. The frame drain needs no commit and no
// kick: at Swap time the write pointer still names the end of
// everything the library built this frame.
uint32_t g_lib_seg_base = 0, g_lib_seg_end = 0, g_lib_high = 0;
uint32_t g_lib_done = 0;  // the end of the last committed range drained at its commit (section 260)

void NotePushAlloc(uint32_t cur, uint32_t end) {
    if (cur && (!g_lib_seg_base || cur < g_lib_seg_base)) g_lib_seg_base = cur;
    if (end) g_lib_seg_end = end;
    // the allocator's fit check reads the committed write
    // pointer, so every allocation entry after a packet is
    // written sees that packet's end - remember the peak
    if (cur > g_lib_high) g_lib_high = cur;
}

void DrainLibPushFrame() {
    if (!g_lib_seg_base || !g_lib_seg_end) return;
    const uint32_t dev = R32(0x122E10);
    if (!dev) return;
    const uint32_t w = R32(dev);
    // the pointer itself may already be reset by the time
    // Swap runs; the frame's high-water mark still names
    // the end of what was written, and the bytes are there
    const uint32_t hi = w > g_lib_high ? w : g_lib_high;
    if (hi > g_lib_seg_base && hi <= g_lib_seg_end && hi > g_lib_done) {
        // only the span the commits have not covered: with the
        // commit drain in place (section 260) and the commit
        // pointer stored again (section 262), rewalking from
        // the base just glides through drawn packets' remains
        // and stops on their vertex data - beta-1.72's log
        // counted those stops by the thousand
        DrainPush(g_lib_done > g_lib_seg_base ? g_lib_done : g_lib_seg_base, hi);
        g_lib_done = hi;
    }
    // packets also sit above the high-water mark: a writer
    // family exists whose draws never call the commit export
    // at all (section 261), so their packets are only found
    // by scanning. Drawn packets are cleared, so a packet
    // left over from the frame before is drawn at most once
    // more.
    if (g_lib_seg_end > hi) {
        const uint32_t found = ScanLibPackets(hi > g_lib_seg_base ? hi : g_lib_seg_base, g_lib_seg_end);
        if (found) LOG_FIRST(16, "d3d: lib packets above the high-water mark: %u", found);
    }
    g_lib_high = g_lib_seg_base;
    // the coverage summary (section 261): how the segment's
    // packets were drawn in the last stretch - at their
    // commits in-stream, by the scanner, or not at all (the
    // stops and resyncs say why not)
    {
        static uint32_t frames = 0;
        if (++frames >= 300) {
            frames = 0;
            if (g_lib_stats_commit || g_lib_stats_instream || g_lib_stats_scan || g_lib_stats_stop)
                LOGI("d3d: lib coverage: %u commit drains, %u in-stream draws, %u empty, %u rescued, %u scanner draws, %u stops, %u resyncs",
                     g_lib_stats_commit, g_lib_stats_instream, g_lib_stats_empty, g_lib_stats_rescued,
                     g_lib_stats_scan, g_lib_stats_stop, g_lib_stats_resync);
            g_lib_stats_commit = g_lib_stats_instream = g_lib_stats_scan = g_lib_stats_stop =
                g_lib_stats_resync = g_lib_stats_rescued = g_lib_stats_empty = 0;
        }
    }
}

// D3DDevice_EndPush is the library's commit (section 260): the
// packet writer calls it the moment a submission is complete,
// on the guest thread, with the submitter's own state still
// current. Drain each committed range there - in frame order,
// at its own moment - instead of at Swap, where the bound
// format and texture belong to whatever the frame drew last
// (beta-1.61: the fountain's packet was dropped on a foreign
// 28-byte format, and the scanner's copy drew with the frame's
// leftover state and showed nothing). The runtime binds the
// address to the HLE export, so the guest's own commit body -
// and the witness hook inside it - never runs; this HLE-side
// drain is the only place the commit can be honoured.
void CommitLibPush(uint32_t end) {
    if (!g_lib_seg_base || !g_lib_seg_end) return;
    if (end <= g_lib_seg_base || end > g_lib_seg_end) return;
    uint32_t from = g_lib_done;
    if (from < g_lib_seg_base || from >= end) from = g_lib_seg_base;  // first commit, or the buffer reset since
    if (end > from) {
        DrainPush(from, end);
        g_lib_stats_commit++;
    }
    g_lib_done = end;
}

// one writer family never calls the commit export at all
// (section 263's audit: sub_0004C020 and its continuations
// contain no EndPush): its packets sit in the segment until
// the next writer's commit or the frame's end, and by then
// the next writer's state has replaced its own, so the
// packet draws with a foreign texture and shader or not at
// all. Drain the pending span while the owner's state is
// still current - the caller is the first state write of
// whatever draws next (every particle head's setup opens
// with SetRenderState_Simple calls, before it touches a
// transform, texture or shader).
void DrainPendingLibPush() {
    if (!g_lib_seg_base) return;
    const uint32_t dev = R32(0x122E10);
    if (!dev) return;
    const uint32_t w = R32(dev);
    uint32_t from = g_lib_done;
    if (from < g_lib_seg_base) from = g_lib_seg_base;  // nothing committed yet this session
    if (w > from && w <= g_lib_seg_end) {
        DrainPush(from, w);
        g_lib_done = w;
        g_lib_stats_commit++;
    }
}
}  // namespace d3d

HLE_STDCALL(D3DDevice_DrawVerticesUP, 4) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));
    DrawUp(a[0], a[1], HostPtr(a[2]), a[3]);
    return 0;
}

// BeginPush(dwords) hands out room for raw hardware commands, EndPush(end) runs what the title wrote there:
// a primitive between two begin/end writes with its vertices inline, any other method as a simple state.
HLE_STDCALL(D3DDevice_BeginPush, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    g_push_begin = ScratchPush(a[0] * 4);
    return g_push_begin;
}

HLE_STDCALL(D3DDevice_EndPush, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    constexpr uint32_t kBeginEnd = 0x17FC, kInlineArray = 0x1818;
    static std::vector<uint32_t> vertices;
    const bool scratch = g_push_begin != 0;  // a BeginPush submission, not a library commit
    uint32_t prim = 0;
    for (uint32_t p = g_push_begin, end = a[0]; g_push_begin && p + 4 <= end;) {
        // count in bits 18 to 28, bit 30 keeps the method for every value
        uint32_t head = R32(p), method = head & 0x1FFC, n = (head >> 18) & 0x7FF;
        p += 4;
        if ((head & 0xA0030003) || n * 4 > end - p) {  // anything but a method header
            LOG_FIRST(8, "d3d: EndPush stops at command %08X, %u bytes before the end", head, end - p);
            break;
        }
        for (uint32_t i = 0; i < n; i++, p += 4) {
            uint32_t m = head & 0x40000000 ? method : method + i * 4, v = R32(p);
            ApplyVisibilityMethod(m, v);
            if (m == kInlineArray) {
                if (prim) vertices.push_back(v);
            } else if (m != kBeginEnd) {
                ProbePushTex(m, v, 2);
                if (m >> 2 < g_state.simple.size()) g_state.simple[m >> 2] = v;
            } else if (v) {
                prim = v;
                vertices.clear();
            } else if (prim) {
                uint32_t stride = VertexBytes(), bytes = uint32_t(vertices.size()) * 4;
                if (stride && bytes % stride == 0) DrawUp(prim, bytes / stride, vertices.data(), stride);
                else LOG_FIRST(8, "d3d: EndPush primitive %u dropped, %u bytes of vertices of %u", prim, bytes, stride);
                prim = 0;
            }
        }
    }
    g_push_begin = 0;
    ScratchPush();
    // the library's own clients never BeginPush: for them this
    // call commits what they wrote into the device pushbuffer,
    // and the committed range is drained at the commit, while
    // the submitter's state is still the current one (section
    // 260)
    if (!scratch) {
        d3d::CommitLibPush(a[0]);
        // the guest body of this export is three instructions:
        // it stores the new pointer into the device context,
        // and the allocator hands that pointer out as the next
        // write position. The HLE replaced the body and never
        // stored (section 262): allocations kept starting at
        // the end of the previous reservation instead of the
        // previous packet, and every pointer-following drain
        // chased reservation ends through the gaps. Store it
        // as the guest would, for the segment this export's
        // writers use.
        if (a[0] >= d3d::g_lib_seg_base && a[0] <= d3d::g_lib_seg_end) {
            const uint32_t dev = R32(0x122E10);
            if (dev) *reinterpret_cast<uint32_t*>(g_base + dev) = a[0];
        }
    }
    return a[0];
}

// frame buffer compression tiles are the console's memory controller's business
HLE_STDCALL(D3DDevice_SetTile, 2) { return 0; }

// the library's Begin pushes the start of the primitive, here it is opened
HLE_STDCALL(D3DDevice_Begin, 1) {
    XDK_REQUIRE("d3d", XDK_KEY(CDevice_Flags));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));
    g_im_prim = a[0];
    g_im_mask = 0;
    g_im_vertices.clear();
    SetDev(XDK_CDevice_Flags, Dev(XDK_CDevice_Flags) | 0x800);
    return 0;
}
// the library's End pushes the end of the primitive, here it is drawn
HLE_STDCALL(D3DDevice_End, 0) {
    XDK_REQUIRE("d3d", XDK_KEY(CDevice_Flags));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Walk(Dev(kDevPush));
    EndPrimitive();
    SetDev(XDK_CDevice_Flags, Dev(XDK_CDevice_Flags) & ~0x1800u);
    return 0;
}
