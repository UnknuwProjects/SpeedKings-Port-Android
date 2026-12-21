#pragma once
#include <cmath>
#include <cstdint>
// 0.1.57 orange-screen audit helpers (tester Adreno 710, CaliNightmare).
namespace game {
// Fog constants the shader may trust. Mode 3 linear needs end>start;
// mode 1/2 need finite density; NaN anywhere disables fog (factor 1)
// instead of painting the fog colour over the world.
inline bool FogConstantsValid(uint32_t mode, float start, float end, float density) {
    if (mode == 3) return std::isfinite(start) && std::isfinite(end) && end > start;
    if (mode == 1 || mode == 2) return std::isfinite(density);
    return false;
}
// Host rect for a guest rect at a target's own scale (CopyRects:
// source rect scales by the SOURCE target, dst point by the DST).
struct HostRect { uint32_t l, t, r, b; };
inline uint32_t ScaleGuest(int32_t v, float scale) {
    if (v <= 0 || !(scale > 0)) return 0;
    return uint32_t(float(v) * scale + 0.5f);
}
inline HostRect ScaleGuestRect(int32_t l, int32_t t, int32_t r, int32_t b, float scale,
                               uint32_t max_w, uint32_t max_h) {
    HostRect h{ScaleGuest(l, scale), ScaleGuest(t, scale), ScaleGuest(r, scale), ScaleGuest(b, scale)};
    if (h.r > max_w) h.r = max_w;
    if (h.b > max_h) h.b = max_h;
    if (h.l > h.r) h.l = h.r;
    if (h.t > h.b) h.t = h.b;
    return h;
}
}  // namespace game
