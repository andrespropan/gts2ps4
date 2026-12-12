#include "vehicle.hpp"
#include "traffic.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace gts2 {
namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kGravity = 9.80665;
constexpr double kAirDensity = 1.225;

double clamp(double value, double low, double high) {
    return std::max(low, std::min(value, high));
}

double gearRatio(int gear) {
    // Approximate heavy-truck 8-speed gearbox plus reverse.
    static const double forward[] = {0.0, 10.5, 7.2, 5.0, 3.7, 2.7, 2.0, 1.45, 1.0};
    if (gear == -1) return -9.2;
    if (gear < 1 || gear > 8) return 0.0;
    return forward[gear];
}

double torqueFactor(double rpm, double idle, double redline) {
    const double normalized = clamp((rpm - idle) / (redline - idle), 0.0, 1.0);
    // Broad low/mid-range diesel torque plateau, falling near the governor.
    if (normalized < 0.18) return 0.72 + normalized * 1.55;
    if (normalized < 0.68) return 1.0;
    return 1.0 - 0.38 * ((normalized - 0.68) / 0.32);
}
}

Vehicle::Vehicle(Config cfg) : cfg_(cfg) {
    if (cfg_.mass_kg <= 0.0 || cfg_.wheel_radius_m <= 0.0 ||
        cfg_.wheelbase_m <= 0.0 || cfg_.trailer_length_m <= 0.0 || cfg_.fuel_capacity_l <= 0.0 ||
        cfg_.idle_rpm <= 0.0 || cfg_.redline_rpm <= cfg_.idle_rpm ||
        cfg_.tyre_friction <= 0.0 || cfg_.road_half_width_m <= 0.0 ||
        cfg_.barrier_limit_m <= cfg_.road_half_width_m) {
        throw std::invalid_argument("invalid vehicle configuration");
    }
    state_.fuel_l = cfg_.fuel_capacity_l;
}

const Telemetry& Vehicle::step(const Input& in, double dt) {
    if (!(dt > 0.0 && dt <= 0.05)) {
        throw std::invalid_argument("dt must be in (0, 0.05]");
    }

    const double throttle = clamp(in.throttle, 0.0, 1.0);
    const double brake = clamp(in.brake, 0.0, 1.0);
    const double steering = clamp(in.steering, -1.0, 1.0);
    const int gear = in.gear < -1 ? -1 : (in.gear > 8 ? 8 : in.gear);
    const double ratio = gearRatio(gear);
    state_.gear = gear;
    state_.engine_running = in.engine_on && state_.fuel_l > 0.0;

    const double speed_abs = std::abs(state_.speed_mps);
    const double wheel_rpm = speed_abs / (2.0 * kPi * cfg_.wheel_radius_m) * 60.0;
    const double coupled_rpm = wheel_rpm * std::abs(ratio) * cfg_.final_drive;
    double target_rpm = cfg_.idle_rpm;

    if (state_.engine_running) {
        if (in.clutch || gear == 0) {
            target_rpm += throttle * (cfg_.redline_rpm - cfg_.idle_rpm);
        } else {
            target_rpm = std::max(cfg_.idle_rpm, coupled_rpm);
            // A little throttle response remains while the clutch is slipping.
            target_rpm = target_rpm * 0.88 +
                (cfg_.idle_rpm + throttle * (cfg_.redline_rpm - cfg_.idle_rpm)) * 0.12;
        }
    }
    state_.rpm += (target_rpm - state_.rpm) * clamp((in.clutch ? 2.8 : 6.5) * dt, 0.0, 1.0);
    state_.rpm = clamp(state_.rpm, cfg_.idle_rpm, cfg_.redline_rpm);
    if (!state_.engine_running) state_.rpm = std::max(0.0, state_.rpm - 1800.0 * dt);

    const double torque = state_.engine_running
        ? cfg_.max_torque_nm * torqueFactor(state_.rpm, cfg_.idle_rpm, cfg_.redline_rpm)
            * throttle * (1.0 - state_.damage * 0.65)
        : 0.0;
    const double driveline_efficiency = 0.86;
    double drive_force = 0.0;
    if (!in.clutch && gear != 0 && state_.engine_running) {
        drive_force = torque * std::abs(ratio) * cfg_.final_drive *
            driveline_efficiency / cfg_.wheel_radius_m;
        if (gear < 0) drive_force = -drive_force;
    }

    // Weather cycle: dry, rainfall ramp-up/down, then a short period of standing water.
    const double weatherPhase = std::fmod(state_.traffic_time_s, 360.0);
    if (weatherPhase < 90.0) state_.road_wetness = 0.0;
    else if (weatherPhase < 135.0) state_.road_wetness = (weatherPhase - 90.0) / 45.0;
    else if (weatherPhase < 180.0) state_.road_wetness = 1.0 - (weatherPhase - 135.0) / 45.0;
    else if (weatherPhase < 225.0) state_.road_wetness = 0.35 * (1.0 - (weatherPhase - 180.0) / 45.0);
    else state_.road_wetness = 0.0;
    const bool offroad = std::abs(state_.x) > cfg_.road_half_width_m;
    const double rolling = cfg_.rolling_resistance * cfg_.mass_kg * kGravity * (offroad ? 2.4 : 1.0);
    const double aerodynamic = 0.5 * kAirDensity * cfg_.drag_coefficient_area *
        state_.speed_mps * std::abs(state_.speed_mps);
    const double rolling_force = speed_abs > 0.08 ? rolling *
        (state_.speed_mps > 0.0 ? 1.0 : -1.0) : 0.0;
    const double brake_force_max = 82000.0 * brake + (in.handbrake ? 14000.0 : 0.0);
    const double brake_force = speed_abs > 0.02
        ? brake_force_max * (state_.speed_mps > 0.0 ? 1.0 : -1.0) : 0.0;

    // Limit tractive force to a simple tyre/road friction envelope.
    const double wetGrip = 1.0 - 0.34 * state_.road_wetness;
    const double traction_limit = cfg_.mass_kg * kGravity * cfg_.tyre_friction * wetGrip * (offroad ? 0.24 : 0.62);
    drive_force = clamp(drive_force, -traction_limit, traction_limit);
    double net_force = drive_force - rolling_force - aerodynamic - brake_force;
    if (speed_abs <= 0.02 && std::abs(net_force) < brake_force_max + rolling) net_force = 0.0;

    const double old_speed = state_.speed_mps;
    state_.speed_mps += (net_force / cfg_.mass_kg) * dt;
    if (old_speed * state_.speed_mps < 0.0 && (brake > 0.0 || in.handbrake)) {
        state_.speed_mps = 0.0;
    }
    state_.speed_mps = clamp(state_.speed_mps, -35.0, 45.0);

    const double speed_for_steering = state_.speed_mps;
    const double road_wheel_angle = steering * 0.48;
    const double yaw_rate = speed_for_steering / cfg_.wheelbase_m *
        std::tan(road_wheel_angle);
    // Damped suspension body response: braking/acceleration pitches the cab,
    // while cornering rolls the chassis. This is deliberately bounded.
    const double longitudinalAccel = net_force / cfg_.mass_kg;
    const double lateralAccel = speed_for_steering * yaw_rate;
    const double targetPitch = clamp(-longitudinalAccel * 0.010, -0.075, 0.075);
    const double targetRoll = clamp(lateralAccel * 0.014, -0.095, 0.095);
    const double suspensionBlend = clamp(dt * 4.2, 0.0, 1.0);
    state_.body_pitch_rad += (targetPitch - state_.body_pitch_rad) * suspensionBlend;
    state_.body_roll_rad += (targetRoll - state_.body_roll_rad) * suspensionBlend;
    state_.yaw += yaw_rate * dt;
    // Single-trailer yaw follows the tractor through the hitch; reverse motion naturally destabilizes it.
    const double articulation = std::atan2(std::sin(state_.yaw - state_.trailer_yaw),
                                            std::cos(state_.yaw - state_.trailer_yaw));
    const double trailer_yaw_rate = (state_.speed_mps / cfg_.trailer_length_m) * std::sin(articulation);
    state_.trailer_yaw += trailer_yaw_rate * dt;
    state_.articulation_rad = std::atan2(std::sin(state_.yaw - state_.trailer_yaw),
                                         std::cos(state_.yaw - state_.trailer_yaw));
    state_.x += std::sin(state_.yaw) * state_.speed_mps * dt;
    state_.z += std::cos(state_.yaw) * state_.speed_mps * dt;
    if (std::abs(state_.x) > cfg_.barrier_limit_m) {
        const double impact_speed = std::abs(state_.speed_mps);
        state_.x = std::copysign(cfg_.barrier_limit_m, state_.x);
        state_.speed_mps *= 0.12;
        state_.damage = clamp(state_.damage + std::min(0.25, impact_speed * 0.003), 0.0, 1.0);
    }
    // Sweep the tractor against the same moving traffic used by the renderer.
    state_.traffic_time_s += dt;
    for (int lane=-1; lane<=1; lane+=2) {
        const double direction = lane < 0 ? -1.0 : 1.0;
        const int centerIndex = static_cast<int>(std::floor(
            (state_.z - 100.0 - direction * 18.0 * state_.traffic_time_s) / 92.0));
        for (int i=centerIndex-3; i<=centerIndex+3; ++i) {
            const TrafficCar car = trafficCar(i,lane,state_.traffic_time_s);
            const double longitudinal = std::abs(state_.z - car.z);
            const double lateral = std::abs(state_.x - car.x);
            if (longitudinal < 3.9 && lateral < 2.35 &&
                std::abs(state_.speed_mps - car.speed_mps) > 1.0 &&
                std::abs(state_.z - last_traffic_hit_z_) > 7.0) {
                const double closing = std::abs(state_.speed_mps - car.speed_mps);
                state_.speed_mps *= 0.24;
                state_.damage = clamp(state_.damage + std::min(0.42, closing * 0.018), 0.0, 1.0);
                last_traffic_hit_z_ = state_.z;
                break;
            }
        }
    }
    state_.odometer_m += std::abs(state_.speed_mps) * dt;

    state_.engine_load = clamp(throttle * (in.clutch ? 0.18 : 0.35 + std::abs(ratio) / 14.0), 0.0, 1.0);
    const double fuel_rate_lph = state_.engine_running
        ? 1.8 + 34.0 * state_.engine_load * (0.65 + state_.rpm / cfg_.redline_rpm * 0.35)
        : 0.0;
    state_.fuel_l = std::max(0.0, state_.fuel_l - fuel_rate_lph * dt / 3600.0);

    const double heat = state_.engine_running
        ? 0.018 * state_.engine_load + 0.000003 * state_.rpm
        : -0.01;
    const double cooling = 0.0018 * (state_.engine_temp_c - 24.0) *
        (1.0 + speed_abs * 0.08);
    state_.engine_temp_c = clamp(state_.engine_temp_c + (heat - cooling) * dt * 60.0,
                                 20.0, 150.0);
    if (state_.engine_temp_c > 118.0) {
        state_.damage = clamp(state_.damage +
            (state_.engine_temp_c - 118.0) * 0.000002 * dt, 0.0, 1.0);
    }

    return state_;
}

void Vehicle::refuel(double litres) {
    if (litres > 0.0) state_.fuel_l = std::min(cfg_.fuel_capacity_l, state_.fuel_l + litres);
}

void Vehicle::repair(double amount) {
    if (amount > 0.0) state_.damage = std::max(0.0, state_.damage - amount);
}

bool Vehicle::restore(const Telemetry& saved) {
    if (!std::isfinite(saved.speed_mps) || !std::isfinite(saved.rpm) ||
        !std::isfinite(saved.x) || !std::isfinite(saved.z) ||
        !std::isfinite(saved.yaw) || !std::isfinite(saved.trailer_yaw) ||
        !std::isfinite(saved.fuel_l) || !std::isfinite(saved.engine_temp_c) ||
        !std::isfinite(saved.engine_load) || !std::isfinite(saved.odometer_m) ||
        !std::isfinite(saved.traffic_time_s) ||
        !std::isfinite(saved.body_pitch_rad) || !std::isfinite(saved.body_roll_rad) ||
        !std::isfinite(saved.damage) || saved.speed_mps < -35.0 || saved.speed_mps > 45.0 ||
        saved.rpm < 0.0 || saved.rpm > cfg_.redline_rpm ||
        saved.fuel_l < 0.0 || saved.fuel_l > cfg_.fuel_capacity_l ||
        saved.engine_temp_c < 20.0 || saved.engine_temp_c > 150.0 ||
        saved.engine_load < 0.0 || saved.engine_load > 1.0 ||
        saved.odometer_m < 0.0 || saved.traffic_time_s < 0.0 || saved.damage < 0.0 || saved.damage > 1.0 ||
        std::abs(saved.body_pitch_rad) > 0.15 || std::abs(saved.body_roll_rad) > 0.18 ||
        saved.gear < -1 || saved.gear > 8) return false;
    state_ = saved;
    state_.road_wetness = 0.0;
    last_traffic_hit_z_ = -1000000.0;
    return true;
}

} // namespace gts2
