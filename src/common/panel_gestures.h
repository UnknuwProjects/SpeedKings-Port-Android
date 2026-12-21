#pragma once
#include <algorithm>
#include <cmath>

// The panel's two touch gestures as pure logic, so they can be host
// tested without ImGui or SDL: the layout editor's pinch-to-size and
// the settings panel's drag-to-scroll (the PES/Battle Realms panel
// behaviour: drag the text or empty space and the rows slide, drag a
// slider/button/checkbox and that control owns the finger).
namespace gestures {

// pinch: the button's size scale follows the two fingers' distance
// ratio from where the pinch started, inside the editor's 50-200% range
inline float PinchScale(float start_scale, float start_dist, float dist) {
    if (start_dist <= 1e-4f || dist <= 0.0f)
        return std::clamp(start_scale, 0.5f, 2.0f);
    return std::clamp(start_scale * dist / start_dist, 0.5f, 2.0f);
}

// Drag-to-scroll state. The caller feeds one frame at a time, after
// the panel rows are submitted, and applies the returned delta to the
// scroll position. The decision is latched on the click frame: a
// click that landed on a control (item_active that frame) never
// scrolls, however far the finger then travels; a click on text or
// empty space scrolls for the whole drag and flings on release.
// Latching on the click frame matters with ImGui: a press on empty
// space activates the window's move id at end of frame, so "no item
// active" is only true on the click frame itself - checking it
// during the drag (0.1.39) meant drag-scroll could never start.
struct DragScroll {
    bool dragging = false;
    float velocity = 0.0f;  // scroll px per 1/60 s frame, + = rows slide up

    void Reset() {
        dragging = false;
        velocity = 0.0f;
    }

    float Update(bool clicked, bool hovered, bool item_active, bool down,
                 float mouse_delta_y, float dt) {
        const float frames = std::clamp(dt * 60.0f, 0.25f, 4.0f);
        if (clicked) {
            velocity = 0.0f;  // a fresh touch anywhere stops any fling
            // text/empty space scrolls, controls and outside don't
            dragging = hovered && !item_active;
            return 0.0f;
        }
        if (!down) {
            dragging = false;
            if (velocity == 0.0f) return 0.0f;
            const float step = velocity * frames;
            velocity *= std::pow(0.92f, frames);
            if (std::abs(velocity) < 0.5f) velocity = 0.0f;
            return step;
        }
        if (!dragging) return 0.0f;
        const float delta = -mouse_delta_y;  // finger up = scroll down the list
        // smoothed per-frame speed for the release fling; holding the
        // finger still decays it to nothing, so no surprise jump
        velocity = std::clamp(velocity * 0.6f + (delta / frames) * 0.4f,
                              -120.0f, 120.0f);
        return delta;
    }
};

}  // namespace gestures

// the raw fingers currently down while the touch layout editor is up,
// as screen fractions (x of width, y of height), for its pinch; the
// count is capped at max. Implemented in native/touch.cpp, where the
// SDL finger events arrive.
namespace touch {
int EditorFingers(float (*out)[2], int max);
}  // namespace touch
