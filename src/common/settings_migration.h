#pragma once
#include <cstdint>

// One-time settings migrations, keyed by the settings_migration
// version saved in settings.toml (native/app_host.cpp Load/Save).
// The decision itself is pure so it can be host-tested without the
// Android host around it; Load applies the result and saves it back
// at once, so each step runs exactly once and whatever the player
// changes afterwards is theirs again. Steps are gated on their own
// version: a later step never re-runs an earlier one over a choice
// the player made after that earlier step.
namespace game {

// Migration 1 (0.1.29): a saved settings file from before the 70%
// default still carried the old 100% render scale (render scale
// 2.250 in the 0.1.28 device log, race at 25-33 FPS on a Mali-G68),
// and the fresh-install default never reached it. Existing saved
// settings move once to a 70% render scale with dynamic resolution
// on; the panel's Graphics tab explains it that session
// (Options::migration_note) and the player can change both back.
//
// Migration 2 (0.1.33): the low-end preset silently saved a 30 FPS
// display cap - its button sits in the Aspect tab and never said so,
// while the cap itself lives in Graphics - so a player could sit at
// 28-31 FPS without knowing a cap was on (0.1.32 device log:
// bloom 0, render 70%, dyn 1, fps_cap 30). A saved 30 cap from
// before this migration moves once to 60, explained that session
// (Options::migration_fps_note); any other saved cap stands, and a
// 30 the player picks after the migration is explicit and stays.
inline constexpr int64_t kSettingsMigration = 5;

struct SettingsMigration {
    bool applied = false;         // any value below replaced the saved one
    bool render_applied = false;  // migration 1 replaced render scale / dyn_res
    bool fps_applied = false;     // migration 2 replaced a saved 30 FPS cap with 60
    bool simple_fps_applied = false;  // migration 3 set the simple FPS HUD
    bool layout_applied = false;      // migration 4 centred PAUSE/GYRO, shrank KAMERA
    bool fullscreen_applied = false;  // migration 5 fullscreen + ultrawide default
    uint32_t render_percent = 70;  // app::Settings::render_percent after migration
    bool dyn_res = true;           // Options::dyn_res after migration
    uint32_t fps_cap = 60;         // app::Settings::fps_cap after migration (0 unlimited)
    int64_t version = kSettingsMigration;  // version to persist
};

// Migration 3 (0.1.58): the FPS HUD default becomes simple - FPS,
// AVG, graph and the merged Port by watermark, top centre; the
// other items (ms/GPU/CPU/SoC/RAM/BAT) start off and stay panel
// switches. 0.1.57 saved every item on by default, so a saved file
// whose items are all on never chose them: it moves once. Any item
// already off is an explicit panel choice and the whole HUD stands.
inline SettingsMigration MigrateSettings(int64_t saved_version, bool had_saved_file,
                                         uint32_t render_percent, bool dyn_res,
                                         uint32_t fps_cap,
                                         bool fps_items_explicit = false) {
    SettingsMigration m;
    m.render_percent = render_percent;
    m.dyn_res = dyn_res;
    m.fps_cap = fps_cap;
    if (saved_version >= kSettingsMigration) {
        m.version = saved_version;  // already migrated (or newer): the player's values stand
        return m;
    }
    // No saved file: Load's fresh-install defaults are already
    // 70% + dynamic resolution + 60 FPS, so nothing is overridden -
    // but the version still lands in the first save, or the player's
    // own later change would look like pre-migration settings next boot.
    if (had_saved_file) {
        if (saved_version < 1) {
            m.render_applied = true;
            m.render_percent = 70;
            m.dyn_res = true;
        }
        if (fps_cap == 30) {
            m.fps_applied = true;
            m.fps_cap = 60;
        }
        if (saved_version < 3 && !fps_items_explicit)
            m.simple_fps_applied = true;
        if (saved_version < 4)
            m.layout_applied = true;
        if (saved_version < 5)
            m.fullscreen_applied = true;
        m.applied = m.render_applied || m.fps_applied || m.simple_fps_applied ||
                    m.layout_applied || m.fullscreen_applied;
    }
    return m;
}

}  // namespace game
