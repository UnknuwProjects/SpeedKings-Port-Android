#pragma once

// Pure logic of the one-line FPS meter (common/meter.cpp draws it):
// which segments the bar carries, in which order, with what text, and
// the small maths behind the ECG trace and the fit-to-width scaling.
// No ImGui and no Android here, so the host test compiles this header
// alone. A reading the phone would not give arrives as -1 and its
// segment simply does not exist - the bar never shows a made-up
// figure in its place.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace game::meter {

inline constexpr const char* kWatermarkText = "Port by - UnknuwProjects";

// the player's per-item switches (common/options.h), gathered
struct Items {
    bool fps = true;
    bool avg = true;
    bool ms = true;
    bool graph = true;  // the ECG trace, inline in the bar
    bool gpu = true;    // load % and temperature, one segment
    bool cpu = true;
    bool soc = true;
    bool ram = true;
    bool bat = true;
};

// one reading of everything the bar can show; -1 = not available
struct Values {
    double fps = 0;      // guest frames shown per second (renderer)
    double avg = 0;      // rolling mean of fps over the last seconds
    int gpu_load = -1;   // percent: vendor counter, else renderer busy share
    float gpu_temp = -1; // degrees C, GPU thermal zone
    int cpu_load = -1;   // percent: /proc/stat, else clock ratio
    float soc_temp = -1; // degrees C, CPU/SoC thermal zone
    int ram_pct = -1;    // percent of device memory in use
    float bat_temp = -1; // degrees C, battery broadcast
};

enum class Kind { kFps, kNormal, kGraph, kWatermark };

struct Segment {
    Kind kind;
    std::string text;  // empty for the graph, whose width is pixels
};

// The watermark rides on the FPS meter (Connor 2026-12-21): meter
// off hides it in both MERGE and PISAH; the panel keeps only the
// MERGE|PISAH choice, no watermark on/off switch.
inline bool WatermarkVisible(bool show_fps) { return show_fps; }

inline bool PercentOk(int v) { return v >= 0 && v <= 100; }
inline bool TempOk(float v) { return v > 0.0f && v < 120.0f; }

// average frame time of the measured rate; 0 when there is no rate yet
inline double FrameMs(double fps) { return fps > 0.5 ? 1000.0 / fps : 0.0; }

// The bar's segments in display order: FPS | AVG | ms | ECG |
// GPU % temp | CPU % | SoC temp | RAM % | BAT temp, with the
// watermark last when it merges into the bar. A switched-off or
// unavailable item leaves no segment and no dangling separator
// (separators are the drawer's business, between segments).
inline std::vector<Segment> BuildSegments(const Items& on, const Values& v,
                                          bool watermark_merged) {
    std::vector<Segment> out;
    char buf[64];
    if (on.fps && v.fps > 0.5) {
        std::snprintf(buf, sizeof(buf), "%.0f FPS", v.fps);
        out.push_back({Kind::kFps, buf});
    }
    if (on.avg && v.avg > 0.5) {
        std::snprintf(buf, sizeof(buf), "AVG %.0f", v.avg);
        out.push_back({Kind::kNormal, buf});
    }
    if (on.ms && FrameMs(v.fps) > 0) {
        std::snprintf(buf, sizeof(buf), "%.1f ms", FrameMs(v.fps));
        out.push_back({Kind::kNormal, buf});
    }
    if (on.graph) out.push_back({Kind::kGraph, ""});
    if (on.gpu && (PercentOk(v.gpu_load) || TempOk(v.gpu_temp))) {
        if (PercentOk(v.gpu_load) && TempOk(v.gpu_temp))
            std::snprintf(buf, sizeof(buf), "GPU %d%% %.0f\xC2\xB0"
                                            "C",
                          v.gpu_load, double(v.gpu_temp));
        else if (PercentOk(v.gpu_load))
            std::snprintf(buf, sizeof(buf), "GPU %d%%", v.gpu_load);
        else
            std::snprintf(buf, sizeof(buf), "GPU %.0f\xC2\xB0"
                                            "C",
                          double(v.gpu_temp));
        out.push_back({Kind::kNormal, buf});
    }
    if (on.cpu && PercentOk(v.cpu_load)) {
        std::snprintf(buf, sizeof(buf), "CPU %d%%", v.cpu_load);
        out.push_back({Kind::kNormal, buf});
    }
    if (on.soc && TempOk(v.soc_temp)) {
        std::snprintf(buf, sizeof(buf), "SoC %.0f\xC2\xB0"
                                        "C",
                      double(v.soc_temp));
        out.push_back({Kind::kNormal, buf});
    }
    if (on.ram && PercentOk(v.ram_pct)) {
        std::snprintf(buf, sizeof(buf), "RAM %d%%", v.ram_pct);
        out.push_back({Kind::kNormal, buf});
    }
    if (on.bat && TempOk(v.bat_temp)) {
        std::snprintf(buf, sizeof(buf), "BAT %.0f\xC2\xB0"
                                        "C",
                      double(v.bat_temp));
        out.push_back({Kind::kNormal, buf});
    }
    if (watermark_merged) out.push_back({Kind::kWatermark, kWatermarkText});
    return out;
}

// Rolling mean of the renderer's half-second FPS windows: one sample
// per window, the mean covers the last kSamples windows (~12 s).
// Samples are time-gated by the caller; a stale or zero rate is not
// a sample.
struct RollingAvg {
    static constexpr int kSamples = 24;
    double ring[kSamples] = {};
    int n = 0, head = 0;
    void Push(double fps) {
        if (!(fps > 0.5) || fps > 1000) return;
        ring[head] = fps;
        head = (head + 1) % kSamples;
        if (n < kSamples) n++;
    }
    double Mean(double fallback) const {
        if (!n) return fallback;
        double sum = 0;
        for (int i = 0; i < n; i++) sum += ring[i];
        return sum / n;
    }
};

// ECG trace: one point per presented frame from its real interval.
// 16.7 ms (60 FPS) sits mid-trace, 33.3 ms (30 FPS) at the bottom,
// a fast frame near the top; anything slower clamps to the bottom
// instead of leaving the pill.
inline float EcgY(float frame_ms, float top, float height) {
    float t = std::clamp(frame_ms / 33.333f, 0.0f, 1.0f);
    return top + height * t;
}

// A frame interval worth plotting: pauses, loading and the extra
// overlay presents are not frames and must not spike the trace.
inline bool EcgSampleOk(float frame_ms) {
    return frame_ms >= 4.0f && frame_ms <= 250.0f;
}

// Shrink the bar's text just enough to fit max_w: content_w is the
// text width at scale 1, fixed_w the part that does not scale with
// the font (the ECG trace and the pill padding). Never grows past
// the desired scale, never shrinks below the readable floor - a bar
// that still overflows at the floor is clipped by the screen edge
// rather than set in type nobody can read.
inline float FitScale(float desired, float content_w, float fixed_w,
                      float max_w) {
    if (content_w <= 0 || max_w <= fixed_w) return desired;
    float fit = (max_w - fixed_w) / content_w;
    return std::clamp(std::min(desired, fit), desired * 0.55f, desired);
}

// Where the separate watermark pill sits along the bottom edge:
// 0 left, 1 centre, 2 right, flush to the edge with only the small
// safe inset the caller passes. Returns the pill's left x.
inline float WatermarkX(int pos, float screen_w, float pill_w, float inset) {
    if (pos == 1) return (screen_w - pill_w) * 0.5f;
    if (pos == 2) return screen_w - pill_w - inset;
    return inset;
}

}  // namespace game::meter
