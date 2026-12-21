#pragma once
#include <cstdint>

// Whether a draw is the guest glow chain's final composite, skipped
// when the player turns bloom off (native/vulkan.cpp).
//
// Guest census (default.xbe): the chain at 0x845B0 returns at once
// for guest mode [0x296F80] 1, and for mode 2 via the flag at
// 0x270D3C, so sunny races never run it -- the blinding sun there
// is the sky/sun art itself, not bloom. In the modes that do run
// it, the frame is shrunk 640x480 -> 320x240 -> 160x120 -> 160x120
// and composited back over the frame, but the composite's blend
// depends on the mode: mode 3 draws it with blending OFF (preset
// 0x11A70), mode 4 with ONE/ONE reverse-subtract (0x12E40), and
// mode 5+ with ONE/ONE add (0x12800). Requiring ONE/ONE therefore
// only ever skipped the mode-5 composite; modes 3 and 4 kept the
// full-screen effect with bloom off.
//
// The chain's intermediate draws cannot match this: they render
// into the 320x240 / 160x120 targets, not the frame, and the first
// of them reads the frame itself. Only the composite both reads a
// frame-aspect target at most half the frame (stages.glow, set in
// BindTargetTexture -- the 512x512 / 128x256 menu collage is not
// frame-aspect and never sets it) and renders into the frame.
namespace game {

inline bool BloomSkipDraw(bool bloom_on, bool stage_glow, bool rt_is_frame) {
    return !bloom_on && stage_glow && rt_is_frame;
}

}  // namespace game
