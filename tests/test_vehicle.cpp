#include "vehicle.hpp"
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

    // The proving-ground barrier must stop the truck and record collision damage.\n    gts2::Config crashConfig;\n    crashConfig.road_half_width_m = 0.10;\n    crashConfig.barrier_limit_m = 0.20;\n    gts2::Vehicle crashTest(crashConfig);\n    gts2::Input crashInput;\n    crashInput.clutch = false;\n    crashInput.gear = 1;\n    crashInput.throttle = 1.0;\n    crashInput.steering = 1.0;\n    for (int i = 0; i < 1200; ++i) crashTest.step(crashInput, 0.02);\n    assert(crashTest.telemetry().damage > 0.0);\n\n    bool rejected = false;
    try { truck.step(input, 0.1); } catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    assert(std::isfinite(truck.telemetry().speed_mps));
    return 0;
}
