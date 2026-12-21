#pragma once
#include <cmath>
// Auto Gas (Connor 2026-12-21): swipe the GAS button upward and an
// Auto Gas icon appears above it, joined by a transparent line like
// the sprint-button illustration. The finger touching that icon
// latches the throttle on by itself (the GAS button's label becomes
// AUTO); tapping GAS again turns it off. Pure geometry/state here so
// the host test can drive it; native/touch.cpp owns the fingers.
namespace game::autogas {
// swipe-up distance (of screen height) that reveals the icon
inline constexpr float kRevealDy = 0.02f;
// icon centre above the GAS centre, in GAS radii, and its radius
inline constexpr float kIconLiftR = 2.25f;
inline constexpr float kIconRadiusR = 0.42f;
// generous touch radius on the icon, in icon radii
inline constexpr float kIconTouchR = 1.45f;

inline bool Reveal(float dy_up) { return dy_up >= kRevealDy; }

// how far the finger has travelled from the GAS top edge toward the
// icon centre, 0..1: the joining line fills by this much so the
// player can see whether the touch has reached the AUTO point yet
// (Connor 2026-12-21). Horizontal drift off the line discounts it.
inline float Progress(float nx, float ny, float gx, float gy, float gr,
                      float aspect) {
    float top = gy - gr, icon = gy - gr * kIconLiftR;
    float v = (top - ny) / (top - icon);
    float dx = (nx - gx) * aspect / gr;  // in GAS radii
    v -= 0.25f * (dx < 0 ? -dx : dx);
    return v < 0 ? 0 : v > 1 ? 1 : v;
}

// finger (nx, ny) against the icon above GAS (gx, gy, gr in height
// units, x stretched by aspect like every touch distance)
inline bool TouchesIcon(float nx, float ny, float gx, float gy, float gr,
                        float aspect) {
    float ix = gx, iy = gy - gr * kIconLiftR, ir = gr * kIconRadiusR;
    float dx = (nx - ix) * aspect, dy = ny - iy;
    float rr = ir * kIconTouchR;
    return dx * dx + dy * dy <= rr * rr;
}
}  // namespace game::autogas
