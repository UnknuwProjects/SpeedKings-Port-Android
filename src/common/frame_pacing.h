#pragma once
#include <cstdint>

// Frame pacing (Swappy) interval from the player's FPS cap. The guest
// itself is native 60 Hz, so an unlimited or above-60 cap still paces
// presents at 60; a lower cap paces at that cap. Pure logic, host-tested.
namespace framepacing {

inline uint32_t ClampCap(uint32_t fps_cap) {
    if (fps_cap == 0 || fps_cap > 60) return 60;
    return fps_cap;
}

inline uint64_t IntervalNs(uint32_t fps_cap) {
    return 1000000000ull / ClampCap(fps_cap);
}

// Whether this present goes through Swappy or the plain queue present.
// Off, a custom GPU driver (Swappy would bypass the port's dispatch
// table), a failed init, or no swapchain all fall back to plain.
inline bool UseSwappy(bool setting_on, bool custom_driver, bool ready,
                      bool has_swapchain) {
    return setting_on && !custom_driver && ready && has_swapchain;
}

}  // namespace framepacing
