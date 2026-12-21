#pragma once
namespace game {
// Full Indonesian translation of the game's own texts. The guest
// keeps every frontend/HUD/results string in one pointer table
// (VA 0x262468, 668 entries, census 2026-12-15); when the panel
// language is Bahasa Indonesia the entries are repointed at our
// translated copies in guest RAM, and restored for English.
// Called every frame from the panel UI; work happens on transitions.
void ApplyLanguage();
}
