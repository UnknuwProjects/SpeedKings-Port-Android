#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
// No host music player in this port; the game's own WAV soundtrack plays.
// These stubs keep the shared runtime/host code that mentions it linking.
namespace mymusic {
inline constexpr uint32_t kSourceGame = 0, kSourceMine = 1;
inline void Mix(float*, size_t) {}
inline void Start(const std::string&) {}
inline void NoteGameWadRead(uint32_t) {}
}  // namespace mymusic
namespace game {
inline void MusicDuckFrame(struct X86Context&) {}
}  // namespace game
