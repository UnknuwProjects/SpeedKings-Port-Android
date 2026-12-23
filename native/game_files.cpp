// The game on Android: the player's own Speed Kings (USA) disc image (.iso)
// in the SpeedKings folder (internal picks are copied there), played in
// place from a removable volume when the launcher remembered one in
// selected-iso.txt (microSD / OTG, no copy), in a SpeedKings folder on
// such a volume, or extracted files (default.xbe + SK.bad) beside it.
// Saves, logs and settings stay internal either way.
// The ISO is mounted through the runtime's XDVDFS reader (kernel::Disc);
// nothing is extracted. The xbe must be the one this build was recompiled
// from: its SHA-1 is checked before anything boots.
#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>

#include "app/app.h"
#include "build_info.h"
#include "core/log.h"
#include "host.h"
#include "image_symbols.h"
#include "kernel/crypto.h"
#include "kernel/disc.h"
#include "kernel/kernel.h"
#include "trap_names.h"

extern const char kImageSha1[];  // the xbe recompiled into this library, written by CMake

namespace app {
namespace {

namespace fs = std::filesystem;

std::vector<fs::path> Folders() {
    std::vector<fs::path> out = {fs::path(host::kShared), fs::path(host::kShared) / "assets"};
    std::error_code ec, dir_ec;
    for (auto& e : fs::directory_iterator("/storage", ec)) {
        std::string name = e.path().filename().string();
        if (name == "emulated" || name == "self" || !e.is_directory(dir_ec)) continue;
        out.push_back(e.path() / "SpeedKings");
    }
    out.push_back(ExeDir() / "assets");
    return out;
}

std::string Sha1(const std::vector<uint8_t>& data) {
    alignas(8) uint8_t ctx[128];
    uint8_t digest[20];
    crypto::ShaInit(ctx);
    crypto::ShaUpdate(ctx, data.data(), data.size());
    crypto::ShaFinal(ctx, digest);
    std::string hex;
    for (uint8_t b : digest) {
        hex += "0123456789abcdef"[b >> 4];
        hex += "0123456789abcdef"[b & 15];
    }
    return hex;
}

bool ReadHostFile(const fs::path& path, std::vector<uint8_t>& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

uint32_t TitleId(const std::vector<uint8_t>& xbe) {
    if (xbe.size() < 0x200 || std::memcmp(xbe.data(), "XBEH", 4)) return 0;
    uint32_t base, cert;
    std::memcpy(&base, xbe.data() + 0x104, 4);
    std::memcpy(&cert, xbe.data() + 0x118, 4);
    if (cert < base || cert - base + 12 > xbe.size()) return 0;
    uint32_t tid;
    std::memcpy(&tid, xbe.data() + (cert - base) + 8, 4);
    return tid;
}

// wide-probe header: one log from the phone names the build, the image,
// the layout fields this XDK set leaves unknown, and every missing symbol
// that would trap by name if called
void LogProbe(const std::vector<uint8_t>& xbe, const std::string& sha, const std::string& where) {
    LOGR("SpeedKings boot probe: build %s (%s), xbe %s, %zu bytes, sha1 %s, title %08X",
         BUILD_VERSION, BUILD_COMMIT, where.c_str(), xbe.size(), sha.c_str(), TitleId(xbe));
    LOGR("probe: XDK 5344 layout unknown skipped: CDevice_VBlankCallback, CDevice_GammaRamps, "
         "CDevice_GammaPending, CDevice_BackBufferScale");
    std::string names;
    for (const trap::Row& r : trap::kRows) {
        if (!names.empty()) names += ' ';
        names += r.name;
        if (names.size() > 900) {
            LOGR("probe: missing symbols (trap if called): %s", names.c_str());
            names.clear();
        }
    }
    if (!names.empty()) LOGR("probe: missing symbols (trap if called): %s", names.c_str());
}

void WaitForGame() {
    static bool logged = false;
    if (!logged) {
        LOGE("game: no Speed Kings ISO in %s yet, waiting (pick it in the launcher)", host::kShared);
        logged = true;
    }
    for (int i = 0; i < 10; i++) {
        SDL_Event e;
        while (SDL_PollEvent(&e))
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_TERMINATING) {
                logx::Flush();
                std::_Exit(0);
            }
        SDL_Delay(100);
    }
}

}  // namespace

// The exact ISO the launcher remembered (an external pick played in
// place), or an empty path. Re-read every retry so re-inserting the
// card is picked up without restarting the app.
fs::path ChosenIso() {
    std::ifstream f(fs::path(host::kShared) / "selected-iso.txt");
    std::string line;
    if (!f || !std::getline(f, line)) return {};
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ' ||
                             line.back() == '\t'))
        line.pop_back();
    // Only a plain .iso under /storage, no ".." escape: the file is
    // player-writable, so never chase a path outside shared storage.
    if (line.rfind("/storage/", 0) != 0) return {};
    fs::path path(line);
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return char(std::tolower(c)); });
    if (ext != ".iso") return {};
    for (const auto& seg : path)
        if (seg == "..") return {};
    return path;
}

// Mount one ISO if it is the supported USA release.
bool TryIso(const fs::path& iso, GameFiles& game) {
    std::error_code ec;
    std::vector<uint8_t> xbe;
    auto disc = std::make_unique<kernel::Disc>();
    std::string error;
    if (!disc->Open(iso, error)) {
        // size in the line: a 0-byte truncated copy and a
        // wrong-format file must read differently in one log
        LOGW("game: %s: %s (%llu bytes)", iso.string().c_str(), error.c_str(),
             (unsigned long long)fs::file_size(iso, ec));
        return false;
    }
    if (!disc->Load(IMAGE_XBE, xbe)) {
        LOGW("game: %s has no %s (%llu bytes)", iso.string().c_str(), IMAGE_XBE,
             (unsigned long long)fs::file_size(iso, ec));
        return false;
    }
    std::string sha = Sha1(xbe);
    LOGR("Game: %s in %s, sha1 %s", IMAGE_XBE, iso.string().c_str(), sha.c_str());
    if (sha != kImageSha1) {
        LOGE("game: that ISO is another release (expected xbe sha1 %s, title 4143000B); "
             "pick the USA disc", kImageSha1);
        return false;
    }
    LogProbe(xbe, sha, iso.string());
    game = {iso.parent_path(), std::move(xbe)};
    kernel::MountDisc(std::move(disc));
    return true;
}

bool FindGame(GameFiles& game) {
    // Log a stale chosen ISO once per distinct state, not every retry:
    // the fallback scan below still runs in the same pass, so a pulled
    // card never leaves the game waiting on a path that is gone.
    std::string lastChosenState;
    for (;;) {
        std::error_code ec;
        fs::path chosen = ChosenIso();
        if (!chosen.empty()) {
            if (fs::is_regular_file(chosen, ec)) {
                if (lastChosenState != "try:" + chosen.string()) {
                    LOGR("game: selected ISO %s (external pick, played in place)",
                         chosen.string().c_str());
                    lastChosenState = "try:" + chosen.string();
                }
                if (TryIso(chosen, game)) return true;
                if (lastChosenState != "bad:" + chosen.string()) {
                    LOGW("game: selected ISO %s not usable, falling back to folder scan",
                         chosen.string().c_str());
                    lastChosenState = "bad:" + chosen.string();
                }
            } else if (lastChosenState != "gone:" + chosen.string()) {
                LOGW("game: selected ISO %s not found (external storage removed?), "
                     "falling back to folder scan", chosen.string().c_str());
                lastChosenState = "gone:" + chosen.string();
            }
        }
        for (const fs::path& dir : Folders()) {
            if (!fs::is_directory(dir, ec)) continue;
            // extracted files: default.xbe with the game's archive beside it
            std::vector<uint8_t> xbe;
            if (fs::exists(dir / "SK.bad", ec) && ReadHostFile(dir / IMAGE_XBE, xbe)) {
                std::string sha = Sha1(xbe);
                LOGR("Game: extracted %s in %s, sha1 %s", IMAGE_XBE, dir.string().c_str(), sha.c_str());
                if (sha == kImageSha1) {
                    LogProbe(xbe, sha, dir.string());
                    game = {dir, std::move(xbe)};
                    return true;
                }
                LOGE("game: that xbe is another release (expected sha1 %s); not booting it", kImageSha1);
            }
            std::vector<fs::path> isos;
            for (auto& e : fs::directory_iterator(dir, ec)) {
                std::string ext = e.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(),
                               [](unsigned char c) { return char(std::tolower(c)); });
                if (ext == ".iso" && e.is_regular_file(ec) && e.path() != chosen)
                    isos.push_back(e.path());
            }
            std::sort(isos.begin(), isos.end());
            for (const fs::path& iso : isos)
                if (TryIso(iso, game)) return true;
        }
        WaitForGame();
    }
}

}  // namespace app

// Wide probe (Speed Kings 0.1.6): guest CreateInVRAM (0x6BAD0, this in edi,
// stack args levels/width/height/format/flag, ret 0x14) asserted
// "Unsupported texture format 0xB8880020" during TrainingLevel load, yet
// every direct call site passes a constant format. Log caller + args +
// result object header so one log names the corrupting call.
#include "cpu/x86_context.h"
extern "C" void __imp__sub_0006BAD0(X86Context& ctx, uint8_t* base);
extern "C" void sub_0006BAD0(X86Context& ctx, uint8_t* base) {
    using namespace kernel;
    uint32_t ret = R32(ctx.esp), obj = ctx.edi;
    uint32_t levels = R32(ctx.esp + 4), w = R32(ctx.esp + 8), h = R32(ctx.esp + 12), fmt = R32(ctx.esp + 16),
             flag = R32(ctx.esp + 20);
    // log BEFORE the call too: the asserting call never returns, so the
    // after-log alone missed exactly the call it was built to name (0.1.6)
    LOG_FIRST(200, "probe: CreateInVRAM call from %08X obj %08X levels %d %ux%u fmt %08X flag %u", ret, obj,
              int32_t(levels), w, h, fmt, flag);
    __imp__sub_0006BAD0(ctx, base);
    uint32_t hdr = obj ? R32(obj + 0x20) : 0;
    LOG_FIRST(200, "probe: CreateInVRAM from %08X obj %08X levels %d %ux%u fmt %08X flag %u -> eax %u hdr %08X",
              ret, obj, int32_t(levels), w, h, fmt, flag, ctx.eax, hdr);
}
