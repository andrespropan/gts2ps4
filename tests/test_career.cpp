#include "career.hpp"
#include <cassert>
#include <cmath>

int main() {
    gts2::Career c;
    assert(c.money == 50000.0);
    assert(c.startDelivery(100.0, 0.0));
    assert(!c.startDelivery(100.0, 0.0));
    assert(!c.update(2600.0, 0.0));
    assert(c.progress() > 0.49 && c.progress() < 0.51);
    assert(c.update(5100.0, 0.0));
    assert(c.deliveries == 1);
    assert(c.money == 68000.0);
    assert(c.startDelivery(6000.0, 0.0, 15000.0, 55000.0));
    assert(!c.update(20999.0,0.0));
    assert(c.update(21000.0,0.0));
    assert(c.deliveries == 2);
    assert(c.money == 123000.0);
    double fuel = 100.0;
    assert(c.refuel(fuel, 300.0, 20.0));
    assert(fuel == 120.0);
    assert(c.money == 51000.0);
    double damage = 0.5;
    assert(c.repair(damage, 0.25));
    assert(std::abs(damage - 0.25) < 0.0001);
    assert(c.money == 43500.0);
    return 0;
}
