// energy_tracker.cpp - Wh in/out, round-trip efficiency, and cycle count (Drew)
#include "energy_tracker.h"
 
// EnergyTracker (Drew): Starts all energy totals at zero for a pack of the given capacity.
EnergyTracker::EnergyTracker(double capAh)
    : whIn(0.0),
      whOut(0.0),
      chargeThroughputAh(0.0),
      capacityAh(capAh) {}
 
// EnergyTracker (Drew): Adds one time step of energy to Wh in (charging) or Wh out (discharging).
void EnergyTracker::update(double voltage, double current, double dt) {
    double hours = dt / 3600.0;
 
    if (current > 0.0) {           // discharging: energy leaves the pack
        whOut += voltage * current * hours;
        chargeThroughputAh += current * hours;
    } else if (current < 0.0) {    // charging: energy goes into the pack
        whIn += voltage * (-current) * hours;
    }
}
 
// EnergyTracker (Drew): Returns total energy charged into the pack in Wh.
double EnergyTracker::getWhIn() const {
    return whIn;
}
 
// EnergyTracker (Drew): Returns total energy discharged from the pack in Wh.
double EnergyTracker::getWhOut() const {
    return whOut;
}
 
// EnergyTracker (Drew): Returns round-trip efficiency (Wh out / Wh in) in percent.
double EnergyTracker::getEfficiency() const {
    if (whIn <= 0.0) {
        return 0.0;
    }
    return 100.0 * whOut / whIn;
}
 
// EnergyTracker (Drew): Returns equivalent full cycles discharged.
double EnergyTracker::getCycleCount() const {
    if (capacityAh <= 0.0) {
        return 0.0;
    }
    return chargeThroughputAh / capacityAh;
}

// EnergyTracker (Drew): Sets the capacity used for the cycle count (ignored if not positive).
void EnergyTracker::setCapacity(double capAh) {
    if (capAh > 0.0) capacityAh = capAh;
}
