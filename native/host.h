#pragma once
// What the Android host's parts share: the window, the app's lifecycle and the shared folder.
#include <cstdint>
#include <string>
#include <vector>

struct SDL_Window;
union SDL_Event;

namespace host {

// the shared storage's folder for the game, readable and writable with all files access
// (game_files.cpp): the game (.iso or default.xbe + data), the saves (hdd) and the logs live here
inline constexpr const char* kShared = "/storage/emulated/0/SpeedKings";

SDL_Window* Window();
bool Foreground();
uint32_t SurfaceEpoch();
void RestartApp();  // save first; relaunches the game process
void WindowPixels(int& w, int& h);
std::string LocalAddress();

}  // namespace host

namespace input {
struct Pad;
void OnPadEvent(const SDL_Event& e);
uint64_t LastExternalActivity();
}  // namespace input

namespace ui {
void OnEvent(const SDL_Event& e);
void NewFrame(float width, float height);
int LastDevice();
uint64_t UiImage(const char* name);
void SetImageLookup(uint64_t (*fn)(const char*));
}  // namespace ui

namespace app {
// Texture replacements are not wired in this boot test; the renderer keeps
// its summary so the panel can show the active driver.
void SetTextureModDirs(const std::vector<std::string>& replacements, const std::string& dump);
std::string TextureModSummary();
std::string GpuDriverSummary();
}  // namespace app

// The on-screen racing controls (native/touch.cpp): steer left/right, gas,
// brake, face buttons, D-pad and Start/Back, merged into the touch port's pad.
namespace touch {
bool OnEvent(const SDL_Event& e);
void Apply(int port, input::Pad& pad);
void Draw();
void ResetTouchState();
// raw accelerometer + roll axis for the calibration overlay
bool GyroRaw(float out[3], float& axis);
}  // namespace touch
