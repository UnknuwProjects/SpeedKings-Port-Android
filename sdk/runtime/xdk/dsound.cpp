// DirectSound (XDK 5849) on a host software mixer. Buffers and streams are read from guest memory as they play.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <map>
#include <vector>

#include "audio/audio.h"
#include "xbe/xbe.h"
#include "xdk/hle.h"
#include "xdk/layout.h"

using namespace kernel;

namespace kernel {
extern const xbe::Image* g_image;
}
namespace dispatch {
X86Func* Find(uint32_t guest);
}

// configs written before the SDK knew the name
#ifndef SYM_IDirectSound_SynchPlayback
#define SYM_IDirectSound_SynchPlayback FFFFFF00
#define HAS_IDirectSound_SynchPlayback 0
#endif
#ifndef SYM_IDirectSound_DownloadEffectsImage
#define SYM_IDirectSound_DownloadEffectsImage FFFFFF01
#define HAS_IDirectSound_DownloadEffectsImage 0
#endif
#ifndef SYM_IDirectSound_GetEffectData
#define SYM_IDirectSound_GetEffectData FFFFFF02
#define HAS_IDirectSound_GetEffectData 0
#endif
#ifndef SYM_IDirectSound_CommitEffectData
#define SYM_IDirectSound_CommitEffectData FFFFFF03
#define HAS_IDirectSound_CommitEffectData 0
#endif
#ifndef SYM_IDirectSound_GetOutputLevels
#define SYM_IDirectSound_GetOutputLevels FFFFFF04
#define HAS_IDirectSound_GetOutputLevels 0
#endif
#ifndef SYM_IDirectSoundBuffer_SetPlayRegion
#define SYM_IDirectSoundBuffer_SetPlayRegion FFFFFF05
#define HAS_IDirectSoundBuffer_SetPlayRegion 0
#endif
#ifndef SYM_IDirectSoundBuffer_SetAllParameters
#define SYM_IDirectSoundBuffer_SetAllParameters FFFFFF06
#define HAS_IDirectSoundBuffer_SetAllParameters 0
#endif
#ifndef SYM_IDirectSoundBuffer_SetFormat
#define SYM_IDirectSoundBuffer_SetFormat FFFFFF07
#define HAS_IDirectSoundBuffer_SetFormat 0
#endif
#ifndef SYM_IDirectSoundBuffer_SetOutputBuffer
#define SYM_IDirectSoundBuffer_SetOutputBuffer FFFFFF08
#define HAS_IDirectSoundBuffer_SetOutputBuffer 0
#endif
#ifndef SYM_IDirectSoundBuffer_SetRolloffCurve
#define SYM_IDirectSoundBuffer_SetRolloffCurve FFFFFF09
#define HAS_IDirectSoundBuffer_SetRolloffCurve 0
#endif
#ifndef SYM_IDirectSoundBuffer_StopEx
#define SYM_IDirectSoundBuffer_StopEx FFFFFF0A
#define HAS_IDirectSoundBuffer_StopEx 0
#endif
#ifndef SYM_DirectSoundUseLightHRTF
#define SYM_DirectSoundUseLightHRTF FFFFFF0B
#define HAS_DirectSoundUseLightHRTF 0
#endif
#ifndef SYM_IDirectSoundStream_SetEG
#define SYM_IDirectSoundStream_SetEG FFFFFF0C
#define HAS_IDirectSoundStream_SetEG 0
#endif

namespace {

constexpr uint32_t kStreamVtable = SYM(DSound_StreamVtable);  // CDirectSoundStream XMediaObject vtable
constexpr uint32_t kStreamVtable2 = SYM(DSound_StreamVtable2);
constexpr uint32_t kPacketPending = 0x8000000A, kFlushed = 0x80004004;  // E_PENDING, E_ABORT

struct Packet {
    uint32_t data, size, completed_ptr, status_ptr, context;
    uint32_t used = 0;
};

struct Voice {
    uint32_t obj = 0;
    bool stream = false;
    int refs = 1;
    // format
    uint16_t tag = 1, channels = 1, bits = 16, align = 2;
    uint32_t rate = 48000;
    // buffer
    // play region in bytes from data, loop region in bytes from the play region
    uint32_t data = 0, bytes = 0, loop_start = 0, loop_len = 0, play_start = 0, play_len = 0;
    uint32_t owned = 0;  // memory the library made for the buffer
    bool playing = false, looping = false, paused = false;
    bool sync = false;  // held until IDirectSound_SynchPlayback
    bool active = false, ending = false;  // stream: took a packet since it went quiet, quiet again once they run out
    double pos = 0;  // frames
    uint32_t freq = 0;
    double step_prev = 0;  // last block's resample step, glided to the new one; 0 = unset
    // stream
    uint32_t max_packets = 1, callback = 0, context = 0;
    std::deque<Packet> packets;
    // levels
    float volume = 1, headroom = 1;
    float gain_prev[2][2] = {};  // last block's gains, ramped to the new ones (no zipper click)
    bool gain_init = false;
    uint8_t nbins = 0, bin[8] = {};
    int32_t bin_mb[32] = {};  // by mix bin
    std::vector<float> curve;  // rolloff
    bool is3d = false;
    uint32_t mode = 0;  // DS3DMODE: 1 head relative, 2 disabled
    float p[3] = {}, min_dist = 1, max_dist = 1e9f;
    // ADPCM block cache
    int64_t block = -1;
    int16_t decoded[65 * 8];
};

struct Done {
    uint32_t voice, callback, context, packet_context, status;
};

std::recursive_mutex g_lock;
std::map<uint32_t, Voice> g_voices;
float g_listener[3] = {}, g_front[3] = {0, 0, 1}, g_top[3] = {0, 1, 0};
// Completed packets' callbacks, run as the XDK runs them: in DirectSoundDoWork on the title's thread, so they never
// overlap the title's own stream code. A stream flushed or released runs its own at once, before it is gone.
std::deque<Done> g_done;
std::condition_variable_any g_done_cv;
thread_local std::vector<Done> t_flushed;  // run by the STREAM call that flushed them, once g_lock is let go
std::atomic<int64_t> g_pumped{0};          // the last DirectSoundDoWork, steady ms
bool g_started = false;
// engine latency/clean census counters, written under g_lock by the guest
// calls and read/reset under g_lock by Render's five-second line: how often
// the guest retunes/relevels voices (its per-frame engine update rate) is
// the part of the latency chain no host buffer size can shrink
uint32_t g_freq_updates = 0, g_vol_updates = 0;
uint32_t g_ds = 0;

float Db(int32_t hundredths) { return hundredths <= -10000 ? 0.0f : std::pow(10.0f, hundredths / 2000.0f); }

uint32_t FramesOf(const Voice& v, uint32_t bytes) {
    if (v.tag == 0x69) return bytes / (36u * v.channels) * 64;  // WAVE_FORMAT_XBOX_ADPCM
    return bytes / std::max<uint32_t>(v.align, 1);
}
uint32_t BytesOf(const Voice& v, uint32_t frames) {
    if (v.tag == 0x69) return frames / 64 * 36 * v.channels;
    return frames * v.align;
}

const int kIndex[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};
const int kStep[89] = {7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
                       31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
                       130,   143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
                       544,   598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
                       2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
                       9493,  10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};

// one 36 byte per channel IMA block, the voice plays 64 of its 65 frames
void DecodeBlock(const uint8_t* b, int ch, int16_t* out) {
    for (int c = 0; c < ch; c++) {
        int pred = int16_t(b[c * 4] | b[c * 4 + 1] << 8), idx = std::min<int>(b[c * 4 + 2], 88);
        out[c] = int16_t(pred);
        const uint8_t* d = b + ch * 4;
        for (int k = 0; k < 8; k++)
            for (int j = 0; j < 8; j++) {
                int n = (d[(k * ch + c) * 4 + j / 2] >> ((j & 1) * 4)) & 15;
                int step = kStep[idx], diff = step >> 3;
                if (n & 1) diff += step >> 2;
                if (n & 2) diff += step >> 1;
                if (n & 4) diff += step;
                pred = std::clamp(n & 8 ? pred - diff : pred + diff, -32768, 32767);
                idx = std::clamp(idx + kIndex[n], 0, 88);
                out[(1 + k * 8 + j) * ch + c] = int16_t(pred);
            }
    }
}

// sample of channel c at frame f of memory starting at data
float Sample(Voice& v, uint32_t data, uint32_t f, int c) {
    c = std::min<int>(c, v.channels - 1);
    const uint8_t* p = static_cast<const uint8_t*>(HostPtr(data));
    if (v.tag == 0x69) {
        int64_t at = int64_t(data) + int64_t(f / 64) * 36 * v.channels;
        if (at != v.block) {
            DecodeBlock(static_cast<const uint8_t*>(HostPtr(uint32_t(at))), std::min<int>(v.channels, 8), v.decoded);
            v.block = at;
        }
        return v.decoded[(f % 64) * v.channels + c] / 32768.0f;
    }
    if (v.bits == 8) return (p[f * v.align + c] - 128) / 128.0f;
    int16_t s;
    std::memcpy(&s, p + f * v.align + c * 2, 2);
    return s / 32768.0f;
}

void Complete(Voice& v, Packet& pk, uint32_t status) {
    if (pk.completed_ptr) W32(pk.completed_ptr, status == 0 ? pk.size : pk.used);
    if (pk.status_ptr) W32(pk.status_ptr, status);
    if (v.callback) {
        g_done.push_back({v.obj, v.callback, v.context, pk.context, status});
        g_done_cv.notify_one();
    } else if (pk.context) {
        if (ObjectRef e = FromHandle(pk.context)) SetEvent(*e);
    }
}

// the console's stereo downmix: centre, back pair and back crosstalk at -3 dB, the sub dropped
float StereoFold(uint32_t bin) {
    bool folded = bin == 2 || bin == 4 || bin == 5 || bin == 8 || bin == 9;
    return folded ? 0.707f : 1.0f;
}

// gain of voice channel c on host left and right. A hardware voice holds two channels and owns a run of slots,
// which alternate left and right.
void Levels(Voice& v, float g[2][2]) {
    static const uint8_t kFront[2] = {0, 1};
    const uint8_t* bin = v.nbins ? v.bin : kFront;
    uint32_t n = v.nbins ? v.nbins : 2, step = v.channels == 1 ? 1 : 2;
    bool speakers = false;
    for (uint32_t s = 0; s < n; s++) speakers |= bin[s] < 10 && bin[s] != 3;
    g[0][0] = g[0][1] = g[1][0] = g[1][1] = 0;
    // Bin entries belong to a channel in turn (mono: all of them, on channel 0 alone).
    // Running the second channel for a mono voice too replayed a subset of its bins
    // with the same sample (Sample clamps the channel), so the right side summed the
    // voice twice: engine/traffic loops peaked at twice their volume on the right
    // and drove the summed mix into the limiter.
    for (uint32_t c = 0; c < std::min<uint32_t>(v.channels, 2); c++) {
        for (uint32_t s = c; s < n; s += step) {
            uint32_t b = bin[s];
            if (speakers && (b == 3 || b > 9)) continue;  // sub and effect sends
            float x = Db(v.bin_mb[b]) * v.volume * v.headroom * StereoFold(b);
            // even bins are left, odd right, 2 is the centre
            bool left = !speakers || b == 2 || !(b & 1);
            bool right = !speakers || b == 2 || (b & 1);
            // slots that reach one speaker add, as on the DSP; effect sends alone play the loudest
            if (speakers) {
                if (left) g[c][0] += x;
                if (right) g[c][1] += x;
            } else {
                g[c][0] = std::max(g[c][0], x);
                g[c][1] = std::max(g[c][1], x);
            }
        }
    }
    if (!v.is3d || v.mode == 2) return;
    bool rel = v.mode == 1;  // the position is already in listener space
    float d[3] = {v.p[0], v.p[1], v.p[2]};
    for (int i = 0; i < 3 && !rel; i++) d[i] -= g_listener[i];
    float dist = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    float att = 1;
    if (dist > v.min_dist && v.curve.empty()) {
        att = v.min_dist / std::min(dist, v.max_dist);
    } else if (dist > v.min_dist && v.max_dist > v.min_dist) {
        // points spread evenly from min to max distance, 1.0 at min
        float at = (std::min(dist, v.max_dist) - v.min_dist) / (v.max_dist - v.min_dist) * v.curve.size();
        size_t i = std::min(size_t(at), v.curve.size() - 1);
        float from = i ? v.curve[i - 1] : 1.0f;
        att = from + (v.curve[i] - from) * (at - i);
    }
    float right[3] = {g_top[1] * g_front[2] - g_top[2] * g_front[1], g_top[2] * g_front[0] - g_top[0] * g_front[2],
                      g_top[0] * g_front[1] - g_top[1] * g_front[0]};
    float side = rel ? d[0] : d[0] * right[0] + d[1] * right[1] + d[2] * right[2];
    float pan = dist > 1e-3f ? side / dist : 0.0f;
    for (int c = 0; c < 2; c++) {
        g[c][0] *= att * std::min(1.0f, 1.0f - pan);
        g[c][1] *= att * std::min(1.0f, 1.0f + pan);
    }
}

// a stream goes quiet: the synch hold ends, a started one loses its pause as well
void Deactivate(Voice& v) {
    v.sync = false;
    if (v.active) v.active = v.paused = v.ending = false;
}

// Catmull-Rom between p1 and p2: linear interpolation images audibly on pitched
// engine voices, this keeps the resample clean at the same cost class. The
// result is clamped to the p1..p2 range: the loops are already near full
// scale (engine peaks 0.94-1.0 in the game data), so cubic overshoot only
// feeds the bus staging peaks the recording never had.
float Cubic(float p0, float p1, float p2, float p3, float t) {
    float t2 = t * t, t3 = t2 * t;
    float v = 0.5f * (2 * p1 + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 +
                      (-p0 + 3 * p1 - 3 * p2 + p3) * t3);
    return std::clamp(v, std::min(p1, p2), std::max(p1, p2));
}

// soft knee above 0.8, asymptote 1.0: a hard clamp on the summed mix is the
// kresek when engine, effects and music peak together; below the knee untouched
float Limit(float x) {
    float a = std::fabs(x);
    if (a <= 0.8f) return x;
    return std::copysign(0.8f + 0.2f * std::tanh((a - 0.8f) / 0.2f), x);
}

// Two-bus gain staging ahead of the limiter. The guest volume mapping is not
// the problem (centi-dB, Db above; the music stream's -724 lands at 0.435): a
// race simply sums many near-full-scale mono loops - engine, traffic, effects
// - to a sustained peak near 3-5 (device log, 90-175k samples over full scale
// per 5 s), and the limiter alone then sits saturated at 1.0 a third of the
// time, which is the kresek. Scaling by active voice count would duck on
// quiet voices and still not bound the peak, and an envelope AGC alone lets
// rare crest peaks through to the limiter (host sim: steady peak still
// 0.999). So the staging looks ahead instead: both buses are held back a
// fixed 240 frames (5 ms) so every frame that plays has that much future
// behind it, whatever size blocks the output thread hands over.
//
// The buses are separate because one shared gain drowned the music: the
// summed peak is set by the effects, so the shared bus gain sat at
// 0.12-0.26 in race logs and the music - already at the guest's -7.24 dB -
// was scaled by that too, a balance the guest never asked for. In this title
// the streams are the stereo music (and film audio) and every buffer is a
// mono effect (device-log census), so Render sums them apart and the music
// bus passes at exactly its guest level, staged only against its own peak.
// The effects bus gets the room the music leaves: its per-frame ceiling is
// the output ceiling minus that frame's staged music peak, so effects duck
// around the music instead of the music ducking under the effects, and
// |fx| + |music| still never passes the ceiling while the music leaves any
// room at all (music alone filling the ceiling ramps the effects toward
// silence; the limiter backstop covers the last fraction of a dB, still
// below its knee in the host sim). With no music playing the
// effects ceiling is the full ceiling, exactly the old single-bus staging;
// with no effects the music is untouched below the ceiling. The guest's own
// music/effects balance is therefore preserved as set, and only the sum is
// bounded - which is the one thing the console's DSP headroom did for it.
//
// Per bus, the gain that would land each frame's peak on its ceiling; a
// backward pass over the queue starts the fall early enough to reach it
// smoothly (4 dB/ms over the 5 ms hold pre-ramps 20 dB, more than the
// ~16 dB a peak of 5 needs), a forward pass caps the release, so the gain
// neither zippers nor pumps and the stereo image never shifts (one gain for
// both channels). The ceiling sits below the limiter's 0.8 knee, so staged
// peaks pass the limiter untouched instead of being tanh-compressed on every
// crest. Below the ceiling - menu peak ~0.5 - both gains are 1 and the mix
// passes untouched. The soft limiter stays as a backstop the staging should
// now never reach (host sim, audio-twobus-host-test.py: music gain 1.000
// through a race mix, out peak 0.780, nothing over the knee).
struct TwoBus {
    static constexpr uint32_t kHold = audio::kRate / 200;  // 240 frames, 5 ms lookahead
    float fx_db = 0, mus_db = 0;  // last played frame's gains, carried across blocks
    bool primed = false;          // the hold has filled once and the gains are preset
    std::vector<float> held_fx, held_mus;  // raw buses waiting out the hold, oldest first
    std::vector<float> want_fx, want_mus;  // per-frame gain ceilings over the queue, dB
    std::vector<float> mus_gain;           // projected music gain per queued frame
    struct Result {
        float fx_min, mus_min;  // lowest gains applied to the played frames
    };
    // Takes the raw effects and music buses, leaves their staged sum's oldest
    // frames in out. Until the hold first fills (5 ms at startup) it plays
    // silence.
    Result Apply(const float* fx, const float* mus, float* out, uint32_t frames) {
        constexpr float kCeiling = 0.78f;
        constexpr float kFallDb = 4.0f * 1000.0f / audio::kRate;   // 4 dB/ms attack ramp
        constexpr float kRiseDb = 0.04f * 1000.0f / audio::kRate;  // release: full recovery in ~0.4 s
        held_fx.insert(held_fx.end(), fx, fx + frames * 2);
        held_mus.insert(held_mus.end(), mus, mus + frames * 2);
        uint32_t total = uint32_t(held_fx.size() / 2);
        if (total < frames + kHold) {
            std::memset(out, 0, frames * 2 * sizeof(float));
            return {1.0f, 1.0f};
        }
        auto peak = [](const std::vector<float>& bus, uint32_t i) {
            return std::max(std::fabs(bus[i * 2]), std::fabs(bus[i * 2 + 1]));
        };
        auto want_for = [](float pk, float ceiling) {
            return pk > ceiling ? std::max(20.0f * std::log10(std::max(ceiling, 0.001f) / pk), -60.0f) : 0.0f;
        };
        // music first, against its own peak alone: the effects ceiling below
        // is carved out of what the staged music actually leaves
        want_mus.resize(total);
        for (uint32_t i = 0; i < total; i++) want_mus[i] = want_for(peak(held_mus, i), kCeiling);
        for (uint32_t i = total; i-- > 1;) want_mus[i - 1] = std::min(want_mus[i - 1], want_mus[i] + kFallDb);
        // preset the gains for the first audible frame, so a title that opens
        // loud does not overshoot while the attack ramp catches up
        if (!primed) mus_db = want_mus[0];
        mus_gain.resize(total);
        float db = mus_db;
        for (uint32_t i = 0; i < total; i++) {
            db = std::clamp(want_mus[i], db - kFallDb, db + kRiseDb);
            mus_gain[i] = std::pow(10.0f, db / 20.0f);
            if (i + 1 == frames) mus_db = db;  // only the played frames commit
        }
        want_fx.resize(total);
        for (uint32_t i = 0; i < total; i++)
            want_fx[i] = want_for(peak(held_fx, i), kCeiling - peak(held_mus, i) * mus_gain[i]);
        for (uint32_t i = total; i-- > 1;) want_fx[i - 1] = std::min(want_fx[i - 1], want_fx[i] + kFallDb);
        if (!primed) {
            primed = true;
            fx_db = want_fx[0];
        }
        Result r{1.0f, 1.0f};
        for (uint32_t i = 0; i < frames; i++) {
            fx_db = std::clamp(want_fx[i], fx_db - kFallDb, fx_db + kRiseDb);
            float gain = std::pow(10.0f, fx_db / 20.0f);
            r.fx_min = std::min(r.fx_min, gain);
            r.mus_min = std::min(r.mus_min, mus_gain[i]);
            out[i * 2] = held_fx[i * 2] * gain + held_mus[i * 2] * mus_gain[i];
            out[i * 2 + 1] = held_fx[i * 2 + 1] * gain + held_mus[i * 2 + 1] * mus_gain[i];
        }
        held_fx.erase(held_fx.begin(), held_fx.begin() + frames * 2);
        held_mus.erase(held_mus.begin(), held_mus.begin() + frames * 2);
        return r;
    }
};

void Render(float* out, uint32_t frames) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    auto render_start = std::chrono::steady_clock::now();
    // the two buses of TwoBus below: stereo streams are this title's music
    // (and film audio), every buffer a mono effect; a mono stream, if one
    // ever appears, stays an effect
    static thread_local std::vector<float> fx, mus;
    fx.assign(frames * 2, 0.0f);
    mus.assign(frames * 2, 0.0f);
    uint32_t active = 0;
    for (auto& [obj, v] : g_voices) {
        if (v.paused || v.sync || (!v.stream && !v.playing)) {
            v.gain_init = false;  // resume at the new gains, no ramp from a stale block
            v.step_prev = 0;
            continue;
        }
        active++;
        float g[2][2];
        Levels(v, g);
        if (!v.gain_init) {
            std::memcpy(v.gain_prev, g, sizeof(g));
            v.gain_init = true;
        }
        uint32_t base = v.data + v.play_start;
        // SetFrequency is an absolute rate in Hz, the format rate until the
        // guest sets one. The step glides over the ramp below instead of
        // jumping at the block edge: the guest retunes engine voices once
        // per rendered frame, and a stepped pitch at that rate is audible
        // as roughness the console's per-sample voice update never had.
        double step = double(v.freq ? v.freq : v.rate) / audio::kRate;
        if (v.step_prev <= 0) v.step_prev = step;
        float* dst = v.stream && v.channels > 1 ? mus.data() : fx.data();
        float gg[2][2];
        std::memcpy(gg, v.gain_prev, sizeof(gg));
        double step_now = v.step_prev;
        for (uint32_t i = 0; i < frames; i++) {
            uint32_t f = uint32_t(v.pos);
            // sample at frame idx (f-1..f+2 for the cubic), clamped/wrapped at the edges
            auto at = [&](int64_t idx, int c) -> float {
                if (v.stream) {
                    if (idx < 0) idx = 0;
                    for (auto& pk : v.packets) {
                        uint32_t n = FramesOf(v, pk.size);
                        if (idx < int64_t(n)) return Sample(v, pk.data, uint32_t(idx), c);
                        idx -= n;
                    }
                    auto& last = v.packets.back();
                    uint32_t n = FramesOf(v, last.size);
                    return n ? Sample(v, last.data, n - 1, c) : 0.0f;
                }
                uint32_t start = v.looping ? FramesOf(v, v.loop_start) : 0;
                uint32_t end = FramesOf(v, v.looping ? v.loop_start + v.loop_len : v.play_len);
                if (v.looping && end > start && v.pos >= start) {
                    // inside the loop region the cubic taps wrap with it, so
                    // the seam is continuous. Before the region (an intro
                    // ahead of the loop) taps must stay in the intro: wrapping
                    // every index into the region played loop audio over it.
                    int64_t span = int64_t(end - start);
                    idx = int64_t(start) + ((idx - int64_t(start)) % span + span) % span;
                } else {
                    idx = std::clamp<int64_t>(idx, 0, int64_t(end) - 1);
                }
                return Sample(v, base, uint32_t(idx), c);
            };
            if (v.stream) {
                while (!v.packets.empty() && f >= FramesOf(v, v.packets.front().size)) {
                    Packet pk = v.packets.front();
                    v.packets.pop_front();
                    pk.used = pk.size;
                    Complete(v, pk, 0);
                    v.pos -= FramesOf(v, pk.size);
                    f = uint32_t(v.pos);
                }
                if (v.packets.empty()) {
                    v.pos = 0;
                    if (v.ending) Deactivate(v);
                    break;
                }
            } else {
                uint32_t start = v.looping ? FramesOf(v, v.loop_start) : 0;
                uint32_t end = FramesOf(v, v.looping ? v.loop_start + v.loop_len : v.play_len);
                if (f >= end) {
                    if (!v.looping || end <= start) {
                        v.playing = false;
                        v.pos = 0;
                        break;
                    }
                    v.pos = start + std::fmod(v.pos - start, double(end - start));
                    f = uint32_t(v.pos);
                }
                if (!v.data || !end) break;
            }
            float t = float(v.pos - f);
            float a = Cubic(at(int64_t(f) - 1, 0), at(f, 0), at(int64_t(f) + 1, 0), at(int64_t(f) + 2, 0), t);
            // every game sound is mono; its second channel gains are zero,
            // so resampling it again only burns the audio thread's budget
            float b = v.channels > 1
                          ? Cubic(at(int64_t(f) - 1, 1), at(f, 1), at(int64_t(f) + 1, 1), at(int64_t(f) + 2, 1), t)
                          : 0.0f;
            // gains and pitch ramp over a fixed 5 ms, not over whatever
            // block size arrived: volume/pan steps land as clicks otherwise,
            // and a short remainder block must not finish the ramp early
            float r = std::min(1.0f, float(i + 1) / float(audio::kRate / 200));
            for (int c = 0; c < 2; c++)
                for (int s = 0; s < 2; s++) gg[c][s] = v.gain_prev[c][s] + (g[c][s] - v.gain_prev[c][s]) * r;
            dst[i * 2] += a * gg[0][0] + b * gg[1][0];
            dst[i * 2 + 1] += a * gg[0][1] + b * gg[1][1];
            step_now = v.step_prev + (step - v.step_prev) * r;
            v.pos += step_now;
        }
        std::memcpy(v.gain_prev, gg, sizeof(gg));
        v.step_prev = step_now;
    }
    // Peak/clip census, one line per five seconds of output, plus the
    // latency/clean census under it: the next device log names each bus's
    // raw peak, the music's raw RMS at its guest level, what gain each bus
    // was staged by, and whether the sum still reaches the limiter. The
    // census line names the host side of the engine's lag - render cost
    // against the callback period, the block sizes SDL actually asks for,
    // the fixed staging hold - and the guest's own retune/relevel rate,
    // which bounds how fresh an engine pitch/volume change can be however
    // small the host buffers get. The device buffer itself is named by
    // audio::StartOutput's line at startup.
    static TwoBus bus;
    static float fx_peak = 0, mus_peak = 0, out_peak = 0, fx_gain_min = 1, mus_gain_min = 1;
    static double mus_sumsq = 0;
    static uint32_t clipped = 0, counted = 0, voices_max = 0;
    static uint32_t calls = 0, block_min = ~0u, block_max = 0;
    static uint64_t render_us = 0, render_us_max = 0;
    voices_max = std::max(voices_max, active);
    for (uint32_t i = 0; i < frames * 2; i++) {
        fx_peak = std::max(fx_peak, std::fabs(fx[i]));
        mus_peak = std::max(mus_peak, std::fabs(mus[i]));
        mus_sumsq += double(mus[i]) * mus[i];
        if (std::fabs(fx[i] + mus[i]) > 1.0f) clipped++;
    }
    TwoBus::Result staged = bus.Apply(fx.data(), mus.data(), out, frames);
    fx_gain_min = std::min(fx_gain_min, staged.fx_min);
    mus_gain_min = std::min(mus_gain_min, staged.mus_min);
    for (uint32_t i = 0; i < frames * 2; i++) {
        out[i] = Limit(out[i]);
        out_peak = std::max(out_peak, std::fabs(out[i]));
    }
    counted += frames;
    calls++;
    block_min = std::min(block_min, frames);
    block_max = std::max(block_max, frames);
    uint64_t us = uint64_t(std::chrono::duration_cast<std::chrono::microseconds>(
                               std::chrono::steady_clock::now() - render_start)
                               .count());
    render_us += us;
    render_us_max = std::max(render_us_max, us);
    if (counted >= audio::kRate * 5) {
        LOGI("audio: fx peak %.2f, music peak %.2f rms %.3f, %u samples over full scale in 5 s, out peak %.2f, "
             "voices %u, fx bus gain %.2f, music gain %.2f",
             fx_peak, mus_peak, std::sqrt(mus_sumsq / (counted * 2.0)), clipped, out_peak, voices_max, fx_gain_min,
             mus_gain_min);
        LOGI("audio census: render avg %llu us max %llu us, %u calls block %u-%u frames, hold %u frames (%.1f ms), "
             "freq updates %u, volume updates %u in 5 s",
             (unsigned long long)(calls ? render_us / calls : 0), (unsigned long long)render_us_max, calls,
             block_min, block_max, TwoBus::kHold, TwoBus::kHold * 1000.0 / audio::kRate, g_freq_updates,
             g_vol_updates);
        fx_peak = mus_peak = out_peak = 0;
        mus_sumsq = 0;
        fx_gain_min = mus_gain_min = 1;
        clipped = counted = voices_max = 0;
        calls = block_max = 0;
        block_min = ~0u;
        render_us = render_us_max = 0;
        g_freq_updates = g_vol_updates = 0;
    }
}

int64_t NowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void Run(X86Context& ctx, const std::vector<Done>& done) {
    for (const Done& d : done) CallGuest(ctx, d.callback, {d.context, d.packet_context, d.status});
}

void Start() {
    if (g_started) return;
    g_started = true;
    audio::StartOutput(Render);
    // for a title that never calls DirectSoundDoWork: its callbacks come from here instead
    StartHostThread("dsound", [](X86Context& ctx) {
        constexpr int64_t kPumpMs = 250;
        for (;;) {
            std::vector<Done> done;
            {
                std::unique_lock<std::recursive_mutex> lock(g_lock);
                g_done_cv.wait_for(lock, std::chrono::milliseconds(50));
                if (NowMs() - g_pumped < kPumpMs) continue;
                done.assign(g_done.begin(), g_done.end());
                g_done.clear();
            }
            Run(ctx, done);
        }
    });
}

// WAVEFORMATEX
void ReadFormat(Voice& v, uint32_t wfx) {
    if (!wfx) return;
    v.tag = R16(wfx);
    v.channels = std::max<uint16_t>(R16(wfx + 2), 1);
    v.rate = R32(wfx + 4);
    v.align = std::max<uint16_t>(R16(wfx + 12), 1);
    v.bits = R16(wfx + 14);
    if (v.tag != 1 && v.tag != 0x69) LOG_FIRST(8, "dsound: format tag %X not supported", v.tag);
}

// DSMIXBINS: the voice's bins and their volumes
void SetBins(Voice& v, uint32_t mixbins) {
    v.nbins = 0;  // none listed: front left and right
    if (!mixbins) return;
    uint32_t n = std::min<uint32_t>(R32(mixbins), 8), pairs = R32(mixbins + 4);
    for (uint32_t i = 0; i < n; i++) {
        v.bin[i] = R32(pairs + i * 8) & 31;
        v.bin_mb[v.bin[i]] = int32_t(R32(pairs + i * 8 + 4));
    }
    v.nbins = uint8_t(n);
}
// volumes only, the bins stay
void SetBinVolumes(Voice& v, uint32_t mixbins) {
    if (!mixbins) return;
    uint32_t n = std::min<uint32_t>(R32(mixbins), 32), pairs = R32(mixbins + 4);
    for (uint32_t i = 0; i < n; i++) v.bin_mb[R32(pairs + i * 8) & 31] = int32_t(R32(pairs + i * 8 + 4));
}
// 600 mB unless 3D or a mix in or effect in buffer
float DefaultHeadroom(uint32_t flags) { return flags & 0x382010 ? 1.0f : Db(-600); }

Voice* Find(uint32_t obj) {
    auto it = g_voices.find(obj);
    return it == g_voices.end() ? nullptr : &it->second;
}

uint32_t NewBuffer(uint32_t desc, uint32_t out) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Start();
    uint32_t obj = mem::AllocSystem(0x40);
    std::memset(HostPtr(obj), 0, 0x40);
    Voice& v = g_voices[obj];
    v.obj = obj;
    // DSBUFFERDESC (XDK 5344 guest parser 0x15dc2f): +0 size, +4 flags, +8 bytes,
    // +12 format, +16 mix bins, +20 output buffer. A title may pool buffers with a
    // dummy format and no data (Speed Kings: PCM 1 ch, 188 Hz, 8 bits, 0 bytes) and
    // give each voice its real format/data later through SetFormat/SetBufferData,
    // so this line is the descriptor as created, not the sound that will play.
    uint32_t flags = R32(desc + 4), bytes = R32(desc + 8);
    ReadFormat(v, R32(desc + 12));
    SetBins(v, R32(desc + 16));
    v.is3d = flags & 0x10;  // DSBCAPS_CTRL3D
    v.headroom = DefaultHeadroom(flags);
    LOG_FIRST(64, "dsound: buffer %08X desc size %u flags %X bytes %u format %08X bins %08X, tag %X, %u ch, %u Hz, %u bits",
              obj, R32(desc), flags, bytes, R32(desc + 12), R32(desc + 16), v.tag, v.channels, v.rate, v.bits);
    if (bytes) {
        v.data = v.owned = mem::AllocContiguous(bytes, 0, 0xFFFFFFFF, 4);
        v.bytes = v.play_len = v.loop_len = bytes;
    }
    W32(out, obj);
    return 0;
}

float F32(uint32_t v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}

}  // namespace

// device

// DSOUND objects are the host's; .XTLID names linked exports that would still run console code on them
static void AuditExports() {
    static const uint32_t handled[] = {
        SYM(DirectSoundCreate), SYM(IDirectSound_Release), SYM(DirectSoundUseFullHRTF), SYM(DirectSoundUseLightHRTF),
        SYM(IDirectSound_GetSpeakerConfig),
        SYM(IDirectSound_SetEffectData), SYM(IDirectSound_EnableHeadphones), SYM(IDirectSound_SetMixBinHeadroom),
        SYM(IDirectSound_CommitDeferredSettings), SYM(IDirectSound_SetDopplerFactor), SYM(IDirectSound_SetRolloffFactor),
        SYM(IDirectSound_SetDistanceFactor), SYM(IDirectSound_SetVelocity), SYM(IDirectSound_SetI3DL2Listener),
        SYM(IDirectSound_SetPosition), SYM(IDirectSound_SetOrientation), SYM(IDirectSound_SynchPlayback), SYM(DirectSoundDoWork),
        SYM(IDirectSound_DownloadEffectsImage), SYM(IDirectSound_GetEffectData), SYM(IDirectSound_CommitEffectData),
        SYM(IDirectSound_GetOutputLevels), SYM(IDirectSoundBuffer_SetPlayRegion), SYM(IDirectSoundBuffer_SetAllParameters),
        SYM(IDirectSoundBuffer_SetFormat), SYM(IDirectSoundBuffer_SetOutputBuffer), SYM(IDirectSoundBuffer_SetRolloffCurve),
        SYM(IDirectSoundBuffer_StopEx),
        SYM(XAudioDownloadEffectsImage), SYM(DirectSoundCreateBuffer), SYM(IDirectSound_CreateSoundBuffer),
        SYM(IDirectSoundBuffer_Release), SYM(IDirectSoundBuffer_Unlock), SYM(IDirectSoundBuffer_SetBufferData),
        SYM(IDirectSoundBuffer_Play), SYM(IDirectSoundBuffer_Stop), SYM(IDirectSoundBuffer_Pause), SYM(IDirectSoundBuffer_SetLoopRegion),
        SYM(IDirectSoundBuffer_GetStatus), SYM(IDirectSoundBuffer_GetCurrentPosition), SYM(IDirectSoundBuffer_SetCurrentPosition),
        SYM(IDirectSoundBuffer_Lock), SYM(IDirectSoundBuffer_SetVolume), SYM(IDirectSoundBuffer_SetFrequency),
        SYM(IDirectSoundBuffer_SetFilter), SYM(IDirectSoundBuffer_SetHeadroom), SYM(IDirectSoundBuffer_SetMixBinVolumes),
        SYM(IDirectSoundBuffer_SetMixBins), SYM(IDirectSoundBuffer_SetMaxDistance), SYM(IDirectSoundBuffer_SetMinDistance),
        SYM(IDirectSoundBuffer_SetPosition), SYM(IDirectSoundBuffer_SetVelocity), SYM(IDirectSoundBuffer_SetI3DL2Source),
        SYM(DirectSoundCreateStream), SYM(CDirectSoundStream_AddRef), SYM(CDirectSoundStream_SetFormat),
        SYM(CDirectSoundStream_Release), SYM(CDirectSoundStream_GetInfo), SYM(CDirectSoundStream_GetStatus),
        SYM(CDirectSoundStream_Process), SYM(CDirectSoundStream_Discontinuity), SYM(CDirectSoundStream_Flush),
        SYM(CDirectSoundStream_FlushEx), SYM(CDirectSoundStream_Pause), SYM(CDirectSoundStream_SetVolume),
        SYM(CDirectSoundStream_SetFrequency), SYM(CDirectSoundStream_SetFilter), SYM(CDirectSoundStream_SetHeadroom),
        SYM(CDirectSoundStream_SetMixBinVolumes), SYM(CDirectSoundStream_SetMixBins), SYM(CDirectSoundStream_SetMaxDistance),
        SYM(CDirectSoundStream_SetMinDistance), SYM(CDirectSoundStream_SetPosition), SYM(CDirectSoundStream_SetVelocity),
        SYM(CDirectSoundStream_SetI3DL2Source), SYM(IDirectSoundStream_SetEG)};
    std::string left;
    // the library's own section: the WMA decoder shares the export ids and touches no DSOUND object
    uint32_t lo = 0, hi = 0;
    for (auto& s : g_image->sections)
        if (SYM(DirectSoundCreate) - s.va < s.vsize) lo = s.va, hi = s.va + s.vsize;
    for (auto& s : g_image->sections)
        for (uint32_t o = 0; s.name == ".XTLID" && o + 8 <= std::min(s.vsize, s.rsize); o += 8) {
            uint32_t id = g_image->U32(s.raw + o), va = g_image->U32(s.raw + o + 4);
            auto done = [&](uint32_t f) { return std::find(std::begin(handled), std::end(handled), f) != std::end(handled); };
            // a jmp to a host version is covered by it
            if (id >> 16 != 0xB || va < lo || va >= hi || !dispatch::Find(va) || done(va) ||  // 0xB: DSOUND's library id
                (G<uint8_t>(va) == 0xE9 && done(va + 5 + R32(va + 1))))
                continue;
            char b[24];
            std::snprintf(b, sizeof b, " %05X at %08X", id, va);
            left += b;
        }
    if (!left.empty()) LOGW("dsound: exports running their original code:%s", left.c_str());
}

HLE_STDCALL(DirectSoundCreate, 3) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Start();
    if (!g_ds) {
        AuditExports();
        g_ds = mem::AllocSystem(0x40);
        std::memset(HostPtr(g_ds), 0, 0x40);
    }
    W32(a[1], g_ds);
    return 0;
}
HLE_STDCALL(IDirectSound_Release, 1) { return 0; }
HLE_STDCALL(DirectSoundUseFullHRTF, 0) { return 0; }
HLE_STDCALL(DirectSoundUseLightHRTF, 0) { return 0; }
HLE_STDCALL(IDirectSound_GetSpeakerConfig, 2) {
    W32(a[1], 0);  // DSSPEAKER_STEREO
    return 0;
}
HLE_STDCALL(IDirectSound_SetEffectData, 6) { return 0; }
HLE_STDCALL(IDirectSound_EnableHeadphones, 2) { return 0; }
HLE_STDCALL(IDirectSound_SetMixBinHeadroom, 3) { return 0; }
HLE_STDCALL(IDirectSound_CommitDeferredSettings, 1) { return 0; }
HLE_STDCALL(IDirectSound_SetDopplerFactor, 3) { return 0; }
HLE_STDCALL(IDirectSound_SetRolloffFactor, 3) { return 0; }
HLE_STDCALL(IDirectSound_SetDistanceFactor, 3) { return 0; }
HLE_STDCALL(IDirectSound_SetVelocity, 5) { return 0; }
HLE_STDCALL(IDirectSound_SetI3DL2Listener, 3) { return 0; }
HLE_STDCALL(IDirectSound_SetPosition, 5) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    for (int i = 0; i < 3; i++) g_listener[i] = F32(a[1 + i]);
    return 0;
}
HLE_STDCALL(IDirectSound_SetOrientation, 8) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    for (int i = 0; i < 3; i++) {
        g_front[i] = F32(a[1 + i]);
        g_top[i] = F32(a[4 + i]);
    }
    return 0;
}
HLE_STDCALL(DirectSoundDoWork, 0) {
    g_pumped = NowMs();
    std::vector<Done> done;
    {
        std::lock_guard<std::recursive_mutex> lock(g_lock);
        done.assign(g_done.begin(), g_done.end());
        g_done.clear();
    }
    Run(ctx, done);
    return 0;
}
// starts together every voice played or unpaused with the synch playback flag
HLE_STDCALL(IDirectSound_SynchPlayback, 1) {
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    for (auto& [obj, v] : g_voices) v.sync = false;
    return 0;
}

// Effects run on the console's DSP and are not reproduced.
// the descriptor keeps the image's effect list so the title finds its indices, every segment points at zeroed memory
static uint32_t EffectsDesc(const std::vector<uint8_t>& img, const char* name) {
    XDK_REQUIRE("dsound", XDK_KEY(EffectsImage_Skip0), XDK_KEY(EffectsImage_Skip1), XDK_KEY(EffectsImage_Desc));
    auto u32 = [&](size_t o) { uint32_t v = 0; if (o + 4 <= img.size()) std::memcpy(&v, &img[o], 4); return v; };
    size_t t = XDK_EffectsImage_Desc + size_t(u32(XDK_EffectsImage_Skip0) + u32(XDK_EffectsImage_Skip1)) * 4;
    uint32_t count = std::min<uint32_t>(u32(t), 64);
    LOGI("dsound: effects image %s, %u effects", name, count);
    uint32_t desc = mem::AllocSystem(8 + std::max(count, 1u) * 32);
    W32(desc, count);
    W32(desc + 4, u32(t + 4));
    for (uint32_t i = 0; i < count; i++) {
        size_t m = t + 8 + i * 32;
        uint32_t d = desc + 8 + i * 32;
        for (int k = 0; k < 4; k++) {
            uint32_t size = u32(m + k * 8 + 4);
            uint32_t seg = mem::AllocSystem(std::max(size, 0x40u));
            std::memset(HostPtr(seg), 0, std::max(size, 0x40u));
            W32(d + k * 8, seg);
            W32(d + k * 8 + 4, size);
        }
    }
    return desc;
}

HLE_STDCALL(XAudioDownloadEffectsImage, 4) {
    std::string name = ReadCString(a[0]);
    std::vector<uint8_t> img;
    if (a[2] & 1) {
        for (auto& sec : g_image->sections)
            if (sec.name == name) img.assign(static_cast<uint8_t*>(HostPtr(sec.va)), static_cast<uint8_t*>(HostPtr(sec.va)) + sec.vsize);
    } else {
        ReadGameFile(name, img);
    }
    uint32_t desc = EffectsDesc(img, name.c_str());
    if (a[3]) W32(a[3], desc);
    return 0;
}

// (this, image, size, location, descriptor out): the title loaded the image itself
HLE_STDCALL(IDirectSound_DownloadEffectsImage, 5) {
    std::vector<uint8_t> img(static_cast<uint8_t*>(HostPtr(a[1])), static_cast<uint8_t*>(HostPtr(a[1])) + a[2]);
    uint32_t desc = EffectsDesc(img, "from memory");
    if (a[4]) W32(a[4], desc);
    return 0;
}
// (this, effect, offset, data, size): SetEffectData keeps nothing, so effect memory reads as zero
HLE_STDCALL(IDirectSound_GetEffectData, 5) {
    if (a[3]) std::memset(HostPtr(a[3]), 0, a[4]);
    return 0;
}
HLE_STDCALL(IDirectSound_CommitEffectData, 1) { return 0; }
// (this, DSOUTPUTLEVELS out, reset peaks): 16 dwords of meters, silent
HLE_STDCALL(IDirectSound_GetOutputLevels, 3) {
    if (a[1]) std::memset(HostPtr(a[1]), 0, 64);
    return 0;
}

// buffers

HLE_STDCALL(DirectSoundCreateBuffer, 2) { return NewBuffer(a[0], a[1]); }
HLE_STDCALL(IDirectSound_CreateSoundBuffer, 4) { return NewBuffer(a[1], a[2]); }

#define BUFFER(name, nargs)                                 \
    static uint32_t buf_##name(Voice& v, const Args& a);    \
    HLE_STDCALL(IDirectSoundBuffer_##name, nargs) {         \
        std::lock_guard<std::recursive_mutex> lock(g_lock); \
        Voice* v = Find(a[0]);                              \
        return v ? buf_##name(*v, a) : 0x80004005u;         \
    }                                                       \
    static uint32_t buf_##name([[maybe_unused]] Voice& v, [[maybe_unused]] const Args& a)

BUFFER(Release, 1) {
    if (--v.refs > 0) return uint32_t(v.refs);
    if (v.owned) mem::FreeContiguous(v.owned);
    uint32_t obj = v.obj;
    g_voices.erase(obj);
    mem::FreeSystem(obj);
    return 0;
}
BUFFER(Unlock, 5) { return 0; }
BUFFER(SetBufferData, 3) {
    if (a[1] == v.data && a[2] == v.bytes) return 0;
    // the library frees its own memory, and makes it again for a size with no data
    if (v.owned && v.owned != a[1]) {
        mem::FreeContiguous(v.owned);
        v.owned = 0;
    }
    v.data = a[1];
    if (!a[1] && a[2]) v.data = v.owned = mem::AllocContiguous(a[2], 0, 0xFFFFFFFF, 4);
    v.bytes = v.play_len = v.loop_len = a[2];
    v.play_start = v.loop_start = 0;
    v.pos = 0;
    v.block = -1;
    v.step_prev = 0;
    LOG_FIRST(64, "dsound: buffer %08X data %08X, %u bytes", v.obj, v.data, v.bytes);
    return 0;
}
BUFFER(Play, 4) {
    v.playing = true;
    v.looping = a[3] & 1;
    if (a[3] & 2) v.pos = 0;
    v.sync = a[3] & 4;
    // what actually plays, for the next device log: the descriptor line at
    // creation is a pooled dummy, and engine pitch/volume/loop questions
    // cannot be answered without the values in force at Play
    LOG_FIRST(96, "dsound: play %08X rate %u freq %u ch %u vol %.3f head %.3f bins %u (%u %u) 3d %d "
                  "play %u+%u loop %u+%u flags %X",
              v.obj, v.rate, v.freq, v.channels, v.volume, v.headroom, v.nbins, v.bin[0], v.bin[1], int(v.is3d),
              v.play_start, v.play_len, v.loop_start, v.loop_len, a[3]);
    return 0;
}
BUFFER(Stop, 1) {
    v.playing = false;
    return 0;
}
// (this, pause): 0 resumes, nonzero pauses (guest impl 0x163C65 takes modes 0/1/2)
BUFFER(Pause, 2) {
    v.paused = a[1] != 0;
    return 0;
}
// (this, time low, time high, flags): stops now, the release envelope is not reproduced
BUFFER(StopEx, 4) {
    v.playing = false;
    return 0;
}
// (this, start, length) in bytes, 0 length plays to the end. The loop becomes the whole region.
BUFFER(SetPlayRegion, 3) {
    if (a[1] > v.bytes || a[2] > v.bytes - a[1]) return 0x88780032u;  // DSERR_INVALIDCALL
    v.play_start = a[1];
    v.play_len = v.loop_len = a[2] ? a[2] : v.bytes - a[1];
    v.loop_start = 0;
    v.pos = 0;
    v.block = -1;
    return 0;
}
BUFFER(SetLoopRegion, 3) {
    if (a[1] > v.play_len || a[2] > v.play_len - a[1]) return 0x88780032u;
    v.loop_start = a[1];
    v.loop_len = a[2] ? a[2] : v.play_len - a[1];
    return 0;
}
BUFFER(GetStatus, 2) {
    W32(a[1], (v.playing ? 1u : 0u) | (v.playing && v.looping ? 4u : 0u));  // DSBSTATUS_PLAYING, DSBSTATUS_LOOPING
    return 0;
}
BUFFER(GetCurrentPosition, 3) {
    uint32_t p = BytesOf(v, uint32_t(v.pos));
    if (a[1]) W32(a[1], p);
    if (a[2]) W32(a[2], v.play_len ? (p + BytesOf(v, 64 * 4)) % v.play_len : 0);
    return 0;
}
BUFFER(SetCurrentPosition, 2) {
    v.pos = FramesOf(v, a[1]);
    return 0;
}
BUFFER(Lock, 8) {
    uint32_t off = a[1], n = a[2];
    if (a[7] & 1) n = v.bytes;  // DSBLOCK_ENTIREBUFFER
    if (!v.bytes) return 0x80004005u;  // E_FAIL
    off %= v.bytes;
    uint32_t first = std::min(n, v.bytes - off);
    W32(a[3], v.data + off);
    W32(a[4], first);
    if (a[5]) W32(a[5], n > first ? v.data : 0);
    if (a[6]) W32(a[6], n > first ? n - first : 0);
    return 0;
}
BUFFER(SetVolume, 2) {
    v.volume = Db(int32_t(a[1]));
    g_vol_updates++;
    return 0;
}
BUFFER(SetFrequency, 2) {
    v.freq = a[1];
    g_freq_updates++;
    return 0;
}
BUFFER(SetFilter, 2) { return 0; }
BUFFER(SetHeadroom, 2) {
    v.headroom = Db(-int32_t(a[1]));
    return 0;
}
BUFFER(SetMixBinVolumes, 2) {
    SetBinVolumes(v, a[1]);
    return 0;
}
BUFFER(SetMixBins, 2) {
    SetBins(v, a[1]);
    return 0;
}
BUFFER(SetMaxDistance, 3) {
    v.max_dist = F32(a[1]);
    return 0;
}
BUFFER(SetMinDistance, 3) {
    v.min_dist = F32(a[1]);
    return 0;
}
BUFFER(SetPosition, 5) {
    for (int i = 0; i < 3; i++) v.p[i] = F32(a[1 + i]);
    return 0;
}
BUFFER(SetVelocity, 5) { return 0; }
BUFFER(SetI3DL2Source, 3) { return 0; }
// (this, DS3DBUFFER, apply): position at +4, distances at +0x34 and +0x38, mode at +0x3C
BUFFER(SetAllParameters, 3) {
    for (int i = 0; i < 3; i++) v.p[i] = F32(R32(a[1] + 4 + i * 4));
    v.min_dist = F32(R32(a[1] + 0x34));
    v.max_dist = F32(R32(a[1] + 0x38));
    v.mode = R32(a[1] + 0x3C);
    return 0;
}
// (this, points, count, apply)
BUFFER(SetRolloffCurve, 4) {
    v.curve.clear();
    for (uint32_t i = 0; a[1] && i < std::min<uint32_t>(a[2], 64); i++) v.curve.push_back(F32(R32(a[1] + i * 4)));
    return 0;
}
BUFFER(SetOutputBuffer, 2) { return 0; }  // the voice keeps its own mix bins
BUFFER(SetFormat, 2) {
    ReadFormat(v, a[1]);
    v.freq = 0;
    v.step_prev = 0;
    v.block = -1;
    // the real format of a pooled buffer arrives here, not in its descriptor
    LOG_FIRST(64, "dsound: buffer %08X format tag %X, %u ch, %u Hz, %u bits, align %u, %u bytes", v.obj, v.tag,
              v.channels, v.rate, v.bits, v.align, v.bytes);
    return 0;
}

// streams, the object carries the XDK's own vtable

HLE_STDCALL(DirectSoundCreateStream, 2) {
    XDK_REQUIRE("dsound", XDK_KEY(CDirectSoundStream_Vtable), XDK_KEY(CDirectSoundStream_Vtable2),
                XDK_DATA(DSound_StreamVtable), XDK_DATA(DSound_StreamVtable2));
    std::lock_guard<std::recursive_mutex> lock(g_lock);
    Start();
    uint32_t desc = a[0];
    uint32_t obj = mem::AllocSystem(0x80);
    std::memset(HostPtr(obj), 0, 0x80);
    W32(obj + XDK_CDirectSoundStream_Vtable, kStreamVtable);
    W32(obj + XDK_CDirectSoundStream_Vtable2, kStreamVtable2);
    Voice& v = g_voices[obj];
    v.obj = obj;
    v.stream = true;
    uint32_t flags = R32(desc);
    v.max_packets = std::max<uint32_t>(R32(desc + 4), 1);
    ReadFormat(v, R32(desc + 8));
    v.callback = R32(desc + 12);
    v.context = R32(desc + 16);
    SetBins(v, R32(desc + 20));
    v.is3d = flags & 0x10;  // DSBCAPS_CTRL3D
    v.headroom = DefaultHeadroom(flags);
    W32(a[1], obj);
    // THPS4 diagnosis (BOOTSTRAP section 31): the music hunt needs the stream surface in
    // the log - what format a stream is created with and whether packets ever flow
    LOGI("dsound: stream %08X created, tag %X, %u ch, %u Hz, max %u packets, flags %X head %.3f vol %.3f bins %u",
         obj, v.tag, v.channels, v.rate, v.max_packets, flags, v.headroom, v.volume, v.nbins);
    return 0;
}

#define STREAM(name, nargs)                                     \
    static uint32_t str_##name(Voice& v, const Args& a);        \
    HLE_STDCALL(CDirectSoundStream_##name, nargs) {             \
        uint32_t r;                                             \
        std::vector<Done> flushed;                              \
        {                                                       \
            std::lock_guard<std::recursive_mutex> lock(g_lock); \
            Voice* v = Find(a[0]);                              \
            r = v ? str_##name(*v, a) : 0x80004005u;            \
            flushed.swap(t_flushed);                            \
        }                                                       \
        Run(ctx, flushed);                                      \
        return r;                                               \
    }                                                           \
    static uint32_t str_##name([[maybe_unused]] Voice& v, [[maybe_unused]] const Args& a)

// the stream's callbacks still queued and those of its flushed packets, in order, go to the calling thread
static void FlushStream(Voice& v) {
    for (auto& pk : v.packets) Complete(v, pk, kFlushed);
    v.packets.clear();
    v.pos = 0;
    for (auto it = g_done.begin(); it != g_done.end();) {
        if (it->voice != v.obj) {
            ++it;
            continue;
        }
        t_flushed.push_back(*it);
        it = g_done.erase(it);
    }
    Deactivate(v);
}

STREAM(AddRef, 1) { return uint32_t(++v.refs); }
STREAM(SetFormat, 2) {
    FlushStream(v);
    ReadFormat(v, a[1]);
    v.freq = 0;  // the XDK sets the pitch back to the new format's own rate
    v.step_prev = 0;
    v.block = -1;
    return 0;
}
STREAM(Release, 1) {
    if (--v.refs > 0) return uint32_t(v.refs);
    FlushStream(v);
    uint32_t obj = v.obj;
    g_voices.erase(obj);
    mem::FreeSystem(obj);
    return 0;
}
STREAM(GetInfo, 2) {
    uint32_t info = a[1];
    W32(info, 0x3);  // fixed sample size, fixed packet alignment
    W32(info + 4, v.tag == 0x69 ? 36u * v.channels : v.align);
    W32(info + 8, 0);
    W32(info + 12, 0);
    return 0;
}
STREAM(GetStatus, 2) {
    W32(a[1], v.packets.size() < v.max_packets ? 1u : 0u);  // XMEDIASTATUS_ACCEPT_INPUT
    return 0;
}
STREAM(Process, 3) {
    uint32_t in = a[1];
    if (!in) return 0;
    LOG_FIRST(48, "dsound: stream %08X fed a packet, %u queued", v.obj, uint32_t(v.packets.size()) + 1);
    Packet pk{R32(in), R32(in + 4), R32(in + 8), R32(in + 12), R32(in + 16)};
    if (pk.completed_ptr) W32(pk.completed_ptr, 0);
    if (pk.status_ptr) W32(pk.status_ptr, kPacketPending);
    v.packets.push_back(pk);
    v.active = true;
    v.ending = false;
    return 0;
}
STREAM(Discontinuity, 1) {
    if (!v.packets.empty()) v.ending = true;
    else if (v.active) FlushStream(v);
    return 0;
}
STREAM(Flush, 1) {
    FlushStream(v);
    return 0;
}
STREAM(FlushEx, 4) {
    if (a[3] && !v.active) return 0;
    FlushStream(v);
    return 0;
}
STREAM(Pause, 2) {
    v.paused = a[1] == 1;
    v.sync = a[1] == 2;
    LOG_FIRST(16, "dsound: stream %08X pause %u", v.obj, a[1]);
    return 0;
}
STREAM(SetVolume, 2) {
    v.volume = Db(int32_t(a[1]));
    g_vol_updates++;
    LOG_FIRST(16, "dsound: stream %08X volume %d", v.obj, int32_t(a[1]));
    return 0;
}
STREAM(SetFrequency, 2) {
    v.freq = a[1];
    g_freq_updates++;
    return 0;
}
STREAM(SetFilter, 2) { return 0; }
// the library's own writes voice registers a host stream does not have; envelopes are not played
HLE_STDCALL(IDirectSoundStream_SetEG, 2) { return 0; }
STREAM(SetHeadroom, 2) {
    v.headroom = Db(-int32_t(a[1]));
    return 0;
}
STREAM(SetMixBinVolumes, 2) {
    SetBinVolumes(v, a[1]);
    return 0;
}
STREAM(SetMixBins, 2) {
    SetBins(v, a[1]);
    return 0;
}
STREAM(SetMaxDistance, 3) {
    v.max_dist = F32(a[1]);
    return 0;
}
STREAM(SetMinDistance, 3) {
    v.min_dist = F32(a[1]);
    return 0;
}
STREAM(SetPosition, 5) {
    for (int i = 0; i < 3; i++) v.p[i] = F32(a[1 + i]);
    return 0;
}
STREAM(SetVelocity, 5) { return 0; }
STREAM(SetI3DL2Source, 3) { return 0; }
