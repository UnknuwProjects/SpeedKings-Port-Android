// XMV movie playback stays recompiled guest code (the XMV section); the host only watches it for now.
// The intro films end in ~0.1 s on device, so every XMV entry point the game calls is wrapped and
// logged with its return value, and the overlay surface the guest presents is censused. Nothing here
// changes guest behaviour: each wrapper calls the recompiled body with the arguments untouched.
#include <atomic>
#include <cstdint>
#include <cstring>
#include <vector>

#include "core/log.h"
#include "xdk/d3d8.h"
#include "xdk/hle.h"

using namespace kernel;

namespace {

std::atomic<int> g_frames{0};    // GetNextFrame calls since the last Play
std::atomic<int> g_presents{0};  // UpdateOverlay calls since the last Play

// probe derefs go through ReadSafe (0.1.11 audit): a stale decoder/surface
// pointer must log 0, never fault like the texuniq probe did at 111.972 s
uint32_t SafeR32(uint32_t va) {
    uint32_t v = 0;
    if (va) mem::ReadSafe(va, &v, 4);
    return v;
}

const char* GuestStr(uint32_t va, char* buf, size_t n) {
    if (!va) return "(null)";
    static char safe[128];
    if (!mem::ReadSafe(va, safe, sizeof(safe))) return "(unreadable)";
    safe[sizeof(safe) - 1] = 0;
    const char* s = safe;
    size_t i = 0;
    while (i + 1 < n && s[i]) {
        buf[i] = s[i] >= 32 && s[i] < 127 ? s[i] : '?';
        i++;
    }
    buf[i] = 0;
    return buf;
}

// decoder fields the guest's own GetNextFrame branches on (0x17A9E3): +0x40/+0x44 size, +0x48 audio
// streams, +0x50/+0x60/+0x6C packet state, +0x78 the terminate byte TerminatePlayback sets
void LogDecoder(const char* where, uint32_t dec) {
    if (!dec) return;
    LOGI("probe: xmv %s dec %08X size %ux%u audio %u f50 %08X f60 %08X f64 %08X f6C %08X term %u", where, dec,
         SafeR32(dec + 0x40), SafeR32(dec + 0x44), SafeR32(dec + 0x48), SafeR32(dec + 0x50), SafeR32(dec + 0x60), SafeR32(dec + 0x64),
         SafeR32(dec + 0x6C), SafeR32(dec + 0x78) & 0xFF);
}

}  // namespace

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_CreateDecoderForFile));
X86_FUNC(GUEST(XMVDecoder_CreateDecoderForFile)) {
    uint32_t flags = R32(ctx.esp + 4), name = R32(ctx.esp + 8), out = R32(ctx.esp + 12);
    char buf[128];
    GuestStr(name, buf, sizeof(buf));
    GUEST_ORIG(XMVDecoder_CreateDecoderForFile)(ctx, base);
    LOGI("probe: xmv CreateDecoderForFile flags %u name %s -> %08X dec %08X", flags, buf, ctx.eax,
         out ? SafeR32(out) : 0);
    if (out) LogDecoder("created", SafeR32(out));
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_CloseDecoder));
X86_FUNC(GUEST(XMVDecoder_CloseDecoder)) {
    uint32_t dec = R32(ctx.esp + 4);
    LogDecoder("close", dec);
    GUEST_ORIG(XMVDecoder_CloseDecoder)(ctx, base);
    LOGI("probe: xmv CloseDecoder dec %08X -> %08X", dec, ctx.eax);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_GetVideoDescriptor));
X86_FUNC(GUEST(XMVDecoder_GetVideoDescriptor)) {
    uint32_t dec = R32(ctx.esp + 4), desc = R32(ctx.esp + 8);
    GUEST_ORIG(XMVDecoder_GetVideoDescriptor)(ctx, base);
    LOG_FIRST(16, "probe: xmv GetVideoDescriptor dec %08X desc %u %u %u %u", dec, desc ? SafeR32(desc) : 0,
              desc ? SafeR32(desc + 4) : 0, desc ? SafeR32(desc + 8) : 0, desc ? SafeR32(desc + 12) : 0);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_EnableAudioStream));
X86_FUNC(GUEST(XMVDecoder_EnableAudioStream)) {
    uint32_t dec = R32(ctx.esp + 4), a1 = R32(ctx.esp + 8), a2 = R32(ctx.esp + 12), a3 = R32(ctx.esp + 16),
             a4 = R32(ctx.esp + 20);
    GUEST_ORIG(XMVDecoder_EnableAudioStream)(ctx, base);
    LOGI("probe: xmv EnableAudioStream dec %08X %u %u %u %u -> %08X", dec, a1, a2, a3, a4, ctx.eax);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_Reset));
X86_FUNC(GUEST(XMVDecoder_Reset)) {
    uint32_t dec = R32(ctx.esp + 4);
    GUEST_ORIG(XMVDecoder_Reset)(ctx, base);
    LOG_FIRST(16, "probe: xmv Reset dec %08X -> %08X", dec, ctx.eax);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_Play));
X86_FUNC(GUEST(XMVDecoder_Play)) {
    uint32_t dec = R32(ctx.esp + 4), flags = R32(ctx.esp + 8), rect = R32(ctx.esp + 12);
    g_frames = 0;
    g_presents = 0;
    LOGI("probe: xmv Play dec %08X flags %u rect %08X", dec, flags, rect);
    LogDecoder("play-in", dec);
    GUEST_ORIG(XMVDecoder_Play)(ctx, base);
    LOGI("probe: xmv Play dec %08X -> %08X frames %d presents %d", dec, ctx.eax, g_frames.load(),
         g_presents.load());
    LogDecoder("play-out", dec);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_TerminatePlayback));
X86_FUNC(GUEST(XMVDecoder_TerminatePlayback)) {
    uint32_t dec = R32(ctx.esp + 4);
    LOGI("probe: xmv TerminatePlayback dec %08X (watcher thread or game)", dec);
    GUEST_ORIG(XMVDecoder_TerminatePlayback)(ctx, base);
}

X86_EXTERN_FUNC(GUEST_ORIG(XMVDecoder_GetNextFrame));
X86_FUNC(GUEST(XMVDecoder_GetNextFrame)) {
    uint32_t dec = R32(ctx.esp + 4), surf = R32(ctx.esp + 8), status = R32(ctx.esp + 12), time = R32(ctx.esp + 16);
    GUEST_ORIG(XMVDecoder_GetNextFrame)(ctx, base);
    int n = ++g_frames;
    uint32_t st = status ? SafeR32(status) : 0xFFFFFFFF;
    if (n <= 10 || n % 30 == 0 || st >= 2)
        LOGI("probe: xmv GetNextFrame #%d dec %08X surf %08X -> %08X status %u time %u term %u", n, dec, surf,
             ctx.eax, st, time ? SafeR32(time) : 0,
             dec ? (SafeR32(dec + 0x78) & 0xFF) : 0);
}

// the D3D overlay the guest Play loop presents through; EnableOverlay is already stubbed in d3d8.cpp
X86_EXTERN_FUNC(GUEST_ORIG(D3DDevice_CreateImageSurface));
X86_FUNC(GUEST(D3DDevice_CreateImageSurface)) {
    uint32_t w = R32(ctx.esp + 4), h = R32(ctx.esp + 8), a2 = R32(ctx.esp + 12), fmt = R32(ctx.esp + 16);
    GUEST_ORIG(D3DDevice_CreateImageSurface)(ctx, base);
    LOGI("probe: xmv CreateImageSurface %ux%u a2 %u fmt %02X -> %08X data %08X", w, h, a2, fmt, ctx.eax,
         ctx.eax ? SafeR32(ctx.eax + 4) : 0);
}

X86_EXTERN_FUNC(GUEST_ORIG(D3DDevice_UpdateOverlay));
X86_FUNC(GUEST(D3DDevice_UpdateOverlay)) {
    uint32_t surf = R32(ctx.esp + 4), src = R32(ctx.esp + 8), dst = R32(ctx.esp + 12);
    int n = ++g_presents;
    if ((n <= 10 || n % 30 == 0) && surf && src) {
        uint32_t w = SafeR32(src + 8) - SafeR32(src), h = SafeR32(src + 12) - SafeR32(src + 4);
        uint32_t data = SafeR32(surf + 4);
        uint64_t bytes = uint64_t(w) * h * 2, nonzero = 0, ysum = 0, ysamples = 0;
        std::vector<uint8_t> buf;
        if (data && bytes && bytes <= 4u * 1024 * 1024) {
            buf.resize(size_t(bytes));
            if (mem::ReadSafe(mem::VirtualFromPhysical(data), buf.data(), buf.size())) {
                for (uint64_t i = 0; i < bytes; i += 16)
                    if (buf[size_t(i)]) nonzero++;
                for (uint64_t i = 0; i < bytes; i += 32) {
                    ysum += buf[size_t(i)];
                    ysamples++;
                }
            }
        }
        LOGI("probe: xmv UpdateOverlay #%d surf %08X common %08X data %08X lock %08X fmt %08X size %08X src %ux%u "
             "dst %d,%d-%d,%d nonzero16 %llu/%llu meanY %llu",
             n, surf, SafeR32(surf), data, SafeR32(surf + 8), SafeR32(surf + 12), SafeR32(surf + 16), w, h,
             dst ? int32_t(SafeR32(dst)) : 0, dst ? int32_t(SafeR32(dst + 4)) : 0,
             dst ? int32_t(SafeR32(dst + 8)) : 0, dst ? int32_t(SafeR32(dst + 12)) : 0,
             (unsigned long long)nonzero, (unsigned long long)(bytes / 16),
             (unsigned long long)(ysamples ? ysum / ysamples : 0));
    }
    // 0.1.8: present the decoded frame ourselves; the guest body only
    // records overlay state the backend never reads (films stayed black)
    d3d::PresentOverlay(surf, src, dst);
    GUEST_ORIG(D3DDevice_UpdateOverlay)(ctx, base);
}

X86_EXTERN_FUNC(GUEST_ORIG(D3DDevice_GetOverlayUpdateStatus));
X86_FUNC(GUEST(D3DDevice_GetOverlayUpdateStatus)) {
    // Nonzero means the overlay update completed and the presented surface
    // is free again. The guest Play loop (0x17A823) only recycles its two
    // surfaces into the decode slot when this returns nonzero (0x17A99B);
    // returning 0 (0.1.8) left the slot null forever: GetNextFrame surf 0
    // status 0 every 4 ms, Play never returned, screen black. Our overlay
    // present is synchronous, so it is always complete.
    ctx.eax = 1;
    // Host overrides must pop the guest return address like the recompiled
    // body's ret does. Missing this (0.1.9) leaked 4 stack bytes per call;
    // Play's epilogue pops edi/esi/ebx from esp before leave, so esi came
    // back as stack garbage instead of the watcher thread handle and the
    // player's GetExitCodeThread loop spun on an invalid handle forever.
    ctx.esp += 4;
    LOG_FIRST(5, "probe: xmv GetOverlayUpdateStatus -> %u", ctx.eax);
}
