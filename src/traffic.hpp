#pragma once
#include <cmath>

namespace gts2 {
struct TrafficCar {
    double x;
    double z;
    double speed_mps;
    double yaw;
    bool braking;
    int model;
};

// Deterministic traffic shared by simulation and renderer.
// Positive lane travels toward +Z; negative lane travels toward -Z.
inline TrafficCar trafficCar(int index, int lane, double timeSeconds) {
    const double phase = static_cast<double>(index) * 1.713 + (lane < 0 ? 0.8 : 0.0);
    const double base = 100.0 + static_cast<double>(index) * 92.0;
    const double cruise = 15.5 + static_cast<double>((index * 7 + (lane < 0 ? 3 : 0)) % 9) * 1.15;
    const double wave = std::sin(timeSeconds * 0.19 + phase);
    const double brakingWave = std::sin(timeSeconds * 0.63 + phase * 1.7);
    const bool braking = brakingWave > 0.91;
    const double speed = cruise * (braking ? 0.66 : 1.0) + wave * 0.75;
    const double direction = lane < 0 ? -1.0 : 1.0;
    const double laneChange = std::sin(timeSeconds * 0.11 + phase) * 0.28;
    return {static_cast<double>(lane) * 3.35 + laneChange,
            base + direction * speed * timeSeconds,
            speed * direction,
            laneChange * 0.10,
            braking,
            (index % 4 + 4) % 4};
}
} // namespace gts2
