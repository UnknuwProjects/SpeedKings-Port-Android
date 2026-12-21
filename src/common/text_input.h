#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <queue>
struct X86Context;
// Phone-keyboard bridge for the game's Input Name screen.
//
// Evidence (disasm, 2026-12-15): the name screen update/draw is guest
// sub_001269F0(obj); edit buffer obj+0x123950+player*12, length
// obj+0x123948, max 10 chars, cursor col obj+0x122594 / row
// obj+0x122598 (row 4: abc/SPC/Del/End). src/game/hooks.cpp wraps that
// function: while it runs each frame the screen is up, so Active()
// (which drives SDL_StartTextInput in native/ui.cpp) holds the phone
// keyboard open and expires ~300 ms after the last call, closing it
// when the player leaves the screen. Typed characters queue here from
// the SDL event thread; the hook pumps them into the guest buffer with
// the guest's own append/delete semantics before the original runs.
// Return moves the grid cursor onto End and requests a synthetic A
// press (native/input.cpp), so the guest's own End branch copies the
// name to the profile and runs its cheat-name checker ("borkbork"
// typed in lower case works without the abc toggle).
namespace game {
namespace text {
inline std::mutex& Lock() {
    static std::mutex m;
    return m;
}
inline std::queue<uint32_t>& Queue() {
    static std::queue<uint32_t> q;
    return q;
}
inline std::atomic<int64_t>& LastSeenMs() {
    static std::atomic<int64_t> t{0};
    return t;
}
inline std::atomic<int64_t>& SyntheticAUntilMs() {
    static std::atomic<int64_t> t{0};
    return t;
}
// The phone keyboard is MANUAL (Connor 0.1.19: it rose by itself and
// the overlay vanished): Active() only says the name screen is up;
// KeyboardUp is flipped by the KEYBOARD button on that screen and
// cleared on every exit path (Enter commit, manual close, leaving).
inline std::atomic<bool>& KeyboardUpFlag() {
    static std::atomic<bool> b{false};
    return b;
}
inline bool KeyboardUp() { return KeyboardUpFlag(); }
inline void SetKeyboardUp(bool up) { KeyboardUpFlag() = up; }
inline bool ToggleKeyboard() {
    bool up = !KeyboardUpFlag();
    KeyboardUpFlag() = up;
    return up;
}
inline int64_t NowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
inline void SetOpen(uint32_t) { LastSeenMs() = NowMs(); }
inline void SetClosed() { LastSeenMs() = 0; }
inline bool Active() {
    int64_t t = LastSeenMs();
    return t != 0 && NowMs() - t < 300;
}
inline void NoteLiveScript(uint32_t) {}
inline void Push(uint32_t cp) {
    std::lock_guard lock(Lock());
    if (Queue().size() < 64) Queue().push(cp);
}
// Drain queued codepoints; returns count written to out.
inline int Drain(uint32_t* out, int max) {
    std::lock_guard lock(Lock());
    int n = 0;
    while (n < max && !Queue().empty()) {
        out[n++] = Queue().front();
        Queue().pop();
    }
    return n;
}
inline void RequestSyntheticA(int ms) { SyntheticAUntilMs() = NowMs() + ms; }
// Pulsed, not held: the guest End branch needs an A edge past its
// debounce ([obj+0x122588]==1), and a single 180 ms hold in 0.1.19
// never committed (name reverted to Player 1). 120 ms on / 80 ms off
// for the request window gives several clean edges; the hook re-parks
// the cursor on End every frame meanwhile.
inline bool SyntheticA() {
    int64_t until = SyntheticAUntilMs();
    int64_t now = NowMs();
    return now < until && (now % 200) < 120;
}
inline bool CommitPending() { return NowMs() < SyntheticAUntilMs(); }
}  // namespace text
inline void TextInputFrame(X86Context&) {}
inline bool SpawnScriptOnLive(X86Context&, uint32_t) { return false; }
}  // namespace game
