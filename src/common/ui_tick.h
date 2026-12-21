#pragma once
#include <atomic>
// Overlay re-present tick (0.1.72). The ImGui UI only redraws inside
// a guest present, so wherever the guest holds a frame and presents
// nothing/sparsely - loading card, "Tekan A untuk Lanjut" prompt -
// an open panel froze with it: 0.1.71 screenshot, GRAFIS selected
// and KONTROL lit from the tap, FPS 1, panel nyangkut. The loading
// squares already had a ~30 Hz re-present tick for exactly this,
// but it only ran while the loading latch was up, and the prompt
// turns that latch off. The tick now also runs while interactive
// UI (panel, layout editor, gyro calibration) is up.
namespace game {
inline std::atomic<bool>& UiActiveFlag() { static std::atomic<bool> f{false}; return f; }
inline void SetUiActive(bool on) { UiActiveFlag() = on; }
inline bool UiActive() { return UiActiveFlag(); }
// One tick decision: re-present the held front when something
// animated/interactive is up, a front exists, the guest has been
// present-idle long enough that its own presents are not driving
// the UI, and the tick rate cap allows another tick.
inline bool UiTickWanted(bool loading, bool ui_active, bool have_front,
                         long long idle_ms, long long since_tick_ms) {
    if (!loading && !ui_active) return false;
    if (!have_front) return false;
    if (idle_ms < 50) return false;
    if (since_tick_ms < 33) return false;
    return true;
}
}  // namespace game
