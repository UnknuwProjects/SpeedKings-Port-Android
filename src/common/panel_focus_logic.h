#pragma once
// Per-setting gamepad focus for the panel (0.1.81), pure so the host
// test covers it. ImGui's own navigation treated the scrolling child
// as one big focus stop (tab -> whole list frame -> SAVE, Connor's
// video 2026-12-23), so the panel now owns its focus: D-pad up/down
// stops on every switch/slider/segmented row, left/right changes the
// value, A activates, L1/R1 switch tabs, B closes (menu.cpp).
#include <algorithm>

namespace game {
namespace padfocus {

enum Action { kNone = 0, kLeft, kRight, kActivate };

// Move focus one enabled item in dir (+1 down / -1 up), clamped at
// both ends (SAVE is the last item; no wrap past it). Disabled items
// (a dimmed segmented row, Hapus on an empty binding) are skipped.
// A stale cur (tab just switched, list shrank) lands on the first
// enabled item when moving down, the last when moving up.
inline int MoveFocus(const int* enabled, int count, int cur, int dir) {
    if (count <= 0) return 0;
    if (cur < 0 || cur >= count) {
        if (dir >= 0) {
            for (int i = 0; i < count; i++)
                if (enabled[i]) return i;
        } else {
            for (int i = count - 1; i >= 0; i--)
                if (enabled[i]) return i;
        }
        return std::clamp(cur, 0, count - 1);
    }
    for (int i = cur + dir; i >= 0 && i < count; i += dir)
        if (enabled[i]) return i;
    return cur;  // clamped at the end
}

// Toggle: left = OFF, right = ON, A flips.
inline bool ToggleValue(bool v, int action) {
    if (action == kLeft) return false;
    if (action == kRight) return true;
    if (action == kActivate) return !v;
    return v;
}

// Segmented pill: left/right step, clamped; A cycles to the next.
inline int SegmentedIndex(int sel, int count, int action) {
    if (count <= 0) return sel;
    if (action == kLeft) return std::max(sel - 1, 0);
    if (action == kRight) return std::min(sel + 1, count - 1);
    if (action == kActivate) return (sel + 1) % count;
    return sel;
}

// Radio group: like segmented, but cur may be -1 (no choice active,
// e.g. a Custom graphics preset): the first step lands on an end.
inline int RadioIndex(int cur, int count, int action) {
    if (count <= 0 || action == kNone) return cur;
    if (cur < 0 || cur >= count)
        return action == kLeft ? count - 1 : 0;
    return SegmentedIndex(cur, count, action);
}

// Slider: left/right step by `step`, A steps up too. The caller
// clamps to the slider's own range.
inline int SliderDelta(int action, int step) {
    if (action == kLeft) return -step;
    if (action == kRight || action == kActivate) return step;
    return 0;
}

}  // namespace padfocus
}  // namespace game
