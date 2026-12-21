// Speed Kings host overrides, each with disasm evidence.
//
// Input Name keyboard: guest sub_001269F0(obj) updates/draws the name
// screen (called from state handler 0x129e12). Edit buffer
// obj+0x123950+player*12, length obj+0x123948, max 10; guest append at
// 0x1276fc (len<10), delete at 0x127581 (len--, NUL), End branch at
// 0x1275c8 copies to the profile and runs the cheat-name checker.
// Cursor col obj+0x122594, row obj+0x122598; row 4 col 7-9 = End.
// Player index = frontend state (obj+0x12234c) - 0x33.
// The wrapper marks text entry open (phone keyboard up), pumps typed
// characters into the buffer with the guest's own semantics, then runs
// the original. Return parks the cursor on End and requests a
// synthetic A press so the guest's End branch does the commit.
#include <cstdint>
#include <cstring>

#include "common/loading.h"
#include "common/text_input.h"
#include "core/log.h"
#include "cpu/x86_ops.h"

extern "C" void __imp__sub_001269F0(X86Context& ctx, uint8_t* base);
extern "C" void __imp__sub_000E1860(X86Context& ctx, uint8_t* base);

// Loading card: guest 0xE1860 draws the LoadingScreens card and
// presents 3 frames through wrapper 0x7AC80, then returns and the
// load runs with the frame held. Only caller is 0xE1A70, which
// builds the LoadingScreens\<track> / generic_load path and loads
// the card texture first. The wrapper marks the call so the Swap
// hook can latch the overlay squares on for the card's presents
// and keep them up until the first real frame (common/loading.h).
// The guest flag 0x296F58 cannot serve: 0x7AC80 clears it before
// D3D Swap, so it is 0 at every Swap.
extern "C" void sub_000E1860(X86Context& ctx, uint8_t* base) {
    game::LoadingEnter();
    LOGI("loading: card enter (guest 0xE1860)");
    __imp__sub_000E1860(ctx, base);
    game::LoadingExit();
}

namespace {
uint32_t R32(uint8_t* base, uint32_t va) {
    uint32_t v;
    std::memcpy(&v, base + va, 4);
    return v;
}
void W32(uint8_t* base, uint32_t va, uint32_t v) { std::memcpy(base + va, &v, 4); }
bool Sane(uint32_t va) { return va >= 0x10000 && va < 0x4000000; }  // guest RAM
}  // namespace

extern "C" void sub_001269F0(X86Context& ctx, uint8_t* base) {
    uint32_t obj = R32(base, ctx.esp + 4);  // arg1, ebp in the original
    if (Sane(obj) && Sane(obj + 0x123960)) {
        game::text::SetOpen(obj);
        uint32_t cps[32];
        int n = game::text::Drain(cps, 32);
        if (n > 0) {
            uint32_t state = R32(base, obj + 0x12234c);
            uint32_t player = (state >= 0x33 && state <= 0x36) ? state - 0x33 : 0;
            uint32_t buf = obj + 0x123950 + player * 12;
            uint32_t len = R32(base, obj + 0x123948);
            if (len > 10) len = 10;
            for (int i = 0; i < n; i++) {
                uint32_t cp = cps[i];
                if (cp == '\b') {
                    if (len > 0) base[buf + --len] = 0;
                } else if (cp == '\r') {
                    W32(base, obj + 0x122594, 8);  // cursor onto End
                    W32(base, obj + 0x122598, 4);
                    game::text::RequestSyntheticA(2000);
                    game::text::SetKeyboardUp(false);
                    char nm[13] = {};
                    std::memcpy(nm, base + buf, len < 12 ? len : 12);
                    LOGI("text: name commit via keyboard '%s' (len %u)", nm, len);
                } else if (cp >= 0x20 && cp <= 0xFF && len < 10) {
                    base[buf + len++] = uint8_t(cp);
                    base[buf + len] = 0;
                }
            }
            W32(base, obj + 0x123948, len);
        }
        if (game::text::CommitPending()) {  // keep End parked until it lands
            W32(base, obj + 0x122594, 8);
            W32(base, obj + 0x122598, 4);
        }
    }
    __imp__sub_001269F0(ctx, base);
}
