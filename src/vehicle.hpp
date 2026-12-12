#pragma once

namespace gts2 {

struct Input {
    double throttle = 0.0;
    double brake = 0.0;
    double steering = 0.0;
    int gear = 1;                 // -1 reverse, 0 neutral, 1..8 forward
    bool clutch = true;           // true = disengaged
    bool handbrake = false;
    bool engine_on = true;
};

struct Telemetry {
    double speed_mps = 0.0;       // signed: negative means reversing
    double rpm = 650.0;
    double x = 0.0;
    double z = 0.0;
    double yaw = 0.0;
    double trailer_yaw = 0.0;
    double articulation_rad = 0.0;
    double fuel_l = 300.0;
    double engine_temp_c = 78.0;
    double engine_load = 0.0;
    double odometer_m = 0.0;
    double traffic_time_s = 0.0;
    double road_wetness = 0.0;      // 0 dry, 1 fully wet; derived from the weather clock
    double body_pitch_rad = 0.0;     // suspension/body response to longitudinal acceleration
    double body_roll_rad = 0.0;      // suspension/body response to lateral acceleration
    double damage = 0.0;          // 0..1
    int gear = 0;
    bool engine_running = true;
};

struct Config {
    double mass_kg = 12500.0;
    double wheel_radius_m = 0.52;
    double max_torque_nm = 900.0;
    double idle_rpm = 650.0;
    double redline_rpm = 2600.0;
    double final_drive = 4.1;
    double wheelbase_m = 5.42;
    double trailer_length_m = 8.5;
    double front_track_m = 2.45;
    double fuel_capacity_l = 300.0;
    double drag_coefficient_area = 6.5;
    double rolling_resistance = 0.012;
    double tyre_friction = 0.72;
    double road_half_width_m = 7.0;
    double barrier_limit_m = 7.8;
};

class Vehicle {
public:
    explicit Vehicle(Config cfg = {});
    const Telemetry& step(const Input& in, double dt);
    const Telemetry& telemetry() const { return state_; }
    void refuel(double litres);
    void repair(double amount);
    bool restore(const Telemetry& saved);

private:
    Config cfg_;
    Telemetry state_;
    double last_traffic_hit_z_ = -1000000.0;
};

} // namespace gts2
