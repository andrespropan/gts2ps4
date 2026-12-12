#include "vehicle.hpp"
#include "traffic.hpp"
#include <cassert>
#include <cmath>
#include <stdexcept>

int main() {
    gts2::Vehicle truck;
    gts2::Input input;
    input.gear = 1;
    input.clutch = true;
    for (int i = 0; i < 50; ++i) truck.step(input, 0.02);
    input.clutch = false;
    input.throttle = 0.72;
    input.steering = 0.45;
    for (int i = 0; i < 500; ++i) truck.step(input, 0.02);
    assert(truck.telemetry().speed_mps > 0.0);
    assert(truck.telemetry().yaw > 0.0);
    assert(truck.telemetry().articulation_rad > 0.0);
    assert(std::isfinite(truck.telemetry().body_pitch_rad));
    assert(std::isfinite(truck.telemetry().body_roll_rad));
    assert(truck.telemetry().trailer_yaw > 0.0);
    assert(truck.telemetry().rpm >= 650.0);
    assert(truck.telemetry().odometer_m > 0.0);
    assert(truck.telemetry().fuel_l < 300.0);

    input.throttle = 0.0;
    input.brake = 1.0;
    for (int i = 0; i < 500; ++i) truck.step(input, 0.02);
    assert(std::abs(truck.telemetry().speed_mps) < 0.05);

    // Reverse gear must move the truck backwards.
    input.brake = 0.0;
    input.gear = -1;
    input.throttle = 0.55;
    for (int i = 0; i < 300; ++i) truck.step(input, 0.02);
    assert(truck.telemetry().speed_mps < 0.0);

    // Fuel and repair service operations are bounded.
    truck.refuel(10000.0);
    assert(truck.telemetry().fuel_l <= 300.0);
    truck.repair(0.5);
    assert(truck.telemetry().damage >= 0.0);

    // The proving-ground barrier must stop the truck and record collision damage.
    gts2::Config crashConfig;
    crashConfig.road_half_width_m = 0.10;
    crashConfig.barrier_limit_m = 0.20;
    gts2::Vehicle crashTest(crashConfig);
    gts2::Input crashInput;
    crashInput.clutch = false;
    crashInput.gear = 1;
    crashInput.throttle = 1.0;
    crashInput.steering = 1.0;
    for (int i = 0; i < 1200; ++i) crashTest.step(crashInput, 0.02);
    assert(crashTest.telemetry().damage > 0.0);

    // Traffic advances independently in both directions and varies speed.
    const gts2::TrafficCar sameLane0 = gts2::trafficCar(0,1,0.0);
    const gts2::TrafficCar sameLane10 = gts2::trafficCar(0,1,10.0);
    const gts2::TrafficCar opposing0 = gts2::trafficCar(0,-1,0.0);
    const gts2::TrafficCar opposing10 = gts2::trafficCar(0,-1,10.0);
    assert(sameLane10.z > sameLane0.z);
    assert(opposing10.z < opposing0.z);
    assert(std::abs(sameLane10.speed_mps - sameLane0.speed_mps) > 0.01);

    // A restored truck that reaches a traffic lane must suffer impact damage.
    gts2::Vehicle trafficTest;
    gts2::Telemetry trafficState = trafficTest.telemetry();
    trafficState.x = 3.35;
    trafficState.z = 101.0;
    trafficState.speed_mps = 15.0;
    trafficState.odometer_m = 101.0;
    trafficState.rpm = 1000.0;
    trafficState.gear = 1;
    assert(trafficTest.restore(trafficState));
    gts2::Input trafficInput;
    trafficInput.gear = 1;
    trafficInput.clutch = true;
    for (int i=0;i<20;++i) trafficTest.step(trafficInput,0.02);
    assert(trafficTest.telemetry().damage > 0.0);
    assert(trafficTest.telemetry().speed_mps < 15.0);
    assert(trafficTest.telemetry().traffic_time_s > 0.39);

    // Wet asphalt reduces available grip compared with a dry road.
    gts2::Vehicle dryRoad, wetRoad;
    gts2::Telemetry dryState=dryRoad.telemetry(), wetState=wetRoad.telemetry();
    dryState.z=5000.0; wetState.z=5000.0;
    wetState.traffic_time_s=110.0;
    assert(dryRoad.restore(dryState) && wetRoad.restore(wetState));
    gts2::Input gripInput; gripInput.gear=1; gripInput.clutch=false; gripInput.throttle=1.0;
    for(int i=0;i<60;++i) { dryRoad.step(gripInput,0.02); wetRoad.step(gripInput,0.02); }
    assert(wetRoad.telemetry().road_wetness>0.4);
    assert(wetRoad.telemetry().speed_mps<dryRoad.telemetry().speed_mps);

    bool rejected = false;
    try { truck.step(input, 0.1); } catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    assert(std::isfinite(truck.telemetry().speed_mps));
    gts2::Vehicle restored;
    assert(restored.restore(truck.telemetry()));
    assert(std::abs(restored.telemetry().odometer_m - truck.telemetry().odometer_m) < 0.0001);
    gts2::Telemetry invalid = truck.telemetry();
    invalid.fuel_l = 9999.0;
    assert(!restored.restore(invalid));
    return 0;
}
