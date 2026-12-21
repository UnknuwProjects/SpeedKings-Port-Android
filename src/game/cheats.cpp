// UNLOCK ALL cheat: replicates the game's own built-in unlock.
//
// Evidence (disasm of the guest image, 2026-12-15): the cheat-name
// checker at 0x11c060 compares the profile name at 0x270b48 against a
// code table. The name "borkbork" calls 0x11bb70, which maximises the
// progress fields below (semantics: -1 locked/unfinished, >=0 done;
// the cheat only raises values, never lowers better ones). The name
// "BlingBling" completes all 63 respect tasks. This pin writes exactly
// those fields with exactly those values, without the profile rename
// or the bork-language side effects (0x2a0f80, bit1 of 0x2716c8).
//
//   0x270c60[27] dword = 1        license/driving tests done
//   0x270ccc[9]  dword = 5        test grades
//   0x2700ee[6]  i16   max(.,0)  Meet results
//   0x2700fa[4]  i16   max(.,0)  Grand Prix progress
//   0x270070[21] dword = 1        best-lap flags per track
//   0x2700c4[21] i16   max(.,0)  best-lap records
//   0x270104     dword max(.,999) respect maximum reached
//   0x271ed0[63] dword = 1        respect tasks (saved)
//   0x2717b8[63] dword = 1        respect tasks (session copy)
//
// While on, the fields are re-pinned every frame: loading a save
// (guest 0x143f90) overwrites them, and the pin wins regardless of
// order. Turning it off restores the snapshot taken when it was first
// switched on (persisted in settings.toml). Note the game saves the
// unlocked state to savegame.dat on its next save while the cheat is
// on; restoring is clean once the game saves again after switch-off.
#include "game/cheats.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "app/app.h"
#include "common/options.h"
#include "core/log.h"
#include "game/nos_logic.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace game {
namespace {

struct Field {
    uint32_t va;
    uint32_t count;
    bool i16;
    int32_t unlock;  // value written; i16 fields and respect use max()
    bool raise_only;
};

constexpr Field kFields[] = {
    {0x270c60, 27, false, 1, false},   {0x270ccc, 9, false, 5, true},
    {0x2700ee, 6, true, 0, true},      {0x2700fa, 4, true, 0, true},
    {0x270070, 21, false, 1, false},   {0x2700c4, 21, true, 0, true},
    {0x270104, 1, false, 999, true},   {0x271ed0, 63, false, 1, false},
    {0x2717b8, 63, false, 1, false},
};

bool GuestReady() {
    for (const Field& f : kFields)
        if (!mem::PageMapped(f.va)) return false;
    return true;
}

int32_t Read(const Field& f, uint32_t i) {
    return f.i16 ? int16_t(kernel::R16(f.va + i * 2)) : int32_t(kernel::R32(f.va + i * 4));
}

void Write(const Field& f, uint32_t i, int32_t v) {
    if (f.i16)
        kernel::W16(f.va + i * 2, uint16_t(v));
    else
        kernel::W32(f.va + i * 4, uint32_t(v));
}

std::vector<int32_t> SnapshotNow() {
    std::vector<int32_t> snap;
    for (const Field& f : kFields)
        for (uint32_t i = 0; i < f.count; i++) snap.push_back(Read(f, i));
    return snap;
}

std::string Encode(const std::vector<int32_t>& snap) {
    std::string s;
    char buf[16];
    for (size_t i = 0; i < snap.size(); i++) {
        std::snprintf(buf, sizeof(buf), i ? ",%d" : "%d", snap[i]);
        s += buf;
    }
    return s;
}

bool Decode(const std::string& s, std::vector<int32_t>& snap) {
    snap.clear();
    const char* p = s.c_str();
    while (*p) {
        char* end = nullptr;
        long v = std::strtol(p, &end, 10);
        if (end == p) return false;
        snap.push_back(int32_t(v));
        p = *end == ',' ? end + 1 : end;
    }
    size_t want = 0;
    for (const Field& f : kFields) want += f.count;
    return snap.size() == want;
}

bool g_was_on = false;
bool g_snapshot_taken = false;

}  // namespace

std::string& UnlockSnapshot() {
    static std::string s;
    return s;
}

void ApplyUnlockAll() {
    const bool on = Opt().unlock_all;
    if (!GuestReady()) return;
    if (on && !g_was_on) {
        std::vector<int32_t> snap;
        if (!Decode(UnlockSnapshot(), snap)) {
            UnlockSnapshot() = Encode(SnapshotNow());
            LOGI("cheat: unlock all on, progress snapshot taken");
        } else {
            LOGI("cheat: unlock all on, snapshot already held");
        }
        g_snapshot_taken = true;
        app::Save();  // persist the snapshot with the toggle
    }
    if (on) {
        for (const Field& f : kFields)
            for (uint32_t i = 0; i < f.count; i++) {
                int32_t cur = Read(f, i);
                int32_t want = f.raise_only && cur > f.unlock ? cur : f.unlock;
                if (cur != want) Write(f, i, want);
            }
    } else if (g_was_on && g_snapshot_taken) {
        std::vector<int32_t> snap;
        if (Decode(UnlockSnapshot(), snap)) {
            size_t at = 0;
            for (const Field& f : kFields)
                for (uint32_t i = 0; i < f.count; i++) Write(f, i, snap[at++]);
            LOGI("cheat: unlock all off, progress snapshot restored");
        }
        UnlockSnapshot().clear();
        g_snapshot_taken = false;
        app::Save();
    }
    g_was_on = on;
}

// Race cheat flags: the guest's own profile-name cheats, census of the
// checker at 0x11c060 (2026-12-16). Its code table pairs a typed name
// with a display name and an effect id; the race-relevant ones toggle
// these exact fields, and each field has a proven reader:
//   Vindaloo    -> "TimeToggle"  bit5 of 0x271e7c: the timer gate at
//                  0xbea50 returns 0 while set, so the race timer at
//                  rider+0x354 is never decremented (caller 0xc1714)
//   EggNChips   -> "FastToggle"  bit3 of 0x271e7c: forces the bike
//                  field at +0x4e4 to 0.05 instead of its 0.3..2.0
//                  clamp (0xcae78)
//   RubberTime  -> "Bouncy"      dword 0x297488: gates the extra
//                  collision response at 0xc4dad / 0x137212
//   perfection  -> "Mr Perfect"  dword 0x270c48: object init at
//                  0x132b10 seeds its fields 2.0/2.0/64.0 while set
//   Dracklier   -> "Al Gore"     dword 0x270c54: read at 0xc9ce4 in
//                  the proximity/vector update
// While a toggle is on the flag is re-pinned every frame (a profile
// reset at 0x10a180 zeroes them); switching off clears it once. A
// flag the player set by typing the name in-game is left alone while
// its panel toggle stays off.
namespace {

struct CheatFlag {
    bool Options::*opt;
    uint32_t va;
    int bit;  // -1: whole dword 0/1
    const char* name;
    bool was_on;
};

CheatFlag g_flags[] = {
    {&Options::cheat_time_stop, 0x271e7c, 5, "TimeToggle", false},
    {&Options::cheat_fast, 0x271e7c, 3, "FastToggle", false},
    {&Options::cheat_bouncy, 0x297488, -1, "Bouncy", false},
    {&Options::cheat_perfect, 0x270c48, -1, "Mr Perfect", false},
    {&Options::cheat_algore, 0x270c54, -1, "Al Gore", false},
};

void SetFlag(const CheatFlag& f, bool on) {
    uint32_t cur = kernel::R32(f.va);
    uint32_t want = f.bit >= 0
                        ? (on ? cur | (1u << f.bit) : cur & ~(1u << f.bit))
                        : (on ? 1u : 0u);
    if (cur != want) kernel::W32(f.va, want);
}

}  // namespace

// NOS, two toggles on the human riders' PowerBand meter
// (decision logic in game/nos_logic.h, census there): refill
// fills the meter, lets the guest drain it normally and fills
// it again once empty; always pins 8.0 every frame, so drain
// never empties it and activation stays ready. Rider array is
// [game+0x97108+idx*4], game = [0x297168], human count byte
// [0x270dc0], rider flags +0x350 bit0 human. AI riders are
// never touched: only the human slots, and only while bit0
// says human.
void ApplyNos() {
    static bool was_refill = false;
    static bool was_always = false;
    static NosRefillState states[4];
    const bool refill = Opt().cheat_nos_refill;
    const bool always = Opt().cheat_nos;
    if (refill && !was_refill) LOGI("cheat: nos refill on");
    if (!refill && was_refill) LOGI("cheat: nos refill off");
    if (always && !was_always) LOGI("cheat: nos always on");
    if (!always && was_always) LOGI("cheat: nos always off");
    was_refill = refill;
    was_always = always;
    if (!refill && !always) {
        for (NosRefillState& s : states) s = NosRefillState{};
        return;
    }
    if (!mem::PageMapped(0x297168) || !mem::PageMapped(0x270dc0)) return;
    uint32_t game = kernel::R32(0x297168);
    int humans = int(kernel::R32(0x270dc0) & 0xff);
    if (humans > 4) humans = 4;
    for (int i = 0; i < humans; i++) {
        uint32_t slot = game + 0x97108 + uint32_t(i) * 4;
        if (!game || !mem::PageMapped(slot)) {
            states[i] = NosRefillState{};
            continue;
        }
        uint32_t rider = kernel::R32(slot);
        if (!rider || !mem::PageMapped(rider + 0x3ac) || !mem::PageMapped(rider + 0x350) ||
            !(kernel::R32(rider + 0x350) & 1)) {
            states[i] = NosRefillState{};
            continue;
        }
        uint32_t bits = kernel::R32(rider + 0x3ac);
        float meter;
        std::memcpy(&meter, &bits, sizeof(meter));
        NosAction action = NosStep(states[i], refill, always, rider, meter);
        if (action == NosAction::kNone) continue;
        kernel::W32(rider + 0x3ac, kNosMeterFullBits);
        if (action == NosAction::kFillEmpty)
            LOGI("cheat: nos refill rider=%08x meter=%.2f -> 8.00", rider, meter);
        else if (action == NosAction::kFillInitial)
            LOGI("cheat: nos refill rider=%08x meter=%.2f -> 8.00 (initial)", rider, meter);
    }
}

void ApplyCheatFlags() {
    ApplyNos();
    for (CheatFlag& f : g_flags) {
        if (!mem::PageMapped(f.va)) continue;
        const bool on = Opt().*f.opt;
        if (on) {
            SetFlag(f, true);
            if (!f.was_on) LOGI("cheat: %s on", f.name);
        } else if (f.was_on) {
            SetFlag(f, false);
            LOGI("cheat: %s off", f.name);
        }
        f.was_on = on;
    }
}

}  // namespace game
