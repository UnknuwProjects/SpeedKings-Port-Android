#include "app/app.h"

#include <toml++/toml.hpp>

#include "common/controls.h"
#include "common/graphics_preset.h"
#include "common/menu.h"
#include "game/cheats.h"
#include "common/options.h"

// what the runtime asks of the game; strings must be set, hooks may stay null
const app::GameInfo app::kGame = {
    .title = L"Speed Kings",
    .short_title = L"Speed Kings",
    .name = L"SpeedKings",
    .log = "speedkings",
    .settings = "settings.toml",
    .splash = L"splash",
    .missing = L"Put your Speed Kings (USA) Xbox disc image (.iso) in the SpeedKings folder, "
               L"or pick it in the launcher.",
    .images = {{"default.xbe", "SpeedKings"}},
    .options = {
        {"screen_filter", nullptr, &game::Opt().screen_filter},
        {"anti_aliasing", nullptr, &game::Opt().anti_aliasing},
        {"aspect_ratio", nullptr, &game::Opt().aspect_ratio},
        {"ultrawide", &game::Opt().ultrawide, nullptr},
        {"bloom", &game::Opt().bloom, nullptr},
        {"fog", &game::Opt().fog, nullptr},
        {"dyn_res", &game::Opt().dyn_res, nullptr},
        {"show_fps", &game::Opt().show_fps, nullptr},
        {"meter_x", nullptr, &game::Opt().meter_x},
        {"meter_y", nullptr, &game::Opt().meter_y},
        {"watermark_merge", &game::Opt().watermark_merge, nullptr},
        {"watermark_pos", nullptr, &game::Opt().watermark_pos},
        {"fps_show_fps", &game::Opt().fps_show_fps, nullptr},
        {"fps_show_avg", &game::Opt().fps_show_avg, nullptr},
        {"fps_show_frametime", &game::Opt().fps_show_frametime, nullptr},
        {"fps_show_graph", &game::Opt().fps_show_graph, nullptr},
        {"fps_show_gpu", &game::Opt().fps_show_gpu, nullptr},
        {"fps_show_cpu", &game::Opt().fps_show_cpu, nullptr},
        {"fps_show_soc", &game::Opt().fps_show_soc, nullptr},
        {"fps_show_ram", &game::Opt().fps_show_ram, nullptr},
        {"fps_show_bat", &game::Opt().fps_show_bat, nullptr},
        {"fps_lock", &game::Opt().fps_lock, nullptr},
        {"language", nullptr, &game::Opt().language},
        {"touch_controls", &game::Opt().touch_controls, nullptr},
        {"touch_skin", nullptr, &game::Opt().touch_skin},
        {"steer_mode", nullptr, &game::Opt().steer_mode},
        {"gyro_assist", &game::Opt().gyro_assist, nullptr},
        {"gyro_strength", nullptr, &game::Opt().gyro_strength},
        {"gyro_sens", nullptr, &game::Opt().gyro_sens},
        {"gyro_deadzone", nullptr, &game::Opt().gyro_deadzone},
        {"gyro_center", nullptr, &game::Opt().gyro_center},
        {"gyro_roll_v", nullptr, &game::Opt().gyro_roll_v},
        {"gyro_invert", &game::Opt().gyro_invert, nullptr},
        {"pad_deadzone", nullptr, &game::Opt().pad_deadzone},
        {"pad_rumble", &game::Opt().pad_rumble, nullptr},
        {"pad_panel", &game::Opt().pad_panel, nullptr},
        {"pad_rumble_strength", nullptr, &game::Opt().pad_rumble_strength},
        {"unlock_all", &game::Opt().unlock_all, nullptr},
        {"cheat_time_stop", &game::Opt().cheat_time_stop, nullptr},
        {"cheat_fast", &game::Opt().cheat_fast, nullptr},
        {"cheat_bouncy", &game::Opt().cheat_bouncy, nullptr},
        {"cheat_perfect", &game::Opt().cheat_perfect, nullptr},
        {"cheat_algore", &game::Opt().cheat_algore, nullptr},
        {"cheat_nos_refill", &game::Opt().cheat_nos_refill, nullptr},
        {"cheat_nos", &game::Opt().cheat_nos, nullptr},
    },
    .load = [](const void* table) {
        const auto& t = *static_cast<const toml::table*>(table);
        if (auto v = t["unlock_snapshot"].value<std::string>()) game::UnlockSnapshot() = *v;
        // the control profile (gamepad bindings + touch layout), one string;
        // a damaged or foreign one leaves the defaults standing
        if (auto v = t["controls"].value<std::string>())
            controls::FromCode(*v, controls::Prof());
        // 0.1.59 made gyro a steer variant (mode 2); from 0.1.60 it is
        // an assist over Tombol/Analog, so an old mode-2 save becomes
        // Tombol with the assist on, keeping the player's tilt.
        if (game::Opt().steer_mode == 2) {
            game::Opt().steer_mode = 0;
            game::Opt().gyro_assist = true;
        }
        // before 0.1.61 the gyro read the pitch axis, so a centre
        // calibrated then is meaningless on the roll axis; reset it
        // once to level, later calibrations persist.
        if (game::Opt().gyro_roll_v < 1) {
            game::Opt().gyro_roll_v = 1;
            game::Opt().gyro_center = 1000;
        }
    },
    .save = [](void* table) {
        auto& t = *static_cast<toml::table*>(table);
        if (!game::UnlockSnapshot().empty()) t.insert("unlock_snapshot", game::UnlockSnapshot());
        t.insert("controls", controls::ToCode(controls::Prof()));
    },
    .init = nullptr,
    .loaded = nullptr,
    .window = nullptr,
    .message = nullptr,
    .ui = &game::MenuUi,
    .pad = nullptr,
    .rumble = nullptr,
};

namespace game {

void ApplyGraphicsPreset(int preset) {
    if (preset < 0 || preset >= kPresetCount) return;
    const GraphicsPresetValues& p = kGraphicsPresets[preset];
    Options& o = Opt();
    o.dyn_res = p.dyn_res;
    o.bloom = p.bloom;
    o.fog = p.fog;
    // a leftover SSAA doubles the render height on top of the
    // preset's scale and a screen filter adds a fullscreen pass;
    // neither has a panel control here, so a preset tap clears
    // both instead of letting them silently out-heat the preset
    o.screen_filter = 0;
    o.anti_aliasing = kAaOff;
    app::Settings& a = app::Get();
    a.render_percent = p.render_percent;
    a.fps_cap = p.fps_cap;  // 60 in every preset, never a silent 30
    a.vsync = true;
    app::Save();
}

void ApplyLowEndPreset() { ApplyGraphicsPreset(kPresetKentang); }

}  // namespace game
