#pragma once
#include <atomic>
// Loading-screen squares: the guest draws only the loading card and
// text, never the segmented white squares of the original, so our
// overlay animates them.
//
// Proven guest state (default.xbe disasm, 2026-12-15): the loading
// card draw is guest 0xE1860, called only from 0xE1A70, which builds
// the LoadingScreens\<track> / generic_load path, loads the card
// texture and calls 0xE1860; it draws the card and presents 3 frames
// through the present wrapper 0x7AC80, then returns and the load
// runs with that frame held. src/game/hooks.cpp wraps 0xE1860 and
// raises the depth below for the whole call, so the Swap hook in
// d3d8.cpp can tell the card's own presents from real frames.
//
// The old trigger, guest flag 0x296F58, cannot work at Swap: it is a
// generic splash/present gate (25 absolute refs in .text, every one
// a write), and 0x7AC80 clears it before calling D3D Swap
// (0x1CC2F0) and sets it again after, so it reads 0 at every Swap
// reached through the wrapper -- hence zero "loading: squares" log
// lines and no squares in 0.1.25. 0xE1860 does set it on entry and
// clear it on exit, but the wrapper's clear lands first.
//
// Latch: a present inside 0xE1860 turns the squares on; they stay up
// through the load (the guest presents nothing while it loads) until
// the load ends. The end is the guest entering 0xE1860 AGAIN to draw
// the same card with "Press A to Continue" (0.1.64 log: card enter
// 41.207, squares on present 1188, card re-enter 43.590, squares
// still up over the prompt until the race frame at 53.558). The
// loading card's own presents cluster within ~100 ms; a card present
// after a long present silence while the squares are up is therefore
// the prompt card, not loading -- it turns the squares off and they
// stay suppressed until a real frame (draws outside the card) ends
// the prompt phase, so the next load can light them again. Three
// consecutive empty presents outside the card also turn them off.
namespace game {
inline int& LoadingEmptyPresents() { static int n = 0; return n; }
inline long long& LoadingLastCardMs() { static long long t = -1; return t; }
inline bool& LoadingPromptPhase() { static bool p = false; return p; }
inline bool LoadingLatch(bool prev, bool guest_loading, int draws, long long now_ms) {
    if (guest_loading) {
        LoadingEmptyPresents() = 0;
        bool prompt = prev && LoadingLastCardMs() >= 0 &&
                      now_ms - LoadingLastCardMs() > 600;
        LoadingLastCardMs() = now_ms;
        if (prompt) LoadingPromptPhase() = true;
        return !LoadingPromptPhase();
    }
    if (draws > 0) {
        LoadingEmptyPresents() = 0;
        LoadingPromptPhase() = false;
        LoadingLastCardMs() = -1;
        return false;
    }
    if (!prev) return false;
    return ++LoadingEmptyPresents() < 3;
}
inline std::atomic<bool>& LoadingFlag() { static std::atomic<bool> f{false}; return f; }
inline void SetLoading(bool on) { LoadingFlag() = on; }
inline bool LoadingActive() { return LoadingFlag(); }
// depth of guest 0xE1860 (draw loading card) on the guest thread;
// its presents run inside, so Swap reads this instead of the flag
inline std::atomic<int>& LoadingDepth() { static std::atomic<int> d{0}; return d; }
inline void LoadingEnter() { LoadingDepth()++; }
inline void LoadingExit() { LoadingDepth()--; }
inline bool LoadingInside() { return LoadingDepth() > 0; }
}
