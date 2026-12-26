// The app layer the SDK runtime expects from the host (sdk/runtime/app/app.h), Android side.
// The Windows app layer (settings window, splash, relaunch handover) does not exist here: the
// settings live in a toml file the in-game panel edits (src/common/menu.cpp), there is no
// splash and no second instance to hand over to - the same answers MostWanted's and
// ShaolinMonks' hosts give.
// What is real: the output mode is the phone's display, widescreen follows it, and Pace holds
// the frame rate cap for the game's thread.
#include <SDL3/SDL.h>
#include <SDL3/SDL_system.h>
#include <jni.h>
#include <sys/system_properties.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <fstream>
#include <thread>

#include <toml++/toml.hpp>

#include "app/app.h"
#include "build_info.h"
#include "common/menu.h"
#include "host.h"
#include "common/options.h"
#include "common/controls.h"
#include "common/settings_migration.h"
#include "common/ui_tick.h"
#include "core/log.h"
#include "kernel/kernel.h"
#include "image_symbols.h"

namespace app {

Settings& Get() {
    static Settings s;
    return s;
}

// the app's own external folder (Android/data/<package>/files): SDL keeps the path
std::filesystem::path ExeDir() {
    static const std::filesystem::path dir = [] {
        const char* p = SDL_GetAndroidExternalStoragePath();
        return p ? std::filesystem::path(p) : std::filesystem::path();
    }();
    return dir;
}

// hand the sensor-landscape choice to the activity, which owns the window's
// orientation: on, the game follows the phone between the two landscape sides; off,
// it sits in the one fixed landscape. Called when the settings land and whenever
// they are saved (the panel closing), which is when a toggle takes hold.
void PushOrientation() {
    // Section 92: app::Save() calls this on every save, and the bridge's
    // PortSetSetting saves per change - two presses in a row meant two
    // JNI orientation pushes inside a second, from inside the guest's
    // script execution, and the device logs end right after the second
    // one. Only push when the value actually changed (the first push
    // after boot always goes through).
    static bool s_pushed = false;
    static bool s_last = false;
    const bool on = game::Opt().sensor_landscape;
    if (s_pushed && s_last == on) return;
    s_pushed = true;
    s_last = on;
    JNIEnv* env = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
    jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (!env || !activity) return;
    jclass cls = env->GetObjectClass(activity);
    if (!cls) return;
    if (jmethodID mid = env->GetMethodID(cls, "applySensorLandscape", "(Z)V"))
        env->CallVoidMethod(activity, mid, on ? JNI_TRUE : JNI_FALSE);
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(cls);
}

}  // namespace app
namespace host {
void RestartApp() {
    JNIEnv* env = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
    jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (!env || !activity) return;
    jclass cls = env->GetObjectClass(activity);
    if (!cls) return;
    if (jmethodID mid = env->GetMethodID(cls, "restartApp", "()V"))
        env->CallVoidMethod(activity, mid);
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(cls);
}
}  // namespace host
namespace app {

// the settings_migration version of the loaded file, written back
// on every save (common/settings_migration.h); 0 until Load decides
int64_t g_settings_migration = 0;

// the settings file (settings.toml in the app's folder): the app's own fields plus the
// game's, through the kGame.options table. Read once before the window opens, written
// when the settings panel closes.
void Load() {
    std::filesystem::path path = ExeDir() / kGame.settings;
    toml::table t;
    try {
        t = toml::parse_file(path.string());
    } catch (const toml::parse_error&) {
        // fresh install: the Seimbang preset (common/
        // graphics_preset.h), the thermal-safe default. 100% of a
        // 1080p output is a 1440x1080 internal frame, 2.25x the
        // guest's 640x480, and a race holds only ~30 FPS there on a
        // Mali-G68 (0.1.28 log); 70% is still 1008x756, well above
        // the original 480p, with dynamic resolution guarding it
        // (bloom/fog keep their Options defaults, on). A saved
        // settings file is the player's own choice, apart from the
        // one-time migration below - presets never override it.
        Get().render_percent = 70;
        game::Opt().dyn_res = true;
        Get().fps_cap = 60;  // fresh default: no 30 cap unless the player picks it
        // fresh defaults need no migration, but the version is
        // persisted on the first save so a later change of the
        // player's own is never mistaken for pre-migration settings
        g_settings_migration = game::MigrateSettings(0, false, Get().render_percent,
                                                     game::Opt().dyn_res, Get().fps_cap)
                                   .version;
        LOGI("settings: defaults (no readable settings file)");
        PushOrientation();
        return;
    }
    Settings& s = Get();
    if (auto v = t["render_percent"].value<int64_t>())
        s.render_percent = uint32_t(*v);
    else
        s.render_percent = 70;  // key absent: the fresh-install default
    if (!t["dyn_res"].value<bool>().has_value()) game::Opt().dyn_res = true;
    if (auto v = t["fps_cap"].value<int64_t>()) s.fps_cap = uint32_t(*v);
    if (auto v = t["vsync"].value<bool>()) s.vsync = *v;
    if (auto v = t["frame_pacing"].value<bool>()) s.frame_pacing = *v;
    if (auto v = t["aniso"].value<int64_t>()) s.aniso = uint32_t(*v);
    if (auto v = t["join_ip"].value<std::string>()) s.join_ip = *v;
    if (auto v = t["relay_addr"].value<std::string>()) s.relay_addr = *v;
    if (auto v = t["online_lan"].value<bool>()) s.online_lan = *v;
    if (auto v = t["room_name"].value<std::string>()) s.room_name = *v;
    for (const Option& o : kGame.options) {
        if (o.flag) {
            if (auto v = t[o.key].value<bool>()) *o.flag = *v;
        } else if (o.value) {
            if (auto v = t[o.key].value<int64_t>()) *o.value = uint32_t(*v);
        }
    }
    if (kGame.load) kGame.load(&t);
    LOGI("settings: loaded %s", path.string().c_str());
    // the values that change what a session draws, named once: a menu
    // that is black only on reopen (bloom off saved by the low-end
    // preset) is undiagnosable from a log that never prints them
    LOGI("settings: bloom %d fog %d ultrawide %d aspect %u render %u%% dyn %d fps_cap %u frame_pacing %d",
         game::Opt().bloom ? 1 : 0, game::Opt().fog ? 1 : 0, game::Opt().ultrawide ? 1 : 0,
         game::Opt().aspect_ratio, s.render_percent, game::Opt().dyn_res ? 1 : 0, s.fps_cap,
         s.frame_pacing ? 1 : 0);
    // one-time migrations (common/settings_migration.h), each step
    // gated on its own version: saved settings from before the 70%
    // default move to 70% + dynamic resolution once (migration 1),
    // and a saved 30 FPS cap the low-end preset set without saying
    // so moves to 60 once (migration 2). Saved back at once - also
    // when only the version moves, so a 30 picked later is plainly
    // the player's own - and whatever they change afterwards stands
    const int64_t saved_migration = t["settings_migration"].value<int64_t>().value_or(0);
    // explicit FPS HUD choice = any 0.1.57 item already off
    const bool fps_explicit = !(game::Opt().fps_show_fps && game::Opt().fps_show_avg &&
                                game::Opt().fps_show_frametime && game::Opt().fps_show_graph &&
                                game::Opt().fps_show_gpu && game::Opt().fps_show_cpu &&
                                game::Opt().fps_show_soc && game::Opt().fps_show_ram &&
                                game::Opt().fps_show_bat);
    const game::SettingsMigration mig = game::MigrateSettings(
        saved_migration, true, s.render_percent, game::Opt().dyn_res, s.fps_cap,
        fps_explicit);
    g_settings_migration = mig.version;
    if (mig.render_applied) {
        game::Opt().migration_note = true;
        game::Opt().migration_from_percent = s.render_percent;
        s.render_percent = mig.render_percent;
        game::Opt().dyn_res = mig.dyn_res;
        LOGI("settings: migration 1 applied once: render scale %u%% -> %u%%, "
             "dynamic resolution on (changeable in the panel, never repeated)",
             game::Opt().migration_from_percent, s.render_percent);
    }
    if (mig.fps_applied) {
        game::Opt().migration_fps_note = true;
        LOGI("settings: migration 2 applied once: fps_cap %u -> %u "
             "(the low-end preset's silent 30 cap; picking 30 again in "
             "the panel stands, never repeated)",
             s.fps_cap, mig.fps_cap);
        s.fps_cap = mig.fps_cap;
    }
    if (mig.simple_fps_applied) {
        auto& o = game::Opt();
        o.show_fps = true;
        o.fps_show_fps = o.fps_show_avg = o.fps_show_graph = true;
        o.meter_graph = true;
        o.fps_show_frametime = o.fps_show_gpu = o.fps_show_cpu = false;
        o.fps_show_soc = o.fps_show_ram = o.fps_show_bat = false;
        o.watermark_merge = o.wm_merge = true;
        if (o.meter_x == 500 && o.meter_y == 8) { /* already top centre */ }
        LOGI("settings: migration 3 applied once: simple FPS HUD "
             "(FPS+AVG+graph+Port by, merged, top centre; other items "
             "off, panel switches, never repeated)");
    }
    if (mig.layout_applied) {
        controls::CentrePauseGyroShrinkKamera(controls::Prof());
        LOGI("settings: migration 4 applied once: PAUSE/GYRO centred, "
             "KAMERA back to scale 1 (editor can change both, never repeated)");
    }
    if (mig.fullscreen_applied) {
        // 1.0.0 presented the FULL SCREEN default pillarboxed 4:3
        // (portrait display mode read as width/height) and stretched
        // when wide; move once to fullscreen + ultrawide widening.
        // A deliberate narrower ratio stands, 4:3 was the bug's face.
        if (game::Opt().aspect_ratio == 133) game::Opt().aspect_ratio = 0;
        game::Opt().ultrawide = true;
        LOGI("settings: migration 5 applied once: fullscreen aspect %u "
             "ultrawide on (panel can change both, never repeated)",
             game::Opt().aspect_ratio);
    }
    if (mig.applied || mig.version != saved_migration) Save();
    PushOrientation();
}

void Save() {
    toml::table t;
    const Settings& s = Get();
    t.insert("settings_migration", g_settings_migration);
    t.insert("render_percent", int64_t(s.render_percent));
    t.insert("fps_cap", int64_t(s.fps_cap));
    t.insert("vsync", s.vsync);
    t.insert("frame_pacing", s.frame_pacing);
    t.insert("aniso", int64_t(s.aniso));
    t.insert("join_ip", s.join_ip);
    t.insert("relay_addr", s.relay_addr);
    t.insert("online_lan", s.online_lan);
    t.insert("room_name", s.room_name);
    for (const Option& o : kGame.options) {
        if (o.flag)
            t.insert(o.key, *o.flag);
        else if (o.value)
            t.insert(o.key, int64_t(*o.value));
    }
    if (kGame.save) kGame.save(&t);
    std::filesystem::path path = ExeDir() / kGame.settings;
    std::ofstream out(path);
    if (out) {
        out << t;
        LOGI("settings: saved %s", path.string().c_str());
    }
    PushOrientation();
}

namespace {

std::string Property(const char* name) {
    char v[PROP_VALUE_MAX] = {};
    __system_property_get(name, v);
    return v;
}

}  // namespace

void LogSystem() {
    LOGR("%ls (%s), build %s (%s)", kGame.title, IMAGE_XBE, BUILD_VERSION, BUILD_COMMIT);
    LOGR("Port by UNKNUW - github.com/UnknuwProjects");
    LOGR("device: %s %s, Android %s (API %s)", Property("ro.product.manufacturer").c_str(),
         Property("ro.product.model").c_str(), Property("ro.build.version.release").c_str(),
         Property("ro.build.version.sdk").c_str());
}

Mode Desktop() {
    const SDL_DisplayMode* m = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    if (!m) return {0, 0};
    return {uint32_t(m->w), uint32_t(m->h)};
}

Mode Output() {
    // the window is the screen: the output is the display's own mode
    return Desktop();
}

bool Widescreen() {
    // 3:2 or wider and the console reports a widescreen TV (app.h); the host runs landscape, so
    // the long edge is the width. Without a display answer yet, a phone in landscape is wide.
    Mode o = Output();
    if (!o.width || !o.height) return true;
    uint32_t w = o.width > o.height ? o.width : o.height;
    uint32_t h = o.width > o.height ? o.height : o.width;
    return w * 2 >= h * 3;
}

// dynamic resolution (section 222): while the option is on, Pace
// walks this effective percent between 50 and the player's own
// render percent, judged on the frames' real work time - down in
// one proportional step when the work crowds the frame budget,
// back up slowly when there is clear headroom. 0 = not engaged.
std::atomic<uint32_t> g_dyn_percent{0};

// how much bigger (or smaller) than the guest's frame the renderer draws it: the output's
// height at the render percent, SSAA doubling it for the presenter to average back down
float RenderScale(uint32_t guest_height) {
    uint32_t percent = Get().render_percent;
    if (game::Opt().dyn_res) {
        const uint32_t eff = g_dyn_percent.load();
        if (eff && eff < percent) percent = eff;
    }
    float h = Output().height * (percent / 100.0f);
    if (game::Opt().anti_aliasing == game::kAaSsaa) h *= 2.0f;
    return guest_height ? std::max(h / guest_height, 0.1f) : 1.0f;
}

int Instance() { return 0; }  // a second copy for system-link tests is a PC concept

// no splash beside the exe and no relaunch handover on Android
void SplashFirstFrame() {}
bool HandingOver() { return false; }
void FinishHandover() {}

std::recursive_mutex& UiLock() {
    static std::recursive_mutex m;
    return m;
}

// the display's refresh rate, 0 when unreadable; re-read every
// few seconds so a display change is picked up without asking
// SDL every frame
uint32_t DisplayRefreshRate() {
    using clock = std::chrono::steady_clock;
    static uint32_t cached = 0;
    static clock::time_point last{};
    const auto now = clock::now();
    if (cached && now - last < std::chrono::seconds(5)) return cached;
    last = now;
    SDL_Window* w = host::Window();
    const SDL_DisplayMode* m =
        SDL_GetCurrentDisplayMode(w ? SDL_GetDisplayForWindow(w) : SDL_GetPrimaryDisplay());
    if (m && m->refresh_rate > 1.0f) cached = uint32_t(std::lround(m->refresh_rate));
    return cached;
}

uint32_t EffectiveFpsCap() {
    const uint32_t cap = Get().fps_cap;
    if (!cap || !game::PanelOpen()) return cap;
    // while the panel is open it steps at the present rate, and a
    // 30/60 cap over a faster display made it feel a generation
    // behind the finger even with exact tracking (section 258);
    // the sister ports present their panels at the display's
    // rate for the same reason. The player's cap returns the
    // moment the panel closes
    const uint32_t rate = DisplayRefreshRate();
    return rate > cap ? rate : cap;
}

void Pace() {
    using clock = std::chrono::steady_clock;
    static clock::time_point next = clock::now();
    static clock::time_point work_start{};
    // Pause while interactive UI is up (0.1.78): panel, layout
    // editor and gyro calibration hold the guest here, after its
    // present and before the next simulation step, so the race
    // stands still behind the panel. The UI keeps redrawing from
    // the re-present tick (ui_tick.h), the guest clock freezes
    // with the guest, and audio fades out in the pump. On close,
    // pacing and the work-time sample restart from now: no burst
    // of catch-up frames, no synthetic long frame feeding dynres.
    if (game::UiActive()) {
        const auto pause_start = clock::now();
        kernel::SetGuestClockPaused(true);
        LOGR("pause: panel/editor open, game paused");
        while (game::UiActive())
            std::this_thread::sleep_for(std::chrono::milliseconds(8));
        kernel::SetGuestClockPaused(false);
        const double held =
            std::chrono::duration<double>(clock::now() - pause_start).count();
        LOGR("pause: resumed after %.1f s", held);
        next = clock::now();
        work_start = clock::now();
        return;
    }
    // dynamic resolution (section 222): the work time of the frame
    // that just finished - from the end of the last Pace to this
    // entry, so the pacing sleep itself never counts as headroom -
    // feeds a slow average; every 45 frames the effective percent
    // steps 5 points toward holding the frame budget
    static double work_ema_ms = 0.0;
    static uint32_t dyn_frames = 0;
    {
        const auto entry = clock::now();
        if (work_start.time_since_epoch().count()) {
            const double ms = std::chrono::duration<double, std::milli>(entry - work_start).count();
            work_ema_ms = work_ema_ms ? work_ema_ms * 0.95 + ms * 0.05 : ms;
            // at most one line a second: a stuttering race logged a
            // line per long frame from the guest thread itself
            static clock::time_point last_long_log{};
            if (ms > 50.0 && entry - last_long_log >= std::chrono::seconds(1)) {
                last_long_log = entry;
                LOGI("probe: long frame %.0f ms", ms);
            }
        }
        if (!game::Opt().dyn_res) {
            g_dyn_percent.store(0);
            dyn_frames = 0;
        } else if (++dyn_frames >= 30) {
            dyn_frames = 0;
            uint32_t target = Get().fps_cap;
            if (!target || target < 60) target = 60;
            const double period = 1000.0 / target;
            const uint32_t user = Get().render_percent;
            uint32_t eff = g_dyn_percent.load();
            if (!eff || eff > user) eff = user;
            static uint32_t headroom_checks = 0;
            // A climb the work time then rejects (0.1.31 log: 50->55
            // at 68.7 s, back to 50 at 69.9 s, a target rebuild each
            // way) doubles the sustained headroom the next climb
            // needs, up to 64 checks (~32 s); a climb that holds
            // resets it. The work here is largely CPU-side and
            // scale-independent, so an easy section's dip below the
            // climb threshold does not mean the higher scale holds.
            static uint32_t headroom_needed = 8;
            static uint64_t pace_frames = 0, climb_frame = 0;
            pace_frames += 30;
            const double work_before = work_ema_ms;
            if (work_ema_ms > period * 0.95 && eff > 50) {
                // Step straight toward the scale the work time asks
                // for instead of 5 points per check: fill cost grows
                // with percent squared, so the percent holding the
                // budget is eff * sqrt(period / work). The old walk
                // took 450 frames (15 s at race pace) from 100 to
                // the 50 floor, a target-rebuild hitch at every step;
                // this lands in one or two steps, at least 5 points.
                double want = eff * std::sqrt(period * 0.9 / work_ema_ms);
                uint32_t stepped = uint32_t(want / 5.0) * 5;
                if (stepped >= eff) stepped = eff > 55 ? eff - 5 : 50;
                eff = std::max(stepped, 50u);
                // the average still describes the old scale; left
                // alone it steps again at the next check and lands
                // a step under the scale that would have held
                work_ema_ms = period * 0.9;
                headroom_checks = 0;
                if (climb_frame && pace_frames - climb_frame < 900)
                    headroom_needed = std::min(headroom_needed * 2, 64u);
                climb_frame = 0;
            } else if (work_ema_ms < period * 0.75 && eff < user) {
                // stepping back up on the first easy check made the
                // scale oscillate every second or so (65<->100 in
                // the beta-1.201 log) and the picture visibly
                // blinked; only climb after sustained headroom
                if (++headroom_checks >= headroom_needed) {
                    eff = std::min(eff + 5, user);
                    headroom_checks = 0;
                    climb_frame = pace_frames;
                }
            } else {
                headroom_checks = 0;
                // a climb that held through an in-between check at
                // the higher scale earns the short requirement back
                if (climb_frame && pace_frames - climb_frame >= 900) {
                    headroom_needed = 8;
                    climb_frame = 0;
                }
            }
            if (eff != g_dyn_percent.load())
                // work_before, not work_ema_ms: the down-step resets
                // the average to period*0.9, so every drop used to
                // log a synthetic 15.0 ms whatever the work was
                LOGI("probe: dynres %u -> %u work %.1f ms", g_dyn_percent.load(), eff, work_before);
            g_dyn_percent.store(eff);
        }
    }
    // The guest's world is built for 60 updates a second (the Xbox
    // original runs at 60), so the loop is never paced below 60: a
    // lower FPS cap is a DISPLAY cap, applied in the backend's
    // Present (section 117) - pacing the loop itself at 30 made the
    // game run in slow motion.
    uint32_t cap = EffectiveFpsCap();
    if (cap && cap < 60) cap = 60;
    // Unlimited (0, or a saved cap above 60 from older builds) is a
    // display choice, not a game-speed one: the guest advances one
    // fixed step per presented frame, so pacing the loop at 90/120
    // ran the whole game fast instead of smoother. The loop therefore
    // always paces at the native stable 60 Hz; Unlimited only lifts
    // the display stride in the backend's Present.
    if (!cap || cap > 60) cap = 60;
    auto now = clock::now();
    if (!cap) {
        next = now;
        work_start = clock::now();
        return;
    }
    auto period = std::chrono::nanoseconds(1000000000ull / cap);
    next += period;
    if (next < now - period) next = now;
    while (clock::now() + std::chrono::milliseconds(2) < next) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    while (clock::now() < next) std::this_thread::yield();
    work_start = clock::now();
}

}  // namespace app
