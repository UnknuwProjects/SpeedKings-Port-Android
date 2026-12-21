#pragma once
#include <algorithm>
#include <cmath>

// Gyro calibration (Connor 2026-12-21): phone flat on a surface,
// screen up, player confirms, then 3 seconds untouched. Any shift
// during those 3 seconds fails the calibration instead of storing
// a centre measured mid-move.
namespace game::gyrocal {

inline constexpr double kDuration = 3.0;

enum class Status { Running, Done, FailedMoved, FailedNotFlat };

struct Sampler {
    double start = 0;
    int n = 0;
    float sum_axis = 0;
    float first[3] = {0, 0, 0};
    float axis_min = 0, axis_max = 0;

    void Begin(double now) { *this = Sampler{}; start = now; }

    // raw: accelerometer m/s^2, screen up flat reads z ~ +9.81 with
    // x/y near 0. axis: the roll-axis value that becomes the centre.
    Status Add(double now, const float raw[3], float axis) {
        if (raw[2] < 7.5f || std::hypot(raw[0], raw[1]) > 3.5f)
            return Status::FailedNotFlat;
        if (n == 0) {
            first[0] = raw[0]; first[1] = raw[1]; first[2] = raw[2];
            axis_min = axis_max = axis;
        }
        float dx = raw[0] - first[0], dy = raw[1] - first[1],
              dz = raw[2] - first[2];
        axis_min = std::min(axis_min, axis);
        axis_max = std::max(axis_max, axis);
        if (std::sqrt(dx * dx + dy * dy + dz * dz) > 0.55f ||
            axis_max - axis_min > 0.40f)
            return Status::FailedMoved;
        n++;
        sum_axis += axis;
        return now - start >= kDuration ? Status::Done : Status::Running;
    }

    float Centre() const { return n ? sum_axis / float(n) : 0.0f; }
    double Progress(double now) const {
        return std::clamp((now - start) / kDuration, 0.0, 1.0);
    }
};

}  // namespace game::gyrocal
