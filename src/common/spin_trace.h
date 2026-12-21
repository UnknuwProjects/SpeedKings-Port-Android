#pragma once
#include <cstdio>
namespace game {
// No guest script trail in this port yet; the watchdog prints this when
// the guest stalls, so say so instead of inventing a trail.
inline void SpinDump(char* out, int cap) {
    if (out && cap > 0) std::snprintf(out, size_t(cap), "no guest trail (boot test build)");
}
}  // namespace game
