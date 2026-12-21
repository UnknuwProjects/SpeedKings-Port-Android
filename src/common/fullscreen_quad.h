#pragma once

// Whether a 2D draw's vertices already span the whole frame, so the
// ultrawide HUD restore (Flatten in native/vulkan.cpp) must not
// shrink it toward the centre.
//
// Guest census (default.xbe): the speed-camera flash at 0x9FA00
// draws in states 1 and 3 of the 0x9EF30 state machine (0.1 s each;
// state 2 is the photo, state 4 the "Caught on Camera" text at
// 0x10D920). It is a white quad over the whole frame: alpha
// sin(20*pi*timer + 1.5*pi) + 0.5 clamped to 1, normal alpha blend
// (preset 0x11D40: SRC_ALPHA / ONE_MINUS_SRC_ALPHA), drawn through
// the engine 2D quad helper 0x79050 with corners (-1,-1) size 2x2.
// That is a vertex-program draw whose input positions are NDC, and
// Flatten used to return the HUD scale for every program draw, so
// on an ultrawide frame the flash came out a centred box narrower
// than the frame instead of covering it. The reference video shows
// the wash covering the whole game viewport, twice, ~0.2 s apart.
//
// Two position spaces reach Flatten: frame pixels (0..640, the
// fixed-function and text paths) and NDC (-1..1, the engine 2D
// program path). Either one spanning the frame is a fade, a flash
// or a full-screen pass, never a HUD element to restore.
namespace game {

inline bool FullscreenQuadSpan(float lo_x, float hi_x, float lo_y, float hi_y, float frame_w) {
    if (hi_x - lo_x >= frame_w * 0.9f) return true;               // pixels
    return lo_x <= -0.9f && hi_x >= 0.9f && lo_y <= -0.9f && hi_y >= 0.9f;  // NDC
}

}  // namespace game
