#pragma once
#include <cstdint>

// Touch button skins (panel Kontrol): 0 Bawaan (the vector overlay),
// 1 Pony (contributor artwork, assets/skin/pony). The skin only
// changes the picture; layout, size and touch areas never move.
// Spot order is controls::kSpotDefs. Per Connor 2026-12-23 the
// D-pad and up/down arrows are swapped against the file names:
// MENU KIRI draws tombol-dpad-kanan, MENU KANAN tombol-dpad-kiri,
// CONDONG tombol-wheelie, WHEELIE tombol-condong.
namespace game::skin {

inline constexpr uint32_t kBawaan = 0, kPony = 1;

// registry key per spot (native/vulkan.cpp loads skin/pony/<key>.png
// and <key>_tekan.png where the contributor shipped a pressed one)
inline constexpr const char* kPonyKey[17] = {
    "tombol-kiri",       // KIRI
    "tombol-kanan",      // KANAN
    "tombol-gas",        // GAS
    "tombol-rem",        // REM
    "tombol-serang",     // SERANG
    "tombol-skid",       // SKID (rear brake)
    "tombol-slide",      // SLIDE (PowerDown)
    "tombol-boost",      // BOOST
    "tombol-trik",       // TRIK
    "tombol-wheelie",    // CONDONG (swapped, Connor 2026-12-23)
    "tombol-condong",    // WHEELIE (swapped)
    "tombol-dpad-kanan", // MENU KIRI (swapped)
    "tombol-dpad-kiri",  // MENU KANAN (swapped)
    "tombol-kamera",     // KAMERA (camera only, no BACK text)
    "tombol-pause",      // PAUSE (artwork already says PAUSE/START)
    "analog-alas",       // ANALOG base; knob is analog-knob
    "tombol-gyro",       // GYRO bar
};

inline constexpr bool Pony(uint32_t touch_skin) { return touch_skin == kPony; }

// Accents for the drawn parts around the buttons (analog knob/cross,
// gyro bar, editor selection, Auto Gas). Bawaan keeps racing red;
// Pony matches its white/grey outline artwork (Connor 2026-12-23).
struct Rgb { uint8_t r, g, b; };
struct Accent { Rgb bright, ring, fill, cross, selection; };
inline constexpr Accent AccentFor(uint32_t touch_skin) {
    return Pony(touch_skin)
        ? Accent{{255, 255, 255}, {220, 220, 226}, {92, 92, 100},
                 {220, 220, 226}, {255, 255, 255}}
        : Accent{{255, 90, 90}, {227, 30, 36}, {160, 18, 22},
                 {255, 255, 255}, {255, 255, 255}};
}

}  // namespace game::skin
