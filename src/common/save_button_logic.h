#pragma once
#include <cstdint>

// One dynamic save button (Connor 2026-12-21, PES-style): two buttons
// invite mis-taps, so the single bottom button reads SIMPAN while
// only live settings changed, and flips to SIMPAN & MULAI ULANG once
// a restart-bound setting differs from the panel-open snapshot.
// Changing it back flips the button back. Restart-bound in this
// panel: language (guest text table), render scale + VSync
// (swapchain/target recreation), aspect ratio + ultrawide (frame
// geometry). Everything else (cheats, bloom, fog, FPS HUD, controls,
// gyro, gamepad) applies live per frame/poll.
namespace game::savebtn {

struct RestartFields {
    uint32_t language = 1;
    uint32_t render_percent = 70;
    bool vsync = true;
    uint32_t aspect_ratio = 0;
    bool ultrawide = false;
};

inline bool RestartPending(const RestartFields& at_open,
                           const RestartFields& now) {
    return at_open.language != now.language ||
           at_open.render_percent != now.render_percent ||
           at_open.vsync != now.vsync ||
           at_open.aspect_ratio != now.aspect_ratio ||
           at_open.ultrawide != now.ultrawide;
}

}  // namespace game::savebtn
