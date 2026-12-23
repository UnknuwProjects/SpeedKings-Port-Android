#pragma once
#include <algorithm>
#include <cstdint>
// Game pause while interactive UI is up (0.1.78): panel, layout
// editor and gyro calibration freeze the guest in app::Pace, the
// guest monotonic clock stops with it (a race timer reading
// KeTickCount/KeQueryPerformanceCounter must not jump by the time
// the panel was open), and the audio pump fades to silence without
// advancing the mixer, so music/engine resume where they left off.
// Pure arithmetic here so the host test covers it.
namespace game {
namespace pause {

// Monotonic guest clock with paused spans removed. Times are
// nanoseconds on any steady epoch; Adjust maps a raw reading to
// guest time. While paused the adjusted value stands still.
struct GuestClock {
    int64_t accumulated_ns = 0;   // total finished pause spans
    int64_t paused_since_ns = -1; // raw time the current pause began

    bool Paused() const { return paused_since_ns >= 0; }
    void SetPaused(bool paused, int64_t now_ns) {
        if (paused && !Paused()) {
            paused_since_ns = now_ns;
        } else if (!paused && Paused()) {
            accumulated_ns += std::max<int64_t>(now_ns - paused_since_ns, 0);
            paused_since_ns = -1;
        }
    }
    int64_t Adjust(int64_t now_ns) const {
        int64_t held = Paused() ? std::max<int64_t>(now_ns - paused_since_ns, 0) : 0;
        return now_ns - accumulated_ns - held;
    }
};

// Audio gain for one rendered block: fades toward 0 while paused
// and back to 1 on resume, ~40 ms end to end, so pausing never
// clicks and resuming never blasts. At gain 0 while paused the
// pump stops rendering altogether (mixer positions freeze).
inline float AudioGainStep(float gain, bool paused, uint32_t frames, uint32_t rate) {
    if (!rate) return paused ? 0.0f : 1.0f;
    const float step = float(frames) / (float(rate) * 0.04f);
    return std::clamp(gain + (paused ? -step : step), 0.0f, 1.0f);
}

}  // namespace pause
}  // namespace game
