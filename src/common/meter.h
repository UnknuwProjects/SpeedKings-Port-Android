#pragma once

// The one-line FPS meter, its watermark and the MENU gear button,
// drawn by common/meter.cpp inside the renderer's ImGui frame.
// common/menu.cpp calls these from MenuUi and owns the panel itself;
// the meter's switches live in common/options.h (show_fps,
// fps_show_* per item, fps_lock, watermark_merge, watermark_pos).
namespace game {

// The gear's footprint, shared with native/touch.cpp, which keeps
// fingers in this corner for the UI instead of the touch overlay:
// a square of kGearSizeH of the height at a kGearMarginH margin,
// top right. Smaller than the old 0.11H square (Connor 2026-12-20).
inline constexpr float kGearSizeH = 0.080f;
inline constexpr float kGearMarginH = 0.010f;
inline constexpr float kGearBoxH = kGearSizeH + 2.0f * kGearMarginH;

// Draws the FPS bar (top centre by default, draggable while
// fps_lock is off) and the watermark: merged at the bar's end, or
// separate along the bottom edge at watermark_pos (0 left, 1 centre,
// 2 right). fps is the renderer's measured guest-frame rate.
// Returns true when a drag moved the bar, so the caller can save.
bool DrawFpsMeter(double fps);

// Draws the MENU gear (an X while the panel is open, labelled
// MENU/TUTUP by the caller). Returns true on the tap that flips it.
bool DrawGearButton(bool panel_open, const char* label);

}  // namespace game
