#include "vehicle.hpp"
#include <iomanip>
#include <iostream>
int main(){
 gts2::Vehicle truck; gts2::Input in; in.gear=1; in.clutch=true;
 for(int i=0;i<100;++i) truck.step(in,.02);
 in.clutch=false; in.throttle=.55; in.steering=.35;
 for(int i=0;i<500;++i) truck.step(in,.02);
 const auto& t=truck.telemetry();
 std::cout<<std::fixed<<std::setprecision(2)
 <<"GTS2 reconstruction prototype\n"
 <<"T800 geometry (recovered): wheelbase 5.42 m, front track 2.45 m, 6x4\n"
 <<"Speed: "<<t.speed_mps*3.6<<" km/h | engine: "<<t.rpm<<" rpm\n"
 <<"Position: ("<<t.x<<", "<<t.z<<") m | yaw: "<<t.yaw<<" rad\n";
}
