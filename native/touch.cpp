// Native-mobile racing controls for Speed Kings, function-first: every
// button shows what it does in the game (proven from the XBE default
// config 1: A throttle, X front brake, RT rear brake/skid, B attack,
// Y powerdown, White powerband boost, LT trick, Back camera, Start
// pause, D-pad lean/menu), with the original Xbox button as a small
// colour chip (A green, B red, X blue, Y yellow). One button sends
// exactly one Xbox input - the old GAS=A+RT / REM=B+LT combos also held
// rear brake / attack+trick and are gone.
// Drawn with ImGui over the picture; fingers tracked from SDL touch events.
#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <map>

#include "common/aspect.h"
#include "common/controls.h"
#include "common/meter.h"
#include "common/panel_gestures.h"
#include "common/options.h"
#include "common/pad_panel_logic.h"
#include "common/skin_logic.h"
#include "common/steer_logic.h"
#include "common/loading.h"
#include "common/auto_gas.h"
#include "common/text_input.h"
#include "core/input.h"
#include "core/log.h"
#include "host.h"

namespace touch {
namespace {

enum Icon { kIconSteerL, kIconSteerR, kIconGas, kIconBrake, kIconAttack,
            kIconSlide, kIconPowerdown, kIconBoost, kIconTrick,
            kIconLeanF, kIconLeanB, kIconDpadL, kIconDpadR,
            kIconCamera, kIconPause };

struct Btn {
    const char* label;  // function, the big native label
    const char* xbox;   // original button, small chip
    uint32_t chip;      // Xbox colour of that button (RGB)
    Icon icon;
    // centre + radius live in controls::kSpotDefs (defaults) and the
    // player's profile spot (edited position/size/opacity, panel Kontrol)
    float hit;          // hit radius as a multiple of r (>1: finger area
                        // is bigger than the drawn circle, most for the
                        // held primaries a thumb must not miss)
    int button = -1;    // Pad::buttons bit, or -1
    int analog = -1;    // Pad::analog slot, or -1
    int steer = 0;      // -1 left, +1 right: drives the left stick x
};

// Layout grid (x of width, y/r of height), gameplay-first: GAS is the
// biggest button, tucked into the bottom-right corner where the right
// thumb naturally rests, REM big beside it; SERANG/SKID/SLIDE/BOOST
// form an arc above GAS that a second finger reaches while the thumb
// holds GAS. Steer is big on the left thumb, lean/D-pad above it,
// KAMERA/TRIK small in the top corners, PAUSE bottom centre. Nothing
// overlaps and nothing leaves the screen at 16:9 (the tightest aspect
// horizontally); on wider screens the side margins simply grow.
// analog slots: 0 A, 1 B, 2 X, 3 Y, 4 black, 5 white, 6 LT, 7 RT
// button bits: 0..3 D-pad U/D/L/R, 4 Start, 5 Back
Btn kBtns[] = {
    {"KIRI",    "",    0x9E9E9E, kIconSteerL, 1.50f, -1, -1, -1},
    {"KANAN",   "",    0x9E9E9E, kIconSteerR, 1.50f, -1, -1, +1},
    {"GAS",     "A",   0x52B043, kIconGas, 1.60f, -1, 0, 0},
    {"REM",     "X",   0x2E7CD6, kIconBrake, 1.50f, -1, 2, 0},
    {"SERANG",  "B",   0xE03C31, kIconAttack, 1.60f, -1, 1, 0},
    {"SKID",    "RT",  0x9E9E9E, kIconSlide, 1.70f, -1, 7, 0},
    {"SLIDE",   "Y",   0xF2C500, kIconPowerdown, 1.70f, -1, 3, 0},
    {"BOOST",   "WH",  0xF5F5F5, kIconBoost, 1.70f, -1, 5, 0},
    {"TRIK",    "LT",  0x9E9E9E, kIconTrick, 1.75f, -1, 6, 0},
    {"CONDONG", "^",   0x9E9E9E, kIconLeanF, 1.65f, 0, -1, 0},
    {"WHEELIE", "v",   0x9E9E9E, kIconLeanB, 1.65f, 1, -1, 0},
    {"",        "<",   0x9E9E9E, kIconDpadL, 1.65f, 2, -1, 0},
    {"",        ">",   0x9E9E9E, kIconDpadR, 1.65f, 3, -1, 0},
    {"KAMERA",  "BACK",0x9E9E9E, kIconCamera, 1.75f, 5, -1, 0},
    {"PAUSE",   "START",0x9E9E9E,kIconPause, 1.85f, 4, -1, 0},
};
constexpr int kCount = int(sizeof(kBtns) / sizeof(kBtns[0]));
static_assert(kCount + 2 == controls::kSpotCount, "buttons + ANALOG/GYRO spots stay in step");
enum { kSteerL = 0, kSteerR = 1, kGas = 2, kRem = 3, kTrik = 8, kKamera = 13 };

// the player's edited geometry for button i: centre from the profile spot,
// radius the default radius scaled by the spot's size
const controls::Spot& SpotOf(int i) { return controls::Prof().spot[i]; }
float BX(int i) { return SpotOf(i).x; }
float BY(int i) { return SpotOf(i).y; }
float BR(int i) { return controls::kSpotDefs[i].r * SpotOf(i).s; }
// a button still near its default corner keeps its corner zone below; one
// the player dragged away must not keep claiming the corner it left
bool NearDefault(int i) {
    return std::abs(BX(i) - controls::kSpotDefs[i].x) <= 0.05f &&
           std::abs(BY(i) - controls::kSpotDefs[i].y) <= 0.08f;
}

// Corner zones: a thumb aiming for a corner button lands in the corner
// itself, outside even a generous hit circle (the old GAS centre at
// (0.933, 0.845) r 0.105 missed a natural (0.99, 0.95) thumb press).
// The corner button is therefore eligible anywhere in its corner
// region; nearest-edge scoring in Hit still lets a neighbour win
// wherever the neighbour is genuinely closer, so zones never steal a
// press that lands on or beside another button. Boundaries sit below
// SERANG's hit area / inside REM's and KANAN's visual edges, and above
// CONDONG/BOOST, for the same reason.
constexpr float kCornerRightX = 0.85f;     // GAS: x >= this ...
constexpr float kCornerLeftX = 0.15f;      // KIRI: x <= this ...
constexpr float kCornerBottomY = 0.70f;    // ... and y >= this
constexpr float kCornerTopRightX = 0.90f;  // TRIK: x >= this ...
constexpr float kCornerTopLeftX = 0.10f;   // KAMERA: x <= this ...
constexpr float kCornerTopY = 0.22f;       // ... and y <= this
// The settings gear owns the top-right corner above TRIK: the square
// common/meter.cpp draws there (game::kGearSizeH at a kGearMarginH
// margin, shrunk 2026-12-20). Its finger must reach the UI, never
// the touch overlay - TRIK's corner zone used to swallow it whole,
// so the panel could not be opened by touch at all.
constexpr float kGearBoxH = game::kGearBoxH;  // gear square + margins, of height
bool InGear(float nx, float ny, float aspect) {
    return ny <= kGearBoxH && nx >= 1.0f - kGearBoxH / aspect;
}

// The guest only ever samples the pad's level, once per frame at best,
// and race frames run 52-68 ms - a tap shorter than that landed and
// lifted between two samples and never existed. A press therefore
// stays asserted for at least this long, however fast the finger
// lifts, so one sample always sees it. Time-based on purpose: the
// port poller thread also calls input::Poll, so a latch cleared by
// "the next poll" could be eaten before the guest reads it.
constexpr uint64_t kMinHoldMs = 110;

struct Finger {
    int idx = -1;         // button this finger holds, or -1
    bool ui_owned = false;  // its down landed off-button and went to the UI:
                            // the up must reach the UI too, or ImGui's mouse
                            // stays held and the gear button never clicks
    float sx = 0, sy = 0;   // where it landed (the Auto Gas swipe reads it)
    bool auto_reveal = false;  // this finger swiped GAS up: icon shown
};
// fingers are main-thread only (OnEvent); what the guest and render
// threads read is published through the atomics below. The old shared
// bool array was cleared then re-set on every finger event, so a poll
// landing mid-refresh saw every button released at once.
std::map<SDL_FingerID, Finger> g_fingers;
std::atomic<uint32_t> g_finger_mask{0};

// the layout editor's raw fingers (its pinch reads them): recorded on
// the main thread from the same events, published through a sequence
// lock for the render thread that draws the editor, so a pinch never
// starts from a half-written pair of positions
std::map<SDL_FingerID, std::pair<float, float>> g_editor_finger_map;
std::atomic<uint32_t> g_editor_seq{0};
std::atomic<int> g_editor_count{0};
std::atomic<float> g_editor_x[4] = {}, g_editor_y[4] = {};
void PublishEditorFingers() {
    g_editor_seq.fetch_add(1, std::memory_order_acq_rel);  // odd: writing
    int n = 0;
    for (auto& [id, pos] : g_editor_finger_map) {
        if (n >= 4) break;
        g_editor_x[n].store(pos.first, std::memory_order_relaxed);
        g_editor_y[n].store(pos.second, std::memory_order_relaxed);
        n++;
    }
    g_editor_count.store(n, std::memory_order_relaxed);
    g_editor_seq.fetch_add(1, std::memory_order_release);  // even: stable
}
void ClearEditorFingers() {
    if (g_editor_finger_map.empty()) return;
    g_editor_finger_map.clear();
    PublishEditorFingers();
}
std::atomic<uint64_t> g_latch_until[kCount] = {};
// Auto Gas: latched throttle from the swipe-up icon; reveal while a
// GAS finger is swiping up toward it (common/auto_gas.h)
std::atomic<bool> g_auto_gas{false};
std::atomic<bool> g_auto_reveal{false};
std::atomic<float> g_auto_progress{0.0f};  // finger travel GAS->AUTO icon
std::atomic<int> g_steer_last{0};  // both steers held: the later press wins
// steer variants (panel Kontrol): analog touch stick + gyro tilt.
// The analog finger's shaped value and the gyro's last shaped value
// are published for Apply/Draw; -2 in Finger::idx marks the analog
// finger so it never presses a button.
std::atomic<float> g_analog_value{0.0f};
std::atomic<float> g_analog_y{0.0f};  // screen-down positive
std::atomic<bool> g_analog_active{false};
std::atomic<float> g_gyro_value{0.0f};
int SteerMode() {
    uint32_t m = game::Opt().steer_mode;
    return m > 1 ? 0 : int(m);
}
// analog base: its own editor spot (default centred between the
// KIRI/KANAN spots), movable/resizable like every button
float AnalogBaseX() { return BX(controls::kSpotAnalog); }
float AnalogBaseY() { return BY(controls::kSpotAnalog); }
float AnalogRadius() { return BR(controls::kSpotAnalog); }
bool InAnalogZone(float nx, float ny, float aspect) {
    float dx = (nx - AnalogBaseX()) * aspect, dy = ny - AnalogBaseY();
    float r = AnalogRadius() * 1.45f;
    return dx * dx + dy * dy <= r * r;
}
// normal free stick: any direction, radial clamp + deadzone.
// x steers, y leans (up = condong, down = wheelie/stoppie, the
// guest left stick's own functions).
void SetAnalog(float nx, float ny, float aspect) {
    float dx = (nx - AnalogBaseX()) * aspect / AnalogRadius();
    float dy = (ny - AnalogBaseY()) / AnalogRadius();
    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 1.0f) { dx /= len; dy /= len; }
    g_analog_value.store(game::steer::Analog(dx, 0.08f),
                         std::memory_order_relaxed);
    g_analog_y.store(game::steer::Analog(dy, 0.08f),
                     std::memory_order_relaxed);
}
void ClearAnalog() {
    g_analog_value.store(0.0f, std::memory_order_relaxed);
    g_analog_y.store(0.0f, std::memory_order_relaxed);
    g_analog_active.store(false, std::memory_order_relaxed);
}
// gyro: tilt from the accelerometer's gravity axis (the racing-game
// way), opened lazily once. Calibration is the panel overlay
// (common/gyro_calibration.h): flat, screen up, 3 s untouched.
bool ReadSensor(float data[3], float& axis) {
    static SDL_Sensor* sensor = nullptr;
    static bool tried = false;
    if (!tried) {
        tried = true;
        if (SDL_InitSubSystem(SDL_INIT_SENSOR)) {
            int count = 0;
            SDL_SensorID* ids = SDL_GetSensors(&count);
            for (int i = 0; i < count && !sensor; i++)
                if (SDL_GetSensorTypeForID(ids[i]) == SDL_SENSOR_ACCEL)
                    sensor = SDL_OpenSensor(ids[i]);
            if (ids) SDL_free(ids);
        }
        LOGI("gyro: accelerometer %s", sensor ? "open" : "unavailable");
    }
    if (!sensor || !SDL_GetSensorData(sensor, data, 3)) return false;
    // landscape wheel roll: gravity swings along device y (the
    // screen-horizontal axis); device x is screen-vertical, so using
    // it steered on pitch up/down like an FPS. RollAxis keeps pitch
    // out; the flipped landscape side reverses the sign.
    bool flipped = SDL_GetCurrentDisplayOrientation(
                       SDL_GetPrimaryDisplay()) ==
                   SDL_ORIENTATION_LANDSCAPE_FLIPPED;
    axis = game::steer::RollAxis(data[0], data[1], data[2], flipped);
    return true;
}
float ReadGyro() {
    float data[3] = {0, 0, 0}, axis = 0;
    if (!ReadSensor(data, axis)) return 0.0f;
    auto& o = game::Opt();
    float centre = (float(o.gyro_center) - 1000.0f) / 1000.0f;
    float v = game::steer::Gyro(axis, centre, float(o.gyro_sens),
                                float(o.gyro_deadzone) / 100.0f);
    if (o.gyro_invert) v = -v;
    // very light smoothing: 0.45 felt laggy (Connor 0.1.61), 0.8
    // still takes the edge off hand tremor without delaying steer
    float prev = g_gyro_value.load(std::memory_order_relaxed);
    v = prev + (v - prev) * 0.8f;
    g_gyro_value.store(v, std::memory_order_relaxed);
    return v;
}

float Dist2(int i, float nx, float ny, float aspect) {
    float dx = (nx - BX(i)) * aspect;
    float dy = ny - BY(i);
    return dx * dx + dy * dy;
}

bool HeldByOther(int idx, SDL_FingerID self) {
    for (auto& [id, f] : g_fingers)
        if (id != self && f.idx == idx) return true;
    return false;
}

bool CornerOwns(int i, float nx, float ny) {
    if (!NearDefault(i)) return false;
    switch (i) {
        case kGas:    return nx >= kCornerRightX && ny >= kCornerBottomY;
        case kSteerL: return nx <= kCornerLeftX && ny >= kCornerBottomY;
        case kTrik:   return nx >= kCornerTopRightX && ny > kGearBoxH && ny <= 0.27f;
        case kKamera: return nx <= kCornerTopLeftX && ny <= kCornerTopY;
        default:      return false;
    }
}

// The arc and D-pad buttons sit far apart in height units once the
// x axis is stretched by the aspect (SKID-SLIDE centres are 0.26H
// apart on a 19.5:9 phone, hit radii summed 0.17H), so even generous
// hit circles left dead gaps between them: a tap there landed on no
// button, went to the UI, and a quick tap was simply lost. A fresh
// press (or a finger acquiring a button by sliding on) therefore
// also accepts the nearest button whose visual edge is within this
// margin, capped by centre distance so a tiny button's reach stays
// proportional - PAUSE must not claim the bottom-centre screen. The
// screen middle stays dead: no button edge is anywhere near it.
constexpr float kFallbackEdgeH = 0.075f;   // max dist past the visual edge
constexpr float kFallbackMaxR = 2.35f;     // ... and max centre distance, in r
// prefer_unheld only redirects within this edge-score distance of the
// held winner. Unbounded, a second finger tapping the centre of a
// held small button could be redirected to a far neighbour; bounded,
// the GAS-held second finger aiming SERANG and landing on GAS's top
// edge (score gap ~0.07H) still gets SERANG, while a tap deep inside
// the held button stays that button.
constexpr float kPreferUnheldDeltaH = 0.09f;
// Steer slide transfer accepts a slightly wider edge margin than the
// tap fallback: the comparison is only against the steer button the
// same thumb already holds, so crossing its midpoint cannot steal
// anything, and a diagonal slide crosses further from both centres.
constexpr float kSteerCrossEdgeH = 0.085f;

float EdgeScore(int i, float nx, float ny, float aspect) {
    return std::sqrt(Dist2(i, nx, ny, aspect)) - BR(i);
}

// Nearest button wins, scored by distance to the visual edge
// (dist - r), among buttons whose hit circle (or corner zone) covers
// the point - plus, when fallback is set, buttons inside the bounded
// fallback margin above. Edge scoring means a press inside a drawn
// circle always belongs to that button, and in the gap between two
// buttons the one whose edge is closer wins - a big button's
// generous hit circle can catch misses without swallowing its
// neighbours. On a fresh press (prefer_unheld) a button another
// finger already holds yields to the nearest unheld candidate within
// the delta above: the second finger reaching for SERANG while the
// thumb holds GAS lands in GAS's extended area often enough, and
// re-pressing an already-asserted GAS does nothing. Callers keep the
// gear box and KEYBOARD pill out before calling, so the fallback can
// never steal either.
int Hit(float nx, float ny, float aspect, SDL_FingerID self, bool prefer_unheld,
        bool fallback) {
    int best = -1, best_unheld = -1;
    float best_score = 1e9f, best_unheld_score = 1e9f;
    for (int i = 0; i < kCount; i++) {
        if (SteerMode() != game::steer::kButtons && kBtns[i].steer) continue;
        float dist = std::sqrt(Dist2(i, nx, ny, aspect));
        float score = dist - BR(i);
        bool eligible = dist <= BR(i) * kBtns[i].hit || CornerOwns(i, nx, ny);
        if (!eligible &&
            !(fallback && score <= kFallbackEdgeH && dist <= BR(i) * kFallbackMaxR))
            continue;
        if (score < best_score) { best_score = score; best = i; }
        if (!HeldByOther(i, self) && score < best_unheld_score) {
            best_unheld_score = score;
            best_unheld = i;
        }
    }
    if (prefer_unheld && best_unheld >= 0 &&
        best_unheld_score <= best_score + kPreferUnheldDeltaH)
        return best_unheld;
    return best;
}

// Held primaries: the finger that pressed GAS/REM/steer keeps it until
// the finger lifts. A racing thumb drifts and slides across
// neighbours; transferring or releasing on that motion dropped GAS
// mid-race. Steer is the one exception: sliding KIRI<->KANAN is how a
// thumb changes direction, so that transfer stays.
bool IsSticky(int idx) {
    return idx == kGas || idx == kRem || kBtns[idx].steer != 0;
}

void Refresh() {
    uint32_t mask = 0;
    for (auto& [id, f] : g_fingers)
        if (f.idx >= 0) mask |= 1u << f.idx;
    g_finger_mask.store(mask, std::memory_order_release);
}

// buttons the game should see right now: fingers down, plus presses
// still inside their minimum hold
uint32_t DownMask() {
    uint32_t mask = g_finger_mask.load(std::memory_order_acquire);
    if (g_auto_gas.load(std::memory_order_relaxed)) mask |= 1u << kGas;
    uint64_t now = SDL_GetTicks();
    for (int i = 0; i < kCount; i++)
        if (g_latch_until[i].load(std::memory_order_relaxed) > now) mask |= 1u << i;
    return mask;
}

void Press(int idx, SDL_FingerID self) {
    if (HeldByOther(idx, self)) return;  // already asserted, no new edge
    uint64_t until = SDL_GetTicks() + kMinHoldMs;
    if (g_latch_until[idx].load(std::memory_order_relaxed) < until)
        g_latch_until[idx].store(until, std::memory_order_relaxed);
    // the opposite control's latch dies with a fresh press, so a quick
    // GAS tap followed by REM never asserts both at once
    if (idx == kSteerL) g_latch_until[kSteerR].store(0, std::memory_order_relaxed);
    if (idx == kSteerR) g_latch_until[kSteerL].store(0, std::memory_order_relaxed);
    if (idx == kGas) g_latch_until[kRem].store(0, std::memory_order_relaxed);
    if (idx == kRem) g_latch_until[kGas].store(0, std::memory_order_relaxed);
    if (kBtns[idx].steer) g_steer_last.store(kBtns[idx].steer, std::memory_order_relaxed);
    LOGI("touch: %s down", kBtns[idx].label);
}

void Leave(int idx, SDL_FingerID self, bool cancel) {
    if (idx < 0 || HeldByOther(idx, self)) return;
    // a cancel is the system taking the gesture, not a tap: no latch
    if (cancel) g_latch_until[idx].store(0, std::memory_order_relaxed);
    LOGI("touch: %s up", kBtns[idx].label);
}

void ClearAll() {
    g_auto_gas.store(false, std::memory_order_relaxed);
    g_auto_reveal.store(false, std::memory_order_relaxed);
    g_auto_progress.store(0.0f, std::memory_order_relaxed);
    g_fingers.clear();
    g_finger_mask.store(0, std::memory_order_release);
    for (auto& latch : g_latch_until) latch.store(0, std::memory_order_relaxed);
    g_steer_last.store(0, std::memory_order_relaxed);
    ClearAnalog();
}

bool Active() {
    // The overlay stays up on the Input Name screen, keyboard or not
    // (0.1.19 hid it for the whole screen; it only came back after a
    // panel open/close). The panel / touch-off hides it, and so does a
    // connected gamepad (1.0.2): pad in hand, buttons step aside, and
    // unplugging brings them back. The layout editor always shows
    // them, so arranging works with a pad plugged in.
    return game::padpanel::TouchVisible(game::Opt().touch_controls,
                                        game::Opt().panel_open,
                                        input::PadConnected(),
                                        controls::LayoutEdit());
}
// Manual KEYBOARD pill on the Input Name screen, top centre clear of
// the grid: tap raises/drops the phone keyboard; it never rises alone.
bool InKeyboardBtn(float nx, float ny) {
    return game::text::Active() && nx >= 0.415f && nx <= 0.585f && ny >= 0.03f &&
           ny <= 0.11f;
}

}  // namespace

int EditorFingers(float (*out)[2], int max) {
    for (;;) {
        uint32_t seq = g_editor_seq.load(std::memory_order_acquire);
        if (seq & 1) continue;  // a publish is mid-write
        int n = std::min(g_editor_count.load(std::memory_order_relaxed), max);
        for (int i = 0; i < n; i++) {
            out[i][0] = g_editor_x[i].load(std::memory_order_relaxed);
            out[i][1] = g_editor_y[i].load(std::memory_order_relaxed);
        }
        if (g_editor_seq.load(std::memory_order_acquire) == seq) return n;
    }
}

bool OnEvent(const SDL_Event& e) {
    if (controls::LayoutEdit()) {
        // the editor owns the fingers: record them raw for its pinch
        // (two fingers size the selected button), no game press or
        // latch survives into it, and the events still reach the UI,
        // whose mouse is the first finger (drag + the editor bar)
        ClearAll();
        switch (e.type) {
            case SDL_EVENT_FINGER_DOWN:
            case SDL_EVENT_FINGER_MOTION:
                g_editor_finger_map[e.tfinger.fingerID] = {e.tfinger.x, e.tfinger.y};
                PublishEditorFingers();
                break;
            case SDL_EVENT_FINGER_UP:
            case SDL_EVENT_FINGER_CANCELED:
                g_editor_finger_map.erase(e.tfinger.fingerID);
                PublishEditorFingers();
                break;
            default:
                break;
        }
        return false;
    }
    ClearEditorFingers();
    if (!Active()) {
        // panel up or touch off: no press or latch survives into it,
        // and the finger belongs to the UI
        ClearAll();
        return false;
    }
    int w = 0, h = 0;
    host::WindowPixels(w, h);
    float aspect = h > 0 ? float(w) / float(h) : 16.0f / 9.0f;
    switch (e.type) {
        case SDL_EVENT_FINGER_DOWN: {
            if (InKeyboardBtn(e.tfinger.x, e.tfinger.y)) {
                bool up = game::text::ToggleKeyboard();
                LOGI("touch: KEYBOARD %s", up ? "up" : "down");
                return true;
            }
            if (InGear(e.tfinger.x, e.tfinger.y, aspect)) return false;  // the gear's
            int idx = Hit(e.tfinger.x, e.tfinger.y, aspect, e.tfinger.fingerID, true, true);
            if (SteerMode() == game::steer::kAnalog && idx < 0 &&
                InAnalogZone(e.tfinger.x, e.tfinger.y, aspect)) {
                idx = -2;  // the analog stick finger
                g_analog_active.store(true, std::memory_order_relaxed);
                SetAnalog(e.tfinger.x, e.tfinger.y, aspect);
            }
            if (idx == kGas && g_auto_gas.load(std::memory_order_relaxed)) {
                // tap GAS again: Auto Gas off, and this finger does
                // not press GAS either -- the tap is the off switch
                g_auto_gas.store(false, std::memory_order_relaxed);
                LOGI("touch: AUTO GAS off");
                idx = -3;
            } else if (idx >= 0) {
                Press(idx, e.tfinger.fingerID);
            }
            g_fingers[e.tfinger.fingerID] = {idx, idx < 0, e.tfinger.x, e.tfinger.y, false};
            Refresh();
            return idx >= 0 || idx == -3;
        }
        case SDL_EVENT_FINGER_MOTION: {
            // a motion for a finger never seen down (it landed while the
            // panel was up) re-acquires its button; its up still goes to
            // the UI, which may own that finger
            auto it = g_fingers.find(e.tfinger.fingerID);
            if (it == g_fingers.end()) it = g_fingers.emplace(e.tfinger.fingerID, Finger{-1, true}).first;
            int cur = it->second.idx;
            if (cur == kGas && !g_auto_gas.load(std::memory_order_relaxed)) {
                float dy_up = it->second.sy - e.tfinger.y;
                bool reveal = game::autogas::Reveal(dy_up);
                if (reveal != it->second.auto_reveal) {
                    it->second.auto_reveal = reveal;
                    g_auto_reveal.store(reveal, std::memory_order_relaxed);
                }
                g_auto_progress.store(
                    reveal ? game::autogas::Progress(e.tfinger.x, e.tfinger.y,
                                                     BX(kGas), BY(kGas),
                                                     BR(kGas), aspect)
                           : 0.0f,
                    std::memory_order_relaxed);
                if (reveal && game::autogas::TouchesIcon(
                                  e.tfinger.x, e.tfinger.y, BX(kGas), BY(kGas),
                                  BR(kGas), aspect)) {
                    g_auto_gas.store(true, std::memory_order_relaxed);
                    it->second.auto_reveal = false;
                    g_auto_reveal.store(false, std::memory_order_relaxed);
                    g_auto_progress.store(0.0f, std::memory_order_relaxed);
                    LOGI("touch: AUTO GAS on");
                }
            }
            if (cur == -2) {
                SetAnalog(e.tfinger.x, e.tfinger.y, aspect);
                return true;
            }
            // A finger sliding around inside the gear box is the
            // gear's, never an acquire: TRIK's wider hit circle now
            // reaches into the box, and this finger's down may never
            // have been recorded (it returned to the UI above).
            bool in_gear = InGear(e.tfinger.x, e.tfinger.y, aspect);
            // Fallback + prefer_unheld only while acquiring (cur < 0):
            // a held non-sticky button must not transfer across a gap
            // to whichever neighbour's edge the drift approaches, and
            // a slide-on second finger gets the same SERANG-while-GAS
            // treatment as a fresh press.
            int hit = in_gear && cur < 0
                          ? -1
                          : Hit(e.tfinger.x, e.tfinger.y, aspect, e.tfinger.fingerID,
                                cur < 0, cur < 0);
            if (cur >= 0 && IsSticky(cur)) {
                int opp = cur == kSteerL ? kSteerR : cur == kSteerR ? kSteerL : -1;
                // Transfer when the opposite steer wins the hit test,
                // or when the thumb has crossed into its side of the
                // gap between the steer circles: on wide screens (or
                // sliding diagonally) that gap is outside both hit
                // circles, and requiring hit == opp left the old
                // direction asserted while the thumb sat over the
                // other button's side.
                float opp_score = opp >= 0 ? EdgeScore(opp, e.tfinger.x, e.tfinger.y, aspect)
                                           : 1e9f;
                bool crossed = opp >= 0 && opp_score <= kSteerCrossEdgeH &&
                               opp_score < EdgeScore(cur, e.tfinger.x, e.tfinger.y, aspect);
                if (opp >= 0 && (hit == opp || crossed)) {
                    Leave(cur, e.tfinger.fingerID, false);
                    Press(opp, e.tfinger.fingerID);
                    it->second.idx = opp;
                }
                // otherwise keep the primary however far the thumb
                // drifts; only the finger lifting releases it
            } else if (hit >= 0 && hit != cur &&
                       (cur < 0 || EdgeScore(hit, e.tfinger.x, e.tfinger.y, aspect) <= 0)) {
                // Acquiring fingers take the hit as-is. A finger already
                // holding a non-sticky button only transfers onto a
                // neighbour's drawn circle: drifting into its extended
                // hit area (SERANG thumb slipping down into GAS's)
                // used to drop the held button and press the neighbour.
                Leave(cur, e.tfinger.fingerID, false);
                Press(hit, e.tfinger.fingerID);
                it->second.idx = hit;
            } else if (cur >= 0 && hit != cur) {
                // Non-sticky buttons: sliding off releases only well
                // past the hit edge (at least 1.75r), so a finger
                // drifting a little does not drop the button it is
                // holding. The release radius follows the hit radius
                // now that small buttons reach past 1.75r to acquire.
                float release_r = std::max(1.75f, kBtns[cur].hit + 0.35f) * BR(cur);
                if (Dist2(cur, e.tfinger.x, e.tfinger.y, aspect) > release_r * release_r) {
                    Leave(cur, e.tfinger.fingerID, false);
                    it->second.idx = -1;
                }
            }
            Refresh();
            return it->second.idx >= 0 || !it->second.ui_owned;
        }
        case SDL_EVENT_FINGER_UP:
        case SDL_EVENT_FINGER_CANCELED: {
            auto it = g_fingers.find(e.tfinger.fingerID);
            if (it == g_fingers.end()) return false;  // not ours: the UI may own it
            bool ui_owned = it->second.ui_owned;
            if (it->second.idx == -2) ClearAnalog();
            if (it->second.auto_reveal) {
                g_auto_reveal.store(false, std::memory_order_relaxed);
                g_auto_progress.store(0.0f, std::memory_order_relaxed);
            }
            Leave(it->second.idx, e.tfinger.fingerID, e.type == SDL_EVENT_FINGER_CANCELED);
            g_fingers.erase(it);
            Refresh();
            return !ui_owned;
        }
        default:
            return false;
    }
}

void Apply(int, input::Pad& pad) {
    if (!Active() || controls::LayoutEdit()) {
        // a pad taking over ends Auto Gas: it must not resume by
        // itself when the pad is unplugged
        if (input::PadConnected()) {
            g_auto_gas.store(false, std::memory_order_relaxed);
            g_auto_reveal.store(false, std::memory_order_relaxed);
            g_auto_progress.store(0.0f, std::memory_order_relaxed);
        }
        return;
    }
    pad.connected = true;
    uint32_t mask = DownMask();
    for (int i = 0; i < kCount; i++) {
        if (!(mask & (1u << i))) continue;
        const Btn& b = kBtns[i];
        if (b.button >= 0) pad.buttons |= uint16_t(1 << b.button);
        if (b.analog >= 0) pad.analog[b.analog] = 0xFF;
    }
    // primary steer: Tombol full deflection, or the analog stick.
    // With no touch steer held the pad's own stick (gamepad) stands.
    float primary = float(pad.lx) / 32767.0f;
    bool left = mask & (1u << kSteerL), right = mask & (1u << kSteerR);
    if (left && right)
        primary = float(g_steer_last.load(std::memory_order_relaxed));
    else if (left || right)
        primary = left ? -1.0f : 1.0f;
    if (SteerMode() == game::steer::kAnalog) {
        primary = g_analog_value.load(std::memory_order_relaxed);
        if (g_analog_active.load(std::memory_order_relaxed))
            pad.ly = game::steer::ToStick(
                -g_analog_y.load(std::memory_order_relaxed));  // pad y is up
    }
    // gyro: tilt adds on top of the primary steer, scaled by
    // its strength; it never replaces Tombol/Analog.
    if (game::Opt().gyro_assist)
        primary = game::steer::Assist(primary, ReadGyro(),
                                      float(game::Opt().gyro_strength));
    pad.lx = game::steer::ToStick(primary);
}

// Vector function icons, drawn in a unit box around (cx, cy) scaled by r.
// White strokes, SK-red accents; no bitmap assets.
void DrawIcon(ImDrawList* dl, Icon icon, ImVec2 c, float r, ImU32 col, float op = 1.0f) {
    const ImU32 red = IM_COL32(227, 30, 36, int(255 * op));
    auto P = [&](float x, float y) { return ImVec2(c.x + x * r, c.y + y * r); };
    float w = r * 0.13f;
    switch (icon) {
        case kIconSteerL: case kIconDpadL:
            dl->AddPolyline(new ImVec2[3]{P(0.35f,-0.55f),P(-0.4f,0),P(0.35f,0.55f)},3,col,0,w); break;
        case kIconSteerR: case kIconDpadR:
            dl->AddPolyline(new ImVec2[3]{P(-0.35f,-0.55f),P(0.4f,0),P(-0.35f,0.55f)},3,col,0,w); break;
        case kIconGas: {  // gauge arc + needle in the red
            dl->PathArcTo(c, r*0.62f, 3.49f, 6.02f, 24); dl->PathStroke(col,0,w);
            dl->AddLine(P(0,0.25f), P(0.45f,-0.35f), red, w);
            dl->AddCircleFilled(P(0,0.25f), r*0.12f, col); break; }
        case kIconBrake:  // brake disc with drilled holes
            dl->AddCircle(c, r*0.58f, col, 32, w);
            dl->AddCircle(c, r*0.2f, red, 24, w);
            for (int i=0;i<6;i++){ float a=i*1.047f;
                dl->AddCircleFilled(P(0.4f*cosf(a),0.4f*sinf(a)), r*0.07f, col); } break;
        case kIconAttack:  // fist: knuckles + thumb
            for (int i=0;i<4;i++) dl->AddCircle(P(-0.36f+i*0.24f,-0.28f), r*0.15f, col, 16, w*0.8f);
            dl->AddRect(P(-0.45f,-0.15f), P(0.45f,0.45f), col, r*0.12f, 0, w);
            dl->AddLine(P(-0.45f,0.12f), P(0.45f,0.12f), red, w*0.8f); break;
        case kIconSlide:  // rear wheel + skid marks
            dl->AddCircle(P(-0.25f,0.3f), r*0.3f, col, 24, w);
            dl->AddCircle(P(0.45f,0.3f), r*0.3f, col, 24, w);
            dl->AddLine(P(-0.25f,0.3f), P(0.1f,-0.25f), col, w);
            dl->AddLine(P(0.1f,-0.25f), P(0.45f,0.3f), col, w);
            for (int i=0;i<3;i++) dl->AddLine(P(-0.65f,0.62f-i*0.16f), P(-0.05f,0.62f-i*0.16f), red, w*0.8f); break;
        case kIconPowerdown:  // bike laid flat under a barrier
            dl->AddLine(P(-0.6f,-0.45f), P(0.6f,-0.45f), red, w);
            dl->AddLine(P(-0.6f,-0.45f), P(-0.6f,-0.15f), red, w);
            dl->AddLine(P(0.6f,-0.45f), P(0.6f,-0.15f), red, w);
            dl->AddCircle(P(-0.35f,0.4f), r*0.22f, col, 24, w);
            dl->AddCircle(P(0.4f,0.4f), r*0.22f, col, 24, w);
            dl->AddLine(P(-0.35f,0.4f), P(0.05f,0.05f), col, w);
            dl->AddLine(P(0.05f,0.05f), P(0.4f,0.4f), col, w); break;
        case kIconBoost: {  // flame
            ImVec2 pts[7]={P(0,-0.65f),P(0.3f,-0.2f),P(0.55f,0.05f),P(0.35f,0.5f),
                           P(0,0.65f),P(-0.35f,0.5f),P(-0.45f,0.0f)};
            dl->AddConvexPolyFilled(pts,7,red);
            dl->AddCircleFilled(P(0,0.3f), r*0.2f, IM_COL32(255,180,0,int(255*op))); break; }
        case kIconTrick: {  // star
            ImVec2 pts[10];
            for (int i=0;i<10;i++){ float a=-1.571f+i*0.628f, rad=(i%2)?0.28f:0.62f;
                pts[i]=P(rad*cosf(a),rad*sinf(a)); }
            dl->AddConvexPolyFilled(pts,10,IM_COL32(242,197,0,int(255*op))); break; }
        case kIconLeanF:  // tilt forward arrow
            dl->AddPolyline(new ImVec2[3]{P(-0.5f,0.4f),P(0,-0.45f),P(0.5f,0.4f)},3,col,0,w);
            dl->AddLine(P(-0.55f,0.62f), P(0.55f,0.62f), red, w*0.8f); break;
        case kIconLeanB:  // wheelie: front up
            dl->AddCircle(P(-0.4f,0.45f), r*0.24f, col, 24, w);
            dl->AddCircle(P(0.42f,-0.2f), r*0.24f, col, 24, w);
            dl->AddLine(P(-0.4f,0.45f), P(0.42f,-0.2f), col, w);
            dl->AddLine(P(-0.65f,0.7f), P(0.1f,0.7f), red, w*0.8f); break;
        case kIconCamera:
            dl->AddRect(P(-0.55f,-0.35f), P(0.55f,0.45f), col, r*0.1f, 0, w);
            dl->AddCircle(c, r*0.24f, red, 24, w);
            dl->AddRectFilled(P(-0.2f,-0.55f), P(0.2f,-0.35f), col); break;
        case kIconPause:
            dl->AddRectFilled(P(-0.38f,-0.5f), P(-0.12f,0.5f), col);
            dl->AddRectFilled(P(0.12f,-0.5f), P(0.38f,0.5f), col); break;
    }
}

// Pony skin sprite for a spot, pressed variant when held; 0 when
// the skin is off or the sprite is missing (drawn button stands)
uint64_t PonyImage(int spot, bool down) {
    if (!game::skin::Pony(game::Opt().touch_skin)) return 0;
    if (down) {
        char key[64];
        std::snprintf(key, sizeof(key), "%s_tekan", game::skin::kPonyKey[spot]);
        if (uint64_t img = ui::UiImage(key)) return img;
    }
    return ui::UiImage(game::skin::kPonyKey[spot]);
}

ImU32 AccentCol(game::skin::Rgb c, int alpha) {
    return IM_COL32(c.r, c.g, c.b, alpha);
}

void Draw() {
    if (!Active()) return;
    {  // loading squares (own animation, guest draws only the bg quad)
        const ImGuiViewport* vp0 = ImGui::GetMainViewport();
        if (game::LoadingActive() && !game::Opt().panel_open) {
            // ~11 white squares ping-ponging inside the guest track
            // (guest x 0.12..0.88, y 0.828), trail fading behind the
            // direction of travel, like the original reference
            // background list: squares sit under the touch buttons,
            // never drawn over them (0.1.62: dashed bar pierced the
            // KANAN button and its label)
            ImDrawList* dl0 = ImGui::GetBackgroundDrawList();
            float W0 = vp0->Size.x, H0 = vp0->Size.y;
            float img_w = std::min(W0, H0 * game::Aspect());
            float img_h = std::min(H0, W0 / game::Aspect());
            float ox = (W0 - img_w) * 0.5f, oy = (H0 - img_h) * 0.5f;
            // measured from the original reference: track x .125-.875,
            // centre y .831, 11 squares, step .016 and square .0098 of
            // image width, height .013 of image height (squares stretch
            // with the picture like the track does)
            float x0 = ox + 0.125f * img_w, x1 = ox + 0.875f * img_w;
            float sqw = 0.0098f * img_w, sqh = 0.013f * img_h;
            float step = 0.016f * img_w;
            float y = oy + 0.831f * img_h - sqh * 0.5f;
            int n = std::max(12, int((x1 - x0 - sqw) / step) + 1);
            // smooth ping-pong: one step per 18 ms (Connor 0.1.62 and
            // again 0.1.65: still too slow vs the original), continuous
            // position, trail of 11 fading behind, reflected at both
            // track ends so it never shrinks or jumps at the turnaround
            float cycle = 2.0f * float(n - 1);
            float pos = std::fmod(float(SDL_GetTicks()) / 18.0f, cycle);
            float head = pos < float(n - 1) ? pos : cycle - pos;
            float dir = pos < float(n - 1) ? 1.0f : -1.0f;
            for (int d = 10; d >= 0; d--) {
                float i = head - dir * float(d);
                if (i < 0) i = -i;
                if (i > float(n - 1)) i = 2.0f * float(n - 1) - i;
                int a = int(255.0f * std::pow(0.82f, float(d)));
                float x = x0 + i * step;
                dl0->AddRectFilled(ImVec2(x, y), ImVec2(x + sqw, y + sqh),
                                   IM_COL32(255, 255, 255, a));
            }
        }
        if (game::text::Active()) {  // KEYBOARD pill
            ImDrawList* dl0 = ImGui::GetForegroundDrawList();
            float W0 = vp0->Size.x, H0 = vp0->Size.y;
            ImVec2 p0(0.415f * W0, 0.03f * H0), p1(0.585f * W0, 0.11f * H0);
            bool up = game::text::KeyboardUp();
            dl0->AddRectFilled(p0, p1, up ? IM_COL32(160,18,22,220)
                                          : IM_COL32(12,12,16,200), 0.02f * H0);
            dl0->AddRect(p0, p1, IM_COL32(227,30,36,255), 0.02f * H0, 0, 2.5f);
            const char* s = up ? "TUTUP KEYBOARD" : "KEYBOARD";
            ImVec2 ts = ImGui::CalcTextSize(s);
            dl0->AddText(ImVec2((p0.x+p1.x-ts.x)*0.5f, (p0.y+p1.y-ts.y)*0.5f),
                         IM_COL32(255,255,255,255), s);
        }
    }
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float W = vp->Size.x, H = vp->Size.y;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    uint32_t mask = DownMask();
    const bool editing = controls::LayoutEdit();
    const bool pony = game::skin::Pony(game::Opt().touch_skin);
    const game::skin::Accent accent = game::skin::AccentFor(game::Opt().touch_skin);
    for (int i = 0; i < kCount; i++) {
        const Btn& b = kBtns[i];
        if (!editing && SteerMode() != game::steer::kButtons && b.steer) continue;
        ImVec2 c(BX(i) * W, BY(i) * H);
        float r = BR(i) * H;
        bool down = mask & (1u << i);
        // the player's per-button opacity; in the editor a floor keeps a
        // nearly-invisible button findable while it is being arranged
        float op = SpotOf(i).o;
        if (editing) op = std::max(op, 0.35f);
        auto A = [op](int a) { return int(a * op); };
        if (uint64_t img = PonyImage(i, down)) {
            // contributor outline artwork over a thin dark backing
            // so it stays readable on bright scenery; same centre,
            // radius, label and chip as the drawn button
            dl->AddCircleFilled(c, r, IM_COL32(10, 10, 14, A(down ? 170 : 120)), 40);
            dl->AddImage(ImTextureID(img), ImVec2(c.x - r, c.y - r),
                         ImVec2(c.x + r, c.y + r), ImVec2(0, 0), ImVec2(1, 1),
                         IM_COL32(255, 255, 255, A(255)));
            if (editing && i == controls::LayoutSelected())
                dl->AddCircle(c, r + 6, AccentCol(accent.selection, 255), 40, 3.5f);
            // PAUSE artwork already carries its text; KAMERA is icon-only
            const char* label = (i == 14) ? "" :
                (i == kGas && g_auto_gas.load(std::memory_order_relaxed)) ? "AUTO" : b.label;
            if (label[0]) {
                ImVec2 ts = ImGui::CalcTextSize(label);
                float scale = std::min(1.0f, (r * 1.7f) / ts.x);
                dl->AddText(ImGui::GetFont(), ImGui::GetFontSize() * scale,
                            ImVec2(c.x - ts.x * scale * 0.5f, c.y + r * 0.62f),
                            IM_COL32(255, 255, 255, A(240)), label);
            }
            if (b.xbox[0] && i != 14) {
                ImVec2 ts = ImGui::CalcTextSize(b.xbox);
                float scale = 0.72f, pw = ts.x * scale + 10, ph = ts.y * scale + 4;
                ImVec2 p0(c.x - pw * 0.5f, c.y - r - ph * 0.35f);
                ImU32 chip = IM_COL32((b.chip >> 16) & 255, (b.chip >> 8) & 255,
                                      b.chip & 255, A(235));
                dl->AddRectFilled(p0, ImVec2(p0.x + pw, p0.y + ph), chip, ph * 0.5f);
                dl->AddText(ImGui::GetFont(), ImGui::GetFontSize() * scale,
                            ImVec2(p0.x + 5, p0.y + 2), IM_COL32(10, 10, 10, A(255)), b.xbox);
            }
            continue;
        }
        // SK style: near-black glass, red ring, brighter + filled pressed
        dl->AddCircleFilled(c, r, down ? AccentCol(accent.fill, A(200)) : IM_COL32(12, 12, 16, A(120)), 40);
        dl->AddCircle(c, r, down ? AccentCol(accent.bright, A(255)) : AccentCol(accent.ring, A(190)), 40, 2.5f);
        if (editing && i == controls::LayoutSelected())
            dl->AddCircle(c, r + 6, AccentCol(accent.selection, 255), 40, 3.5f);
        float icon_r = b.label[0] ? r * 0.52f : r * 0.8f;
        ImVec2 ic(c.x, c.y - (b.label[0] ? r * 0.22f : 0));
        DrawIcon(dl, b.icon, ic, icon_r, IM_COL32(255, 255, 255, A(240)), op);
        const char* label =
            (i == kGas && g_auto_gas.load(std::memory_order_relaxed)) ? "AUTO" : b.label;
        if (label[0]) {
            ImVec2 ts = ImGui::CalcTextSize(label);
            float scale = std::min(1.0f, (r * 1.7f) / ts.x);
            ImVec2 at(c.x - ts.x * scale * 0.5f, c.y + r * 0.38f);
            dl->AddText(ImGui::GetFont(), ImGui::GetFontSize() * scale, at,
                        IM_COL32(255, 255, 255, A(240)), label);
        }
        if (b.xbox[0]) {  // small original-button chip, Xbox colour
            ImVec2 ts = ImGui::CalcTextSize(b.xbox);
            float scale = 0.72f, pw = ts.x * scale + 10, ph = ts.y * scale + 4;
            ImVec2 p0(c.x - pw * 0.5f, c.y - r - ph * 0.35f);
            ImU32 chip = IM_COL32((b.chip >> 16) & 255, (b.chip >> 8) & 255, b.chip & 255, A(235));
            dl->AddRectFilled(p0, ImVec2(p0.x + pw, p0.y + ph), chip, ph * 0.5f);
            dl->AddText(ImGui::GetFont(), ImGui::GetFontSize() * scale,
                        ImVec2(p0.x + 5, p0.y + 2), IM_COL32(10, 10, 10, A(255)), b.xbox);
        }
    }
    if (!editing && g_auto_reveal.load(std::memory_order_relaxed)) {
        // Auto Gas icon above GAS, joined by a transparent line
        ImVec2 gc(BX(kGas) * W, BY(kGas) * H);
        float gr = BR(kGas) * H;
        ImVec2 ic(gc.x, gc.y - gr * game::autogas::kIconLiftR);
        float ir = gr * game::autogas::kIconRadiusR;
        // the line fills bright as the finger travels toward the icon
        // (progress), with a dot riding the fill tip; the icon lights
        // up once the touch is nearly there, so the player can tell
        // whether it has reached the AUTO point (Connor 2026-12-21)
        float prog = g_auto_progress.load(std::memory_order_relaxed);
        ImVec2 line_a(gc.x, gc.y - gr), line_b(ic.x, ic.y + ir);
        dl->AddLine(line_a, line_b, IM_COL32(255, 255, 255, 70), 3.0f);
        ImVec2 tip(line_a.x, line_a.y + (line_b.y - line_a.y) * prog);
        if (prog > 0.01f)
            dl->AddLine(line_a, tip, AccentCol(accent.bright, 255), 5.0f);
        dl->AddCircleFilled(tip, 7.0f, IM_COL32(255, 255, 255, 255));
        dl->AddCircle(tip, 7.0f, AccentCol(accent.ring, 255), 0, 2.5f);
        bool lit = prog >= 0.75f;
        float pulse = lit ? 0.5f + 0.5f * std::sin(float(SDL_GetTicks()) / 90.0f) : 0.0f;
        if (lit)
            dl->AddCircle(ic, ir + 6.0f + 4.0f * pulse,
                          AccentCol(accent.bright, int(120 + 100 * pulse)), 40, 3.5f);
        dl->AddCircleFilled(ic, ir,
                            lit ? AccentCol(accent.fill, 235) : IM_COL32(12, 12, 16, 170), 40);
        dl->AddCircle(ic, ir, lit ? IM_COL32(255, 255, 255, 255)
                                  : AccentCol(accent.ring, 230), 40, 2.5f);
        // AUTO follows the GAS artwork: the Pony grip sprite when
        // that skin is on (pressed variant once lit), else the
        // drawn gauge icon (Connor 2026-12-23)
        if (uint64_t img = PonyImage(kGas, lit)) {
            dl->AddImage(ImTextureID(img), ImVec2(ic.x - ir, ic.y - ir),
                         ImVec2(ic.x + ir, ic.y + ir), ImVec2(0, 0),
                         ImVec2(1, 1), IM_COL32(255, 255, 255, 255));
        } else {
            DrawIcon(dl, kIconGas, ImVec2(ic.x, ic.y - ir * 0.22f),
                     ir * 0.52f, IM_COL32(255, 255, 255, 245));
        }
        const char* s = "AUTO";
        ImVec2 ts = ImGui::CalcTextSize(s);
        float scale = std::min(1.0f, (ir * 1.7f) / ts.x);
        dl->AddText(ImGui::GetFont(), ImGui::GetFontSize() * scale,
                    ImVec2(ic.x - ts.x * scale * 0.5f,
                           ic.y + ir * (pony ? 0.62f : 0.38f)),
                    IM_COL32(255, 255, 255, 245), s);
    }
    if (editing || SteerMode() == game::steer::kAnalog) {
        ImVec2 c(AnalogBaseX() * W, AnalogBaseY() * H);
        float r = AnalogRadius() * H;
        float v = g_analog_value.load(std::memory_order_relaxed);
        float vy = g_analog_y.load(std::memory_order_relaxed);
        int oa = int(255 * SpotOf(controls::kSpotAnalog).o);
        if (uint64_t base = PonyImage(controls::kSpotAnalog, false))
            dl->AddImage(ImTextureID(base), ImVec2(c.x - r, c.y - r),
                         ImVec2(c.x + r, c.y + r), ImVec2(0, 0), ImVec2(1, 1),
                         IM_COL32(255, 255, 255, oa));
        else
            dl->AddCircleFilled(c, r, IM_COL32(12, 12, 16, oa * 120 / 255), 48);
        dl->AddCircle(c, r, AccentCol(accent.ring, oa * 190 / 255), 48, 2.5f);
        if (editing && controls::LayoutSelected() == controls::kSpotAnalog)
            dl->AddCircle(c, r + 6, AccentCol(accent.selection, 255), 48, 3.5f);
        dl->AddLine(ImVec2(c.x - r * 0.8f, c.y), ImVec2(c.x + r * 0.8f, c.y),
                    AccentCol(accent.cross, pony ? 170 : 90), 2.0f);
        dl->AddLine(ImVec2(c.x, c.y - r * 0.8f), ImVec2(c.x, c.y + r * 0.8f),
                    AccentCol(accent.cross, pony ? 170 : 90), 2.0f);
        ImVec2 knob(c.x + v * r * 0.8f, c.y + vy * r * 0.8f);
        if (game::skin::Pony(game::Opt().touch_skin) && ui::UiImage("analog-knob")) {
            float kr = r * 0.38f;
            dl->AddImage(ImTextureID(ui::UiImage("analog-knob")),
                         ImVec2(knob.x - kr, knob.y - kr), ImVec2(knob.x + kr, knob.y + kr),
                         ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, oa));
        } else
            dl->AddCircleFilled(knob, r * 0.38f, AccentCol(accent.fill, 220), 40);
        dl->AddCircle(knob, r * 0.38f, AccentCol(accent.bright, 255), 40, 2.5f);
        const char* s = "ANALOG";
        ImVec2 ts = ImGui::CalcTextSize(s);
        dl->AddText(ImVec2(c.x - ts.x * 0.5f, c.y + r + 4),
                    IM_COL32(255, 255, 255, 240), s);
    }
    if (editing || game::Opt().gyro_assist) {
        // tilt indicator at its editor spot: marker rides the value
        float gs = SpotOf(controls::kSpotGyro).s;
        float bw = H * 0.34f * gs, bh = H * 0.035f * gs;
        ImVec2 gc(BX(controls::kSpotGyro) * W, BY(controls::kSpotGyro) * H);
        ImVec2 p0(gc.x - bw * 0.5f, gc.y - bh * 0.5f);
        if (editing && controls::LayoutSelected() == controls::kSpotGyro)
            dl->AddRect(ImVec2(p0.x - 6, p0.y - 6),
                        ImVec2(p0.x + bw + 6, p0.y + bh + 6),
                        AccentCol(accent.selection, 255), bh * 0.5f, 0, 3.5f);
        float v = g_gyro_value.load(std::memory_order_relaxed);
        if (uint64_t bar = PonyImage(controls::kSpotGyro, false))
            dl->AddImage(ImTextureID(bar), ImVec2(p0.x, gc.y - bw * 0.125f),
                         ImVec2(p0.x + bw, gc.y + bw * 0.125f), ImVec2(0, 0), ImVec2(1, 1),
                         IM_COL32(255, 255, 255, 255));
        dl->AddRectFilled(p0, ImVec2(p0.x + bw, p0.y + bh),
                          IM_COL32(12, 12, 16, 160), bh * 0.5f);
        dl->AddRect(p0, ImVec2(p0.x + bw, p0.y + bh),
                    AccentCol(accent.ring, 200), bh * 0.5f, 0, 2.0f);
        float mx = p0.x + bw * (0.5f + v * 0.46f);
        dl->AddCircleFilled(ImVec2(mx, p0.y + bh * 0.5f), bh * 0.42f,
                            pony ? AccentCol(accent.fill, 255)
                                 : IM_COL32(255, 255, 255, 255));
        if (pony)
            dl->AddCircle(ImVec2(mx, p0.y + bh * 0.5f), bh * 0.42f,
                          AccentCol(accent.bright, 255), 0, 2.0f);
        const char* s = "GYRO";
        ImVec2 ts = ImGui::CalcTextSize(s);
        dl->AddText(ImVec2(p0.x + (bw - ts.x) * 0.5f, p0.y - ts.y - 2),
                    IM_COL32(255, 255, 255, 220), s);
    }
}

void ResetTouchState() {
    ClearAll();
    ClearEditorFingers();
}
bool GyroRaw(float out[3], float& axis) { return ReadSensor(out, axis); }

}  // namespace touch
