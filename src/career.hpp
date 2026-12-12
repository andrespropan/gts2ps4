#pragma once

#include <algorithm>
#include <cmath>

namespace gts2 {

struct Career {
    double money = 50000.0;
    double job_distance_m = 0.0;
    double job_progress_m = 0.0;
    double job_start_damage = 0.0;
    double job_reward = 18000.0;
    int deliveries = 0;
    bool job_active = false;

    bool startDelivery(double odometer_m, double damage,
                       double distance_m = 5000.0, double reward = 18000.0) {
        if (job_active || !std::isfinite(odometer_m) || !std::isfinite(damage) ||
            !std::isfinite(distance_m) || !std::isfinite(reward) ||
            distance_m < 1000.0 || distance_m > 1000000.0 ||
            reward < 1000.0 || reward > 10000000.0) return false;
        job_active = true;
        job_distance_m = distance_m;
        job_progress_m = 0.0;
        job_start_damage = std::clamp(damage, 0.0, 1.0);
        job_reward = reward;
        last_odometer_m = odometer_m;
        return true;
    }

    // Returns true only on the frame the delivery is completed.
    bool update(double odometer_m, double damage) {
        if (!job_active) {
            last_odometer_m = odometer_m;
            return false;
        }
        if (!std::isfinite(odometer_m) || !std::isfinite(damage)) return false;
        const double delta = std::max(0.0, odometer_m - last_odometer_m);
        last_odometer_m = odometer_m;
        job_progress_m = std::min(job_distance_m, job_progress_m + delta);
        if (job_progress_m < job_distance_m) return false;
        const double damagePenalty = std::min(12000.0,
            std::max(0.0, damage - job_start_damage) * 12000.0);
        money += std::max(1000.0, job_reward - damagePenalty);
        ++deliveries;
        job_active = false;
        job_progress_m = job_distance_m;
        return true;
    }

    bool refuel(double& fuelLitres, double capacity, double litres) {
        if (!std::isfinite(fuelLitres) || !std::isfinite(capacity) ||
            !std::isfinite(litres) || litres <= 0.0 ||
            fuelLitres < 0.0 || fuelLitres >= capacity) return false;
        const double amount = std::min(litres, capacity - fuelLitres);
        const double cost = amount * 850.0;
        if (money < cost) return false;
        money -= cost;
        fuelLitres += amount;
        return true;
    }

    bool repair(double& damage, double amount) {
        if (!std::isfinite(damage) || !std::isfinite(amount) ||
            amount <= 0.0 || damage <= 0.0) return false;
        const double restored = std::min(amount, damage);
        const double cost = restored * 30000.0;
        if (money < cost) return false;
        money -= cost;
        damage -= restored;
        return true;
    }

    bool restoreDelivery(bool active, double distance, double progressValue,
                         double startDamage, double reward, double odometer) {
        if (!std::isfinite(distance) || !std::isfinite(progressValue) ||
            !std::isfinite(startDamage) || !std::isfinite(reward) ||
            !std::isfinite(odometer) || odometer < 0.0) return false;
        if (active && (distance < 1000.0 || distance > 1000000.0 ||
            progressValue < 0.0 || progressValue >= distance ||
            startDamage < 0.0 || startDamage > 1.0 ||
            reward < 1000.0 || reward > 10000000.0)) return false;
        job_active = active;
        job_distance_m = active ? distance : 0.0;
        job_progress_m = active ? progressValue : 0.0;
        job_start_damage = active ? startDamage : 0.0;
        job_reward = active ? reward : 18000.0;
        last_odometer_m = odometer;
        return true;
    }

    double progress() const {
        return job_active && job_distance_m > 0.0
            ? std::clamp(job_progress_m / job_distance_m, 0.0, 1.0)
            : 0.0;
    }

private:
    double last_odometer_m = 0.0;
};

} // namespace gts2
