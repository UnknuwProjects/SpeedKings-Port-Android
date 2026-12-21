#pragma once
#include <cstdint>

// The two NOS cheats' per-rider decision, kept pure so the host
// test (speedkings/nos-host-test.cpp) drives the exact code the
// panel cheat runs (src/game/cheats.cpp ApplyNos).
//
// The meter is rider+0x3ac, a float the guest clamps to [0, 8]
// (0x10d720); boost activation (0xc472f) needs it exactly 8.0f,
// and the drain (0xbe980) subtracts 3.0/s while the boosting
// flag (rider+0x350 bit6) is set, clearing that flag in the same
// call once the meter reaches 0. So a refill written after the
// meter empties cannot stretch the boost that just ended: the
// player presses BOOST again on a full meter.
//
//   refill: fill to 8.0 when switched on / a rider appears, let
//           the guest drain it normally, fill to 8.0 again only
//           once it is empty. A partial meter is never topped up.
//   always: pin 8.0 every frame (the original NOS cheat).
// Both on: always wins, and refill re-primes when always goes
// off, so the meter then drains and refills as refill alone.
namespace game {

inline constexpr float kNosMeterFull = 8.0f;
inline constexpr uint32_t kNosMeterFullBits = 0x41000000u;  // 8.0f

enum class NosAction {
    kNone,        // leave the meter to the guest
    kFillInitial, // refill: first fill for this rider
    kFillEmpty,   // refill: the meter ran out, fill it again
    kPin,         // always: hold the meter at 8.0
};

struct NosRefillState {
    uint32_t rider = 0;  // guest rider pointer this state tracks
    bool primed = false; // the initial fill already happened
};

// One frame for one human rider. `meter` is rider+0x3ac as a
// float; a fill/pin action means write kNosMeterFullBits there.
inline NosAction NosStep(NosRefillState& state, bool refill_on, bool always_on,
                         uint32_t rider, float meter) {
    if (always_on) {
        state = NosRefillState{};  // refill re-primes after always
        return meter != kNosMeterFull ? NosAction::kPin : NosAction::kNone;
    }
    if (!refill_on || !rider) {
        state = NosRefillState{};  // switching on again fills afresh
        return NosAction::kNone;
    }
    if (!state.primed || state.rider != rider) {
        state = NosRefillState{rider, true};
        // a meter already full (or above, before the guest clamp)
        // needs no write; anything below, NaN included, fills
        return !(meter >= kNosMeterFull) ? NosAction::kFillInitial
                                          : NosAction::kNone;
    }
    // primed on this rider: drain normally, refill only at empty
    // (!(meter > 0) also catches a NaN meter)
    return !(meter > 0.0f) ? NosAction::kFillEmpty : NosAction::kNone;
}

}  // namespace game
