#pragma once
namespace gts2 {
struct Input { double throttle=0, brake=0, steering=0; int gear=1; bool clutch=true; };
struct Telemetry { double speed_mps=0, rpm=650, x=0, z=0, yaw=0, fuel_l=300; int gear=0; };
struct Config {
 double mass_kg=12500, wheel_radius_m=.52, max_torque_nm=900;
 double idle_rpm=650, redline_rpm=2600, final_drive=4.1;
 double wheelbase_m=5.42, front_track_m=2.45;
};
class Vehicle {
 public:
  explicit Vehicle(Config cfg={});
  const Telemetry& step(const Input& in,double dt);
  const Telemetry& telemetry() const { return state_; }
 private:
  Config cfg_; Telemetry state_;
};
}
