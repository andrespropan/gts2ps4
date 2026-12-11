#include <time.h>
#include "vehicle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace gts2 {
namespace { double clamp(double v,double lo,double hi){return std::max(lo,std::min(v,hi));} }
Vehicle::Vehicle(Config cfg):cfg_(cfg) {
 if(cfg_.mass_kg<=0 || cfg_.wheel_radius_m<=0 || cfg_.wheelbase_m<=0) throw std::invalid_argument("invalid vehicle dimensions");
}
const Telemetry& Vehicle::step(const Input& in,double dt) {
 if(!(dt>0 && dt<=.1)) throw std::invalid_argument("dt must be in (0, 0.1]");
 const double throttle=clamp(in.throttle,0,1), brake=clamp(in.brake,0,1);
 const double ratio = in.gear>0 ? (in.gear==1?10.5:in.gear==2?7.2:in.gear==3?5.0:3.7) : (in.gear<0?-9.0:0.0);
 state_.gear=in.gear;
 const double wheel_rpm=std::abs(state_.speed_mps)/(2.0*3.141592653589793*cfg_.wheel_radius_m)*60.0;
 const double coupled=wheel_rpm*std::abs(ratio)*cfg_.final_drive;
 const double target=in.clutch ? cfg_.idle_rpm+throttle*(cfg_.redline_rpm-cfg_.idle_rpm) : std::max(cfg_.idle_rpm,coupled);
 state_.rpm += (target-state_.rpm)*clamp((in.clutch?2.4:7.0)*dt,0,1);
 state_.rpm=clamp(state_.rpm,cfg_.idle_rpm,cfg_.redline_rpm);
 const double curve=state_.rpm>cfg_.redline_rpm*.68 ? 1.0-.38*(state_.rpm-cfg_.redline_rpm*.68)/(cfg_.redline_rpm*.32):1.0;
 const double torque=cfg_.max_torque_nm*curve*throttle;
 const double drive=(in.clutch||ratio==0)?0:torque*std::abs(ratio)*cfg_.final_drive/cfg_.wheel_radius_m;
 const double drag=.012*cfg_.mass_kg*9.81* (state_.speed_mps>=0?1:-1) + .5*1.225*6.5*state_.speed_mps*std::abs(state_.speed_mps);
 const double braking=brake*85000.0*(state_.speed_mps>=0?1:-1);
 const double acceleration=(drive-drag-braking)/cfg_.mass_kg;
 state_.speed_mps += acceleration*dt;
 if(state_.speed_mps<0) state_.speed_mps=0;
 const double steer=clamp(in.steering,-1,1)*.55;
 state_.yaw += state_.speed_mps/cfg_.wheelbase_m*std::tan(steer)*dt;
 state_.x += std::sin(state_.yaw)*state_.speed_mps*dt;
 state_.z += std::cos(state_.yaw)*state_.speed_mps*dt;
 state_.fuel_l=std::max(0.0,state_.fuel_l-32.0*throttle*dt/3600.0);
 return state_;
}
}
