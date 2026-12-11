#include "vehicle.hpp"
#include <cassert>
#include <cmath>
int main(){
 gts2::Vehicle v; gts2::Input in; in.gear=1; in.clutch=true;
 for(int i=0;i<50;++i) v.step(in,.02);
 in.clutch=false; in.throttle=.7; in.steering=.5;
 for(int i=0;i<300;++i) v.step(in,.02);
 assert(v.telemetry().speed_mps>0);
 assert(v.telemetry().yaw>0);
 assert(v.telemetry().rpm>=650);
 in.throttle=0; in.brake=1;
 for(int i=0;i<200;++i) v.step(in,.02);
 assert(std::isfinite(v.telemetry().speed_mps));
}
