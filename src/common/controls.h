#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

// The player's control profile: which physical gamepad control drives each game
// function, and where the touch controls sit, how big they are and how opaque.
// One profile is the port's single source for both (native/input.cpp reads the
// gamepad bindings, native/touch.cpp reads the touch layout, the panel's
// Controls tab edits them). It persists as one string in the settings file
// (game_info.cpp's load/save hooks).
namespace controls {

// the game actions, in Pad order: 0..7 are Pad::buttons bits, 8..15 are Pad::analog
// slots, 16..19 are the steer/lean directions a player may also put on gamepad
// buttons (the left stick always steers too), 20..23 are unused camera slots kept
// so the saved format stays stable. Speed Kings' functions: GAS = kA, SERANG = kB,
// REM = kX, REBAH = kY, BOOST = kWhite, TRIK = kLT, SLIDE = kRT, KAMERA = kBack,
// PAUSE = kStart, CONDONG/WHEELIE = kDUp/kDDown, menu left/right = kDLeft/kDRight.
enum Action : int {
    kDUp = 0, kDDown, kDLeft, kDRight, kStart, kBack, kL3, kR3,
    kA, kB, kX, kY, kBlack, kWhite, kLT, kRT,
    kStickLeft, kStickRight, kStickUp, kStickDown,
    kCamLeft, kCamRight, kCamUp, kCamDown,
    kActionCount
};

// a gamepad source: an SDL_GamepadButton value (0..25), or one of these for the triggers
inline constexpr int kPadNone = -1, kPadTrigL = 90, kPadTrigR = 91;
inline constexpr int kPadButtonMax = 25;  // SDL_GAMEPAD_BUTTON_MISC6
// a keyboard source: an SDL_Scancode value; a mouse source: an SDL_BUTTON_* value
inline constexpr int kKeyNone = -1, kMouseNone = -1;

inline bool PadSourceValid(int s) {
    return s == kPadNone || (0 <= s && s <= kPadButtonMax) || s == kPadTrigL || s == kPadTrigR;
}

// one touch control's place: centre as fractions of the screen (x of width,
// y of height), size as a scale on its usual radius, opacity as a fraction.
// Index order is native/touch.cpp's button order.
struct Spot {
    float x = 0, y = 0, s = 1;
    float o = 1;
};

// the touch controls' identity and default geometry (x of width, y/r of
// height), in native/touch.cpp's order - the single source the overlay, the
// layout editor and the defaults all read
struct SpotDef {
    const char* label_id;
    const char* label_en;
    float x, y, r;
};
inline constexpr int kSpotCount = 17;
inline constexpr int kSpotAnalog = 15, kSpotGyro = 16;  // not buttons: stick + gyro bar
inline constexpr SpotDef kSpotDefs[kSpotCount] = {
    // default layout (Connor 2026-12-21): exact left/right mirror.
    // Bottom pairs KIRI<->GAS and KANAN<->REM share y and radius;
    // ANALOG sits exactly midway between KIRI and KANAN (equal gaps
    // both sides, mirroring the REM/GAS midpoint). Upper buttons sit
    // in the editor arrangement, all one size, paired across the
    // centre, editor-screenshot arrangement: CONDONG<->BOOST top,
    // MENU KIRI/KANAN<->SLIDE/REBAH (SLIDE right of REBAH), and
    // WHEELIE+KAMERA<->SERANG+TRIK on one row (KAMERA right of
    // WHEELIE below the D-pad, TRIK left of SERANG below REBAH).
    // PAUSE/GYRO dead centre. KAMERA a touch smaller than the
    // other upper buttons (Connor 2026-12-21).
    {"KIRI",    "LEFT",    0.082f, 0.845f, 0.140f},
    {"KANAN",   "RIGHT",   0.240f, 0.845f, 0.140f},
    {"GAS",     "GAS",     0.918f, 0.845f, 0.140f},
    {"REM",     "BRAKE",   0.760f, 0.845f, 0.140f},
    {"SERANG",  "ATTACK",  0.908f, 0.580f, 0.062f},
    {"SLIDE",   "SLIDE",   0.960f, 0.440f, 0.062f},
    {"REBAH",   "DUCK",    0.856f, 0.440f, 0.062f},
    {"BOOST",   "BOOST",   0.908f, 0.300f, 0.062f},
    {"TRIK",    "TRICK",   0.804f, 0.580f, 0.062f},
    {"CONDONG", "LEAN FWD", 0.092f, 0.300f, 0.062f},
    {"WHEELIE", "WHEELIE", 0.092f, 0.580f, 0.062f},
    {"MENU KIRI",  "MENU LEFT",  0.040f, 0.440f, 0.062f},
    {"MENU KANAN", "MENU RIGHT", 0.144f, 0.440f, 0.062f},
    {"KAMERA",  "CAMERA",  0.196f, 0.580f, 0.052f},  // a touch smaller (Connor 0.1.69)
    {"PAUSE",   "PAUSE",   0.500f, 0.880f, 0.042f},
    {"ANALOG",  "ANALOG",  0.161f, 0.845f, 0.140f},
    {"GYRO",    "GYRO",    0.500f, 0.955f, 0.100f},
};

struct Profile {
    int8_t pad[kActionCount] = {};    // per action, a gamepad source (kPadNone off)
    int16_t key[kActionCount] = {};   // per action, a scancode (kKeyNone off)
    int8_t mouse[16] = {};            // per pad action (0..15), a mouse button
    Spot spot[kSpotCount] = {};
    // feel settings carried in the saved string; at runtime the live values are
    // game::Options' and these stay at their defaults
    uint16_t pad_sens = 100, touch_cam_sens = 100;
    bool dynamic_stick = true, invert_stick_y = false, invert_camera_x = false, invert_camera_y = false;
};

// the defaults are exactly the port's original fixed behaviour
inline Profile DefaultProfile() {
    Profile p;
    // gamepad: D-pad, Start, Back, stick clicks; face buttons south/east/west/north,
    // black on the right shoulder, white on the left, the triggers on their axes;
    // steer/lean directions unbound (the left stick does them)
    const int8_t pad[kActionCount] = {11, 12, 13, 14, 6, 4, 7, 8, 0, 1, 2, 3, 10, 9,
                                      kPadTrigL, kPadTrigR, -1, -1, -1, -1, -1, -1, -1, -1};
    std::memcpy(p.pad, pad, sizeof(pad));
    // keyboard: arrows, Enter, Backspace; Space F R T E Q, Shift and Ctrl the
    // triggers; WASD steer/lean (SDL scancodes)
    const int16_t key[kActionCount] = {82, 81, 80, 79, 40, 42, -1, -1, 44, 9, 21, 23, 8, 20,
                                       225, 224, 4, 7, 26, 22, -1, -1, -1, -1};
    std::memcpy(p.key, key, sizeof(key));
    for (int8_t& m : p.mouse) m = kMouseNone;
    p.mouse[kA] = 1;  // the left mouse button is GAS
    p.mouse[kB] = 3;  // the right one SERANG
    for (int i = 0; i < kSpotCount; i++)
        p.spot[i] = {kSpotDefs[i].x, kSpotDefs[i].y, 1.0f, 1.0f};
    return p;
}

inline Profile& Prof() {
    static Profile p = DefaultProfile();
    return p;
}

// bind a gamepad source to an action. A source another action already owns
// swaps with this action's old source, so one physical button never drives
// two functions and no function silently loses its button to a duplicate.
// Binding kPadNone just unbinds.
inline void BindPad(Profile& p, int action, int source) {
    if (action < 0 || action >= kActionCount || !PadSourceValid(source)) return;
    if (source != kPadNone)
        for (int a = 0; a < kActionCount; a++)
            if (a != action && p.pad[a] == source) p.pad[a] = p.pad[action];
    p.pad[action] = int8_t(source);
}

inline void ResetPad(Profile& p) {
    Profile d = DefaultProfile();
    std::memcpy(p.pad, d.pad, sizeof(p.pad));
}

inline void ResetSpots(Profile& p) {
    for (int i = 0; i < kSpotCount; i++)
        p.spot[i] = {kSpotDefs[i].x, kSpotDefs[i].y, 1.0f, 1.0f};
}

inline void ResetSpot(Profile& p, int i) {
    if (i < 0 || i >= kSpotCount) return;
    p.spot[i] = {kSpotDefs[i].x, kSpotDefs[i].y, 1.0f, 1.0f};
}

// Migration 4 (0.1.69): saved PAUSE/GYRO spots sat a hair off
// centre and KAMERA had been pinched well past the other upper
// buttons. Snap near-centre PAUSE/GYRO exactly to 0.5 and bring
// an enlarged KAMERA back to scale 1 (its new, smaller default
// radius then applies). A spot deliberately parked far from the
// centre, or a KAMERA already at/below scale 1, stands; the
// editor can move/resize everything again afterwards.
inline void CentrePauseGyroShrinkKamera(Profile& p) {
    for (int i : {14, kSpotGyro})
        if (std::abs(p.spot[i].x - 0.5f) <= 0.03f) p.spot[i].x = 0.5f;
    if (p.spot[13].s > 1.0f) p.spot[13].s = 1.0f;
}

// keep an edited spot on screen and inside the editor's size/opacity range
inline void ClampSpot(Spot& s) {
    s.x = std::clamp(s.x, 0.02f, 0.98f);
    s.y = std::clamp(s.y, 0.03f, 0.97f);
    s.s = std::clamp(s.s, 0.5f, 2.0f);
    s.o = std::clamp(s.o, 0.1f, 1.0f);
}

// the panel's binding capture and the touch layout editor (runtime only)
inline int& CaptureAction() { static int a = -1; return a; }  // an Action, or -1
inline int& CaptureKind() { static int k = 0; return k; }     // 0 gamepad, 1 keyboard/mouse
inline bool& LayoutEdit() { static bool e = false; return e; }
inline int& LayoutSelected() { static int s = 2; return s; }  // a spot index (GAS first)



// ---- the saved string: a small binary blob, base64'd, with a checksum byte ----

namespace detail {
inline void Put16(std::string& b, uint16_t v) {
    b += char(v & 0xFF);
    b += char((v >> 8) & 0xFF);
}
inline uint16_t Get16(const std::string& b, size_t& i) {
    uint16_t v = uint8_t(b[i]) | (uint16_t(uint8_t(b[i + 1])) << 8);
    i += 2;
    return v;
}
inline const char* kB64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
inline std::string B64Encode(const std::string& in) {
    std::string out;
    for (size_t i = 0; i < in.size(); i += 3) {
        uint32_t v = uint32_t(uint8_t(in[i])) << 16;
        int n = 1;
        if (i + 1 < in.size()) { v |= uint32_t(uint8_t(in[i + 1])) << 8; n = 2; }
        if (i + 2 < in.size()) { v |= uint8_t(in[i + 2]); n = 3; }
        out += kB64[(v >> 18) & 63];
        out += kB64[(v >> 12) & 63];
        out += n > 1 ? kB64[(v >> 6) & 63] : '=';
        out += n > 2 ? kB64[v & 63] : '=';
    }
    return out;
}
inline bool B64Decode(const std::string& in, std::string& out) {
    static int8_t table[256];
    static bool built = [] {
        std::memset(table, -1, sizeof(table));
        for (int i = 0; i < 64; i++) table[uint8_t(kB64[i])] = int8_t(i);
        return true;
    }();
    (void)built;
    uint32_t v = 0;
    int bits = 0;
    for (char c : in) {
        if (c == '=') break;
        int8_t d = table[uint8_t(c)];
        if (d < 0) return false;
        v = (v << 6) | uint32_t(d);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out += char((v >> bits) & 0xFF);
        }
    }
    return true;
}
}  // namespace detail

inline std::string ToCode(const Profile& p) {
    std::string b;
    b += "THPC";
    b += char(3);  // version (3 adds ANALOG + GYRO spots; 2 added opacity)
    for (int i = 0; i < kActionCount; i++) b += char(p.pad[i]);
    for (int i = 0; i < kActionCount; i++) detail::Put16(b, uint16_t(p.key[i]));
    for (int i = 0; i < 16; i++) b += char(p.mouse[i]);
    for (const Spot& s : p.spot) {
        detail::Put16(b, uint16_t(s.x * 1000.0f + 0.5f));
        detail::Put16(b, uint16_t(s.y * 1000.0f + 0.5f));
        detail::Put16(b, uint16_t(s.s * 100.0f + 0.5f));
    }
    detail::Put16(b, p.pad_sens);
    detail::Put16(b, p.touch_cam_sens);
    uint8_t flags = (p.dynamic_stick ? 1 : 0) | (p.invert_stick_y ? 2 : 0) | (p.invert_camera_x ? 4 : 0) |
                    (p.invert_camera_y ? 8 : 0);
    b += char(flags);
    for (const Spot& s : p.spot)
        b += char(uint8_t(std::clamp(int(s.o * 100.0f + 0.5f), 10, 100)));
    uint8_t sum = 0x5A;
    for (char c : b) sum = uint8_t(sum * 31 + uint8_t(c));
    b += char(sum);
    return "SK-" + detail::B64Encode(b);
}

// false: not a code of ours, or a damaged one - the profile is left untouched
inline bool FromCode(const std::string& code, Profile& p) {
    std::string s = code;
    // tolerate pasted whitespace and a missing prefix
    std::string clean;
    for (char c : s)
        if (c != ' ' && c != '\n' && c != '\r' && c != '\t') clean += c;
    if (clean.rfind("SK-", 0) == 0) clean = clean.substr(3);
    else if (clean.rfind("THPS4-", 0) == 0) clean = clean.substr(6);
    std::string b;
    if (!detail::B64Decode(clean, b)) return false;
    // v1: 15 spots, no opacity; v2: 15 spots + opacity; v3: 17 spots + opacity
    const int ver = b.size() > 4 ? uint8_t(b[4]) : 0;
    const int nspots = ver == 3 ? kSpotCount : 15;
    const bool v2 = ver >= 2;
    if (ver < 1 || ver > 3) return false;
    if (b.size() != size_t(5 + 24 + 48 + 16 + nspots * 6 + 5 + (v2 ? nspots : 0) + 1))
        return false;
    uint8_t sum = 0x5A;
    for (size_t i = 0; i + 1 < b.size(); i++) sum = uint8_t(sum * 31 + uint8_t(b[i]));
    if (sum != uint8_t(b.back())) return false;
    if (b.compare(0, 4, "THPC") != 0) return false;
    Profile t = DefaultProfile();
    size_t i = 5;
    for (int a = 0; a < kActionCount; a++) {
        int8_t v = int8_t(b[i++]);
        if (!PadSourceValid(v)) return false;
        t.pad[a] = v;
    }
    for (int a = 0; a < kActionCount; a++) {
        int16_t v = int16_t(detail::Get16(b, i));
        if (v != kKeyNone && !(0 <= v && v < 512)) return false;
        t.key[a] = v;
    }
    for (int a = 0; a < 16; a++) {
        int8_t v = int8_t(b[i++]);
        if (v != kMouseNone && !(1 <= v && v <= 5)) return false;
        t.mouse[a] = v;
    }
    for (int si = 0; si < nspots; si++) {
        Spot& sp = t.spot[si];
        uint16_t x = detail::Get16(b, i), y = detail::Get16(b, i), sc = detail::Get16(b, i);
        if (x > 1000 || y > 1000 || sc < 40 || sc > 250) return false;
        sp = {x / 1000.0f, y / 1000.0f, sc / 100.0f};
    }
    t.pad_sens = detail::Get16(b, i);
    t.touch_cam_sens = detail::Get16(b, i);
    if (t.pad_sens < 25 || t.pad_sens > 300 || t.touch_cam_sens < 25 || t.touch_cam_sens > 300) return false;
    uint8_t flags = uint8_t(b[i]);
    t.dynamic_stick = flags & 1;
    t.invert_stick_y = flags & 2;
    t.invert_camera_x = flags & 4;
    t.invert_camera_y = flags & 8;
    if (v2) {
        i++;  // the flags byte was only peeked above
        for (int si = 0; si < nspots; si++) {
            Spot& sp = t.spot[si];
            uint8_t o = uint8_t(b[i++]);
            if (o < 10 || o > 100) return false;
            sp.o = o / 100.0f;
        }
    }
    p = t;
    return true;
}

}  // namespace controls

// implemented in native/input.cpp, where the pads live: whether any gamepad is
// plugged in, and the capture poll - true once the player presses a button or
// pulls a trigger while the panel is listening (it arms only after every
// control is released, so a button held from before never binds itself)
namespace input {
bool PadConnected();
bool PollPadCapture(int& source);
// panel Kontrol status/test: first pad's name ("" if none), how many
// pads, the source currently held (kPadNone if none, for button test)
const char* PadName();
int PadCount();
int PadHeldSource();
void PadTestRumble();
}  // namespace input
