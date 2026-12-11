#include "../src/vehicle.hpp"
#include <stdio.h>
#include <unistd.h>

// Native PS4 proof: execute the same C++ vehicle core used by the host prototype.
// This is still a telemetry-only test, not the full Grand Truck Simulator 2 port.
int main() {
    gts2::Vehicle truck;
    gts2::Input input;
    input.gear = 1;
    input.clutch = true;
    for (int i = 0; i < 100; ++i) truck.step(input, 0.02);

    input.clutch = false;
    input.throttle = 0.55;
    input.steering = 0.35;
    for (int i = 0; i < 500; ++i) truck.step(input, 0.02);

    const gts2::Telemetry& t = truck.telemetry();
    printf("GTS2 PS4 native core probe\\n");
    printf("Speed: %.2f km/h | engine: %.0f rpm\\n", t.speed_mps * 3.6, t.rpm);
    printf("Position: %.2f, %.2f | yaw: %.3f\\n", t.x, t.z, t.yaw);

    // Returning from main is not safe on this target; idle until the user closes the app.
    for (;;) usleep(1000000);
}
