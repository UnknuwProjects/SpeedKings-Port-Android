// Indonesian translation via the guest's own string pointer table.
//
// Census (default.xbe, 2026-12-15): table VA 0x262468, 668 entries,
// 592 unique English strings covering menu, options, license,
// single/multiplayer, lap times, Mag, bike/track select, challenges,
// HUD labels, results, pause, loading, input name and credits.
// Entries are repointed at translated copies allocated in guest RAM;
// the original pointers are kept and restored for English. Two HUD
// strings live outside the table and are overwritten in place with
// same-length Indonesian (LAP TIME -> WAKTU LAP, Retired -> Mundur),
// restored likewise. Established terms stay English (boost, wheelie,
// slide, trick, Grand Prix, track/bike names).
#include "game/translate.h"

#include <cstdint>
#include <cstring>
#include <vector>

#include "common/options.h"
#include "core/log.h"
#include "game/translate_table.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace game {
namespace {

constexpr uint32_t kTable = 0x262468;
constexpr uint32_t kCount = 668;

std::vector<uint32_t> g_original;
uint32_t g_blob = 0;      // guest VA of the translated string blob
int g_applied = -1;       // language currently applied, -1 none

struct InPlace { uint32_t va; const char* en; const char* id; };
constexpr InPlace kInPlace[] = {
    {0x218c88, "LAP TIME", "WAKTU LAP"},
    {0x21889c, "Retired", "Mundur"},
};

void WriteGuest(uint32_t va, const char* s) {
    std::memcpy(kernel::HostPtr(va), s, std::strlen(s) + 1);
}

bool BuildBlob() {
    size_t total = 0;
    for (const auto& e : kIdStrings) total += std::strlen(e.text) + 1;
    g_blob = mem::AllocSystem(uint32_t(total));
    if (!g_blob) return false;
    uint32_t at = g_blob;
    for (const auto& e : kIdStrings) {
        WriteGuest(at, e.text);
        at += uint32_t(std::strlen(e.text)) + 1;
    }
    return true;
}

}  // namespace

void ApplyLanguage() {
    const int want = Opt().language == 1 ? 1 : 0;
    if (want == g_applied) return;
    if (!mem::PageMapped(kTable) || !mem::PageMapped(kTable + kCount * 4)) return;
    if (g_original.empty()) {
        // first sight: only trust the table if entry 0 still points
        // at a plausible guest string (boot may not have mapped it)
        uint32_t first = kernel::R32(kTable);
        if (!mem::PageMapped(first)) return;
        g_original.reserve(kCount);
        for (uint32_t i = 0; i < kCount; i++) g_original.push_back(kernel::R32(kTable + i * 4));
    }
    if (want == 1) {
        if (!g_blob && !BuildBlob()) return;
        // repoint translated entries at their blob copies
        std::vector<uint32_t> blob_at(kCount, 0);
        uint32_t at = g_blob;
        for (const auto& e : kIdStrings) {
            blob_at[e.index] = at;
            at += uint32_t(std::strlen(e.text)) + 1;
        }
        int n = 0;
        for (uint32_t i = 0; i < kCount; i++)
            if (blob_at[i]) { kernel::W32(kTable + i * 4, blob_at[i]); n++; }
        for (const auto& p : kInPlace) WriteGuest(p.va, p.id);
        LOGI("language: Bahasa Indonesia applied, %d/%u table entries translated", n, kCount);
    } else {
        for (uint32_t i = 0; i < kCount; i++) kernel::W32(kTable + i * 4, g_original[i]);
        for (const auto& p : kInPlace) WriteGuest(p.va, p.en);
        LOGI("language: English restored");
    }
    g_applied = want;
}

}  // namespace game
