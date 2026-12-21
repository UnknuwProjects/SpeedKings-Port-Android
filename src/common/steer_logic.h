#pragma once
#include <algorithm>
#include <cmath>

// Steer variants (Connor 2026-12-21): Tombol (the KIRI/KANAN buttons,
// full deflection) and Analog (a touch stick dragged sideways) are the
// primary steer. Gyro is NOT a variant: it is a separate assist that
// adds phone tilt on top of the primary steer, scaled by its strength.
namespace game::steer {

inline constexpr int kButtons = 0, kAnalog = 1;

// deadzone + rescale so the usable range still reaches full lock
inline float Shape(float v, float deadzone) {
    v = std::clamp(v, -1.0f, 1.0f);
    float a = std::abs(v);
    if (a <= deadzone) return 0.0f;
    float s = (a - deadzone) / std::max(0.01f, 1.0f - deadzone);
    return std::copysign(std::min(s, 1.0f), v);
}

// analog stick: finger x offset from the base centre, in base radii
inline float Analog(float dx_radii, float deadzone) {
    return Shape(dx_radii, deadzone);
}

// gyro roll axis, the racing-game way: steering is rolling the phone
// left/right in the plane of the screen like a wheel, never pitching
// it up/down. SDL sensor data is raw device axes (portrait frame:
// x right, y up, z out), so in landscape the screen-horizontal axis
// is device y; device x is screen-vertical and only moves when the
// phone pitches forward/back (the old FPS-shooter bug). Roll angle
// from the gravity vector, atan2(gy, hypot(gx, gz)), keeps pitch
// from leaking into steer. Returns sin(roll) * 9.81 in m/s^2,
// positive = tilt right = steer right; the flipped landscape side
// reverses device y against the screen, so it flips the sign.
inline float RollAxis(float gx, float gy, float gz, bool flipped) {
    float y = flipped ? -gy : gy;
    float roll = std::atan2(y, std::hypot(gx, gz));
    return std::sin(roll) * 9.81f;
}

// gyro/tilt: roll-axis gravity in m/s^2 (RollAxis above), centre from
// calibration, sensitivity percent. Full lock at about 35 degrees of
// tilt at 100% (sin35 * 9.81 = 5.6 m/s^2). The 0.6-power curve lifts
// small tilts (Connor 0.1.61: direction right, not responsive enough)
// so a slight wheel roll already steers, without moving full lock.
inline float Gyro(float accel_axis, float centre, float sens_percent,
                  float deadzone) {
    float v = (accel_axis - centre) / 5.6f * (sens_percent / 100.0f);
    float shaped = Shape(v, deadzone);
    return std::copysign(std::pow(std::abs(shaped), 0.6f), shaped);
}

// gyro assist: tilt adds to the primary steer, never replaces it.
// strength 0..100 percent of the shaped tilt; result clamped to the
// stick range, so full button + same-side tilt stays full lock and
// opposite tilt eases the steer back toward centre.
inline float Assist(float primary, float gyro, float strength_percent) {
    float s = std::clamp(strength_percent, 0.0f, 100.0f) / 100.0f;
    return std::clamp(primary + gyro * s, -1.0f, 1.0f);
}

inline int16_t ToStick(float v) {
    return int16_t(std::clamp(v, -1.0f, 1.0f) * 32767.0f);
}

}  // namespace game::steer
