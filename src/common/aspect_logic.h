#pragma once
#include <algorithm>
#include <cstdint>

namespace game {

// The display mode SDL reports is the panel's natural orientation
// (1080x2400 on a portrait phone) even while the game runs
// landscape, so the screen's shape is long edge over short edge.
// Reading it as width/height gave 0.45, clamped to 4:3, and the
// FULL SCREEN default presented pillarboxed (Connor's 1.0.0 shot).
inline float ScreenAspectOf(uint32_t w, uint32_t h) {
    if (!w || !h) return 16.0f / 9.0f;
    float lo = float(std::min(w, h)), hi = float(std::max(w, h));
    return std::max(hi / lo, 4.0f / 3.0f);
}

}  // namespace game
