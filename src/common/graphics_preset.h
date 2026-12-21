#pragma once
#include <cstdint>

// Graphics presets for the panel's Graphics tab, rata tanah to rata
// kanan like the PES port's: Kentang / Seimbang / Maks. One tap sets
// the knobs that already exist - render scale, dynamic resolution,
// bloom, fog and the FPS cap - and the panel names every value, the
// cap included. No preset ever sets a 30 FPS cap: the old low-end
// preset did that silently (0.1.32 log, migration 2 undid it), and a
// 30 cap here is only a display stride anyway (the guest still
// simulates and renders at its native 60 Hz, native/vulkan.cpp
// PresentImpl), so it saves the compose pass, not the scene - a poor
// heat trade for half the smoothness. A player who still wants 30
// for battery picks it explicitly under FPS cap below the presets.
//
// The values, from the Poco F1 (Adreno 630, Android 10) 0.1.33 log:
// that session raced at a hand-raised 90% render scale with dynamic
// resolution OFF and held only 33-47 FPS, so CPU and GPU never got
// an idle slice and the phone ran hot. Seimbang is the thermal-safe
// default a fresh install already gets (70% guarded by dynamic
// resolution, which steps down to its 50% floor when frame work
// crowds the budget, native/app_host.cpp Pace); Kentang sits at
// that floor from the start with the effects off; Maks is the full
// output height with no guard, for strong phones only.
//
// Pure table + matcher so it host-tests without the Android host
// (graphics-preset-host-test.cpp). The active preset is derived
// from the live values, never stored: any manual tweak below the
// presets simply reads back as Custom.
namespace game {

enum GraphicsPreset : int {
    kPresetKentang = 0,   // rata tanah: coolest, softest picture
    kPresetSeimbang = 1,  // the fresh-install default
    kPresetMaks = 2,      // rata kanan: sharpest, hottest
    kPresetCount = 3,
    kPresetCustom = -1,   // live values match no preset
};

struct GraphicsPresetValues {
    uint32_t render_percent;  // app::Settings::render_percent
    bool dyn_res;             // Options::dyn_res
    bool bloom;               // Options::bloom
    bool fog;                 // Options::fog
    uint32_t fps_cap;         // app::Settings::fps_cap, always the native 60
};

inline constexpr GraphicsPresetValues kGraphicsPresets[kPresetCount] = {
    {50, true, false, false, 60},   // Kentang
    {70, true, true, true, 60},     // Seimbang (fresh-install default)
    {100, false, true, true, 60},   // Maks
};

// Which preset the live values are, or kPresetCustom. VSync, the
// screen filter and anti-aliasing are not part of the match: the
// presets reset them (game_info.cpp) but a player toggling VSync
// alone has not left the preset in any way that matters.
inline int MatchGraphicsPreset(uint32_t render_percent, bool dyn_res, bool bloom,
                               bool fog, uint32_t fps_cap) {
    for (int i = 0; i < kPresetCount; i++) {
        const GraphicsPresetValues& p = kGraphicsPresets[i];
        if (p.render_percent == render_percent && p.dyn_res == dyn_res &&
            p.bloom == bloom && p.fog == fog && p.fps_cap == fps_cap)
            return i;
    }
    return kPresetCustom;
}

}  // namespace game
