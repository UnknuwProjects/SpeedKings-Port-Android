#pragma once
#include <cstdint>
#include <string>

// The game's own options, as the renderer reads them (native/vulkan.cpp) and the settings
// panel changes them (common/menu.cpp). Modelled on the sister ports' options.h. They are
// backed by the settings file: app::Load fills them through the kGame.options table
// (common/game_info.cpp) before the window opens, and the panel saves changes back.
namespace game {

// SSAA renders at twice the height, the presenter averages it down
inline constexpr uint32_t kAaOff = 0, kAaFxaa = 1, kAaSsaa = 2;

struct Options {
    uint32_t screen_filter = 0;  // the present's look: 0 none, 1 sharpen, 2 vivid, 3 scanlines, 4 CRT, 5 HDR
    uint32_t anti_aliasing = 0;  // kAaOff, kAaFxaa or kAaSsaa
    uint32_t aspect_ratio = 0;   // the frame's shape in hundredths (133 is 4:3), 0 the whole screen; common/aspect.h
    bool ultrawide = true;   // default on: a frame wider than 4:3 shows more of the sides instead of stretching, common/aspect.h
    bool bloom = true;           // the glow added over the frame, native/vulkan.cpp skips it when off
    bool fog = true;             // the distance fog, native/vulkan.cpp draws without it when off
    bool dyn_res = false;        // dynamic resolution: the host steps the render scale to hold the frame rate
    bool show_fps = true;        // the FPS meter, on until the player turns it off (Connor's ask,
                                 // 2026-11-18); the port's watermark rides on it, as in Black-Continue
    bool meter_fps = true;       // the meter's parts, each switchable on its own (the player's ask:
    bool meter_gpu = true;       // one bar, but FPS / GPU name / GPU info / CPU / RAM / battery
    bool meter_gpu_info = true;  // are separate checks; GPU info = load % + temperature
    bool meter_cpu = true;
    bool meter_ram = true;
    bool meter_bat = true;
    uint32_t overlay_pos = 4;    // the meter's place: 0 top left, 1 top right, 2 bottom left, 3 bottom right,
                                 // 4 top centre, 5 bottom centre
    bool meter_graph = true;     // legacy mirror of fps_show_graph, kept in step by the panel
    bool meter_lock = true;      // meter position locked; unlock to drag it
    uint32_t meter_x = 500;      // meter centre x, permille of width
    uint32_t meter_y = 8;        // meter top y, permille of height
    bool show_wm = true;         // the watermark, always shown: the panel only picks
                                 // MERGE/PISAH and, when apart, its bottom place
                                 // (Connor 2026-12-21) - no on/off switch
    uint32_t wm_pos = 0;         // legacy mirror of watermark_pos, kept in step by the panel
    uint32_t wm_size = 100;      // watermark text size, percent
    uint32_t wm_opacity = 80;    // watermark text opacity, percent
    bool wm_merge = true;        // legacy mirror of watermark_merge, kept in step by the panel
    bool watermark_merge = true; // panel Watermark: true MERGE (at the end of the FPS
                                 // bar), false PISAH (apart along the bottom); MERGE
                                 // is the default (Connor 2026-12-21)
    uint32_t watermark_pos = 0;  // PISAH place along the bottom: 0 left (default),
                                 // 1 centre, 2 right; unused while MERGE
    bool fps_show_fps = true;    // FPS HUD items, one panel switch each, all on by
    bool fps_show_avg = true;    // default (Connor 2026-12-21)
    bool fps_show_frametime = false;  // frametime in ms
    bool fps_show_graph = true;  // the FPS ECG graph
    bool fps_show_gpu = false;
    bool fps_show_cpu = false;
    bool fps_show_soc = false;
    bool fps_show_ram = false;
    bool fps_show_bat = false;  // simple default: FPS+AVG+graph+Port by
                                // (Connor 2026-12-21); the rest are panel
                                // switches the player can turn on
    bool fps_lock = true;        // FPS position locked; unlock to drag it
    bool invert_stick_y = false;   // the touch stick pushes the other way (the panel's Controls section)
    bool invert_camera_x = false;  // every camera source turns the other way: the pad's camera
    bool invert_camera_y = false;  // stick, the touch drag, the mouse and the camera keys
    uint32_t pad_deadzone = 10;  // stick deadzone, percent (panel Kontrol)
    bool pad_rumble = true;      // gamepad vibration on/off (panel Kontrol)
    bool pad_panel = true;       // L3+R3 / Back+Start opens panel (panel Kontrol)
    uint32_t pad_rumble_strength = 100;  // rumble intensity, percent
    uint32_t pad_sens = 100;       // the analog sticks' sensitivity, percent (the pad's two
                                   // sticks and the touch stick)
    uint32_t touch_cam_sens = 100; // the touch camera drag's sensitivity, percent
    uint32_t mouse_sens = 100;     // the mouse camera's sensitivity, percent (the mouse
                                   // is the keyboard player's right stick, section 121);
                                   // an Options field, not a profile one: it depends on
                                   // the player's own mouse, not on a shared layout
    bool menu_touch = true;        // tap a menu item to choose it while a game menu is up (phase 1: observe + log)
                                   // (src/game/menutouch.cpp, section 82; experimental)
    bool dynamic_stick = true;     // the touch stick's base lands where the thumb lands; off,
                                   // it stays fixed at its home in the lower left
    bool sensor_landscape = true;  // the game follows the phone between the two landscape sides
    uint32_t language = 1;         // the game's own texts: 0 English, 1 Bahasa Indonesia
                                   // (src/common/translation.cpp, applied at boot)
    bool enable_mods = false;       // the Mods folder beside the game replaces game files
                                   // at boot (native/game_files.cpp LoadMods, docs/MODS.md)
    bool dump_textures = false;    // write every game texture to Textures/Dump as a PNG,
                                   // named by its content hash - the modder's starting
                                   // point for a replacement in Mods/Textures
    std::string mods_order;        // the launcher's mod priority: pack folder names,
                                   // '|'-separated, highest first ("<loose>" is the
                                   // Mods folder itself); empty = name order
    std::string mods_disabled;     // pack folder names the launcher switched off,
                                   // '|'-separated
    std::string music_disabled;    // custom tracks the launcher switched off:
                                   // paths relative to the Music folder ('Album/Song.wma',
                                   // loose songs by file name), '|'-separated
    uint32_t music_source = 0;     // what plays: 0 the game's own soundtrack (its built-in
                                   // songs, plus the .wma custom soundtrack above), 1 My
                                   // Music - the host itself plays the Music folder's
                                   // other songs (mp3/ogg/flac/wav...; src/common/mymusic.h)
    uint32_t music_shuffle = 0;    // My Music's play order: 0 in order, 1 shuffled
    uint32_t music_volume = 100;   // My Music's own volume, percent, on top of the
                                   // game's Music Volume slider it already follows
                                   // (section 156)
    uint32_t music_eq0 = 12;       // My Music's equalizer gains, one per band
    uint32_t music_eq1 = 12;       // (60, 250, 1k, 4k, 12k Hz), stored as
    uint32_t music_eq2 = 12;       // dB + 12, so 0..24 means -12..+12 dB and
    uint32_t music_eq3 = 12;       // 12 is flat (section 156)
    uint32_t music_eq4 = 12;
    uint32_t cheat_mask = 0;       // the panel's cheat toggles, one bit per cheat
                                   // (src/common/cheats.h kCount): written by the panel,
                                   // re-applied to the game's flags at boot
                                   // (src/game/cheats.cpp, section 118)
    bool inf_cash = false;         // cheat pin: keep the career cash topped up
                                   // (src/game/cheats.cpp, section 123)
    bool inf_pro_points = false;   // cheat pin: keep the career Pro Points at
                                   // the game's full 190 (section 123)
    uint32_t pad_player = 1;       // which player the first gamepad plays as (1 or 2);
                                   // further pads take the next free ports and the touch
                                   // controls take the first port nobody claimed
    uint32_t kb_player = 1;        // which player the keyboard and mouse play as (1 or 2)
    bool touch_controls = true;  // on-screen racing controls (native/touch.cpp)
#ifdef PORT_VARIANT_BETA
    uint32_t touch_skin = 1;     // tester beta defaults to the Pony skin
#else
    uint32_t touch_skin = 0;     // button skin (panel Kontrol, common/skin_logic.h):
#endif
                                 // 0 Bawaan vector, 1 Pony contributor artwork
    uint32_t steer_mode = 0;     // primary steer (panel Kontrol, common/steer_logic.h):
                                 // 0 Tombol KIRI/KANAN, 1 Analog stick sentuh
    bool gyro_assist = false;    // gyro: tilt adds on top of the primary
                                 // steer, separate switch, never replaces it
    uint32_t gyro_strength = 70; // assist strength, percent of shaped tilt
    uint32_t gyro_sens = 120;    // gyro sensitivity, percent
    uint32_t gyro_deadzone = 3;  // gyro deadzone, percent of full tilt
    uint32_t gyro_center = 1000; // calibrated roll centre, accel*1000+1000
    uint32_t gyro_roll_v = 0;    // 1 once the pre-0.1.61 pitch-axis centre
                                 // has been reset to the roll axis
    bool gyro_invert = false;    // tilt direction flipped
    bool gyro_calibrate = false; // runtime only: panel asked to re-centre
    bool unlock_all = false;     // cheat: pin every bike/track/license open
                                 // (src/game/cheats.cpp, the game's own borkbork unlock)
    bool cheat_time_stop = false;  // cheat: race timer does not count down
                                   // (guest Vindaloo/TimeToggle, cheats.cpp)
    bool cheat_fast = false;     // cheat: guest EggNChips/FastToggle
    bool cheat_bouncy = false;   // cheat: guest RubberTime/Bouncy
    bool cheat_perfect = false;  // cheat: guest perfection/Mr Perfect
    bool cheat_algore = false;   // cheat: guest Dracklier/Al Gore
    bool cheat_nos_refill = false;  // cheat: PowerBand meter filled, drains
                                    // normally, refilled once empty (cheats.cpp)
    bool cheat_nos = false;      // cheat: Always NOS, PowerBand meter pinned
                                 // full at 8.0 (cheats.cpp)
    bool panel_toggle = false;   // L3+R3 together asked for the panel to flip (runtime only)
    bool panel_open = false;     // the settings panel is up (runtime only, never saved): the
                                 // touch controls stand down while it is
    bool migration_note = false;  // a one-time settings migration ran at this boot
                                  // (runtime only, never saved): the panel's Graphics
                                  // tab explains it this session, common/settings_migration.h
    uint32_t migration_from_percent = 0;  // the render scale it replaced, for that note
    bool migration_fps_note = false;  // migration 2 lifted a saved 30 FPS cap to 60
                                      // at this boot (runtime only, never saved): the
                                      // Graphics tab explains it this session
};

inline Options& Opt() {
    static Options o;
    return o;
}

// the graphics presets (common/graphics_preset.h): Kentang /
// Seimbang / Maks, one tap sets render scale, dynamic resolution,
// bloom, fog and a 60 FPS cap - never a silent 30. Defined in
// game_info.cpp; the panel's Graphics tab calls it.
void ApplyGraphicsPreset(int preset);
// the old low-end preset's name, kept as Kentang for any caller
// outside the panel
void ApplyLowEndPreset();

}  // namespace game
