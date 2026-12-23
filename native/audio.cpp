// Sound output through an SDL audio stream (AAudio underneath): the platform side of the
// SDK's audio contract (sdk/runtime/audio/audio.h) - it pulls interleaved stereo float
// frames from the DirectSound mixer's render callback, with My Music
// (native/mymusic.cpp) added to the mix. Modelled on the sister ports' native/audio.cpp,
// minus their video/replay mixing.
#include <SDL3/SDL.h>

#include <algorithm>
#include <functional>
#include <vector>

#include "audio/audio.h"
#include "common/pause_logic.h"
#include "common/ui_tick.h"
#include "core/log.h"

namespace audio {

namespace {

constexpr uint32_t kBlock = kRate / 200;  // frames the mixer renders a call: 5 ms

struct Pump {
    std::function<void(float*, uint32_t)> render;
    std::vector<float> mix = std::vector<float>(kBlock * 2);
    float gain = 1.0f;  // pause fade (0.1.78)
};

void SDLCALL Feed(void* user, SDL_AudioStream* stream, int additional, int) {
    auto& p = *static_cast<Pump*>(user);
    int frames = additional / int(2 * sizeof(float));  // stereo float frames SDL still wants
    // While the panel/editor pauses the game, fade out and then
    // stop rendering: mixer positions (music stream, engine loop)
    // freeze instead of playing on behind the panel, and resume
    // fades back in where they left off.
    const bool paused = game::UiActive();
    while (frames > 0) {
        uint32_t block = std::min(uint32_t(frames), kBlock);
        p.gain = game::pause::AudioGainStep(p.gain, paused, block, kRate);
        if (paused && p.gain <= 0.0f) {
            std::fill(p.mix.begin(), p.mix.begin() + block * 2, 0.0f);
        } else {
            p.render(p.mix.data(), block);
            if (p.gain < 1.0f)
                for (uint32_t i = 0; i < block * 2; i++) p.mix[i] *= p.gain;
        }
        SDL_PutAudioStreamData(stream, p.mix.data(), int(block * 2 * sizeof(float)));
        frames -= int(block);
    }
}

}  // namespace

void StartOutput(std::function<void(float*, uint32_t)> render) {
    // Latency is the engine sound's lag: SDL's AAudio backend asks for a
    // buffer capacity of twice the sample-frames hint and triple-buffers
    // its mixing queue, so the old 1024 hint queued roughly 43-64 ms ahead
    // of the DAC before the mixer's own hold. 256 frames is a 5.3 ms
    // callback with a 512-frame capacity; the mixer renders on this
    // thread under its own lock, independent of how long a guest frame
    // runs, so a long frame does not starve it - only sustained CPU
    // saturation would, and the device may still round the hint up to
    // its burst size (the log line below names what it actually gave).
    // Both hints must land before the audio subsystem opens a device;
    // the low-latency one before it initializes at all.
    SDL_SetHint(SDL_HINT_ANDROID_LOW_LATENCY_AUDIO, "1");
    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "256");
    if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        LOGE("audio: SDL audio unavailable, no sound: %s", SDL_GetError());
        return;
    }
    SDL_AudioSpec spec{SDL_AUDIO_F32, 2, int(kRate)};
    // the pump lives as long as the stream: the output is never stopped, as in the sister ports
    auto* pump = new Pump{std::move(render)};
    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, Feed, pump);
    if (!stream) {
        LOGE("audio: no output device, no sound: %s", SDL_GetError());
        delete pump;
        return;
    }
    SDL_AudioSpec got{};
    int sample_frames = 0;
    if (SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(stream), &got, &sample_frames) && sample_frames > 0)
        LOGI("audio: stereo output through %s, %d Hz, device buffer %d frames (%.1f ms)",
             SDL_GetCurrentAudioDriver(), got.freq, sample_frames, sample_frames * 1000.0 / got.freq);
    else
        LOGI("audio: stereo output through %s", SDL_GetCurrentAudioDriver());
    SDL_ResumeAudioStreamDevice(stream);
}

}  // namespace audio
