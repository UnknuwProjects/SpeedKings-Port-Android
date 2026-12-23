#pragma once
// Gamepad panel + touch-overlay decisions (1.0.2), pure so the host
// test covers them: L1/R1 tab cycling, right-stick scroll speed, and
// when the touch buttons show. The panel itself is ImGui navigation
// (native/ui.cpp feeds the pad); this is only the arithmetic around it.
#include <algorithm>
#include <atomic>
#include <cmath>

namespace game {
namespace padpanel {

inline constexpr int kTabCount = 5;  // Cheat/Bahasa/Grafis/Rasio/Kontrol

// Panel combo edge: only when enabled in Kontrol.
inline bool ComboTogglesPanel(bool enabled, bool both, bool was_both) {
    return enabled && both && !was_both;
}

// The combo is watched from two places since 0.1.78: input::Poll on
// the guest thread (panel closed, game running) and the UI feed on
// the render thread (panel/editor up, guest paused in Pace, Poll
// never runs). One shared edge state, or the press that closes the
// panel from the UI feed reopens it the moment the guest resumes
// and Poll sees the combo still held with a stale was_both.
inline std::atomic<bool>& ComboWasBoth() {
    static std::atomic<bool> was{false};
    return was;
}
inline bool ComboEdge(bool enabled, bool both) {
    const bool was = ComboWasBoth().exchange(both);
    return ComboTogglesPanel(enabled, both, was);
}

// L1/R1 move one tab, wrapping at both ends.
inline int CycleTab(int tab, int dir) {
    return (tab + dir % kTabCount + kTabCount) % kTabCount;
}

// Right-stick Y (down positive, -1..1) to panel scroll pixels for one
// frame: a deadzone so a resting stick never creeps, then speed grows
// with deflection. Full tilt crosses the panel in about a second.
inline float ScrollStep(float stick_y, float dt) {
    constexpr float kDead = 0.25f;
    float v = std::clamp(stick_y, -1.0f, 1.0f);
    if (std::abs(v) <= kDead) return 0.0f;
    float t = (std::abs(v) - kDead) / (1.0f - kDead);
    return std::copysign(t * t, v) * 1400.0f * std::max(dt, 0.0f);
}

// Touch buttons: on when the player enabled them, the panel is closed,
// and no gamepad is connected - a pad in hand hides them, unplugging
// brings them back. The layout editor always shows them (arranging
// must work with a pad plugged in).
inline bool TouchVisible(bool touch_on, bool panel_open, bool pad_connected,
                         bool layout_edit) {
    if (panel_open) return false;
    if (layout_edit) return true;
    return touch_on && !pad_connected;
}

}  // namespace padpanel
}  // namespace game
