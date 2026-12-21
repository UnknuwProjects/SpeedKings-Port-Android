#pragma once
#include <cstdint>

// The guest's press-A wait loop calls XInputSetState every spin
// iteration with the same motor values. Taking the input mutex for
// each one starves the panel UI, which reads pad state through the
// same mutex (0.1.63 freeze: watchdog sampled the guest in
// mutex_unlock under XInputSetState, panel Kontrol unresponsive).
// Identical repeats are dropped before any lock; a changed value, a
// different assignment, or an explicit reset always passes.
namespace game {

struct RumbleGate {
    uint32_t last[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};

    // true when this call must reach the pad
    bool Pass(int port, uint16_t left, uint16_t right, uint32_t assignment) {
        if (port < 0 || port >= 4) return true;
        uint32_t key = (uint32_t(left) << 16) | right;
        key ^= assignment * 0x9E3779B1u;
        if (last[port] == key) return false;
        last[port] = key;
        return true;
    }
    void Reset() {
        for (uint32_t& v : last) v = 0xFFFFFFFFu;
    }
};

}  // namespace game
