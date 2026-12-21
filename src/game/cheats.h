#pragma once
#include <string>

// Panel cheats. UNLOCK ALL replicates the game's own built-in unlock
// (profile name "borkbork", guest 0x11bb70) plus "BlingBling" respect
// tasks, pinned to the proven progress fields each frame while on.
// See cheats.cpp for the address map and its evidence.
namespace game {

// Called every frame from the panel UI. Applies/restores on toggle
// transitions and re-pins while on (a save load overwrites the fields).
void ApplyUnlockAll();

// The guest's own race cheats (profile-name codes in the checker at
// 0x11c060), pinned while their panel toggle is on. See cheats.cpp.
void ApplyCheatFlags();

// Snapshot of the pre-cheat progress, persisted in settings.toml so
// turning the cheat off can restore it across sessions.
std::string& UnlockSnapshot();

}  // namespace game
