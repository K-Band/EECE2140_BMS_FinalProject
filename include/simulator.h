// simulator.h - owns every subsystem and runs the fixed time-step loop (Anthony)
#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "pack.h"
#include "charger.h"
#include "soc_estimator.h"
#include "energy_tracker.h"
#include "protection.h"
#include "contactor.h"
#include "load_profile.h"
#include "logger.h"
#include "event_log.h"
#include "sim_params.h"

// Owns one of every subsystem and runs the fixed time-step loop.
// Each step: get current -> check contactor -> update pack -> update estimator
//            -> update energy -> check protection -> log.
class Simulator {
public:
    // timestep: s. Creates every subsystem and starts the clock at 0 s.
    Simulator(double timestep = SimParams::TIMESTEP_S);

    // Runs a CC-CV charge until done, a fault, or the time limit (used by the unit tests).
    void runCharge();

    // Discharges with the selected load profile until the low-SOC limit, a fault,
    // the end of the profile, or the time limit.
    void runDischarge();

    // current: A (positive = discharge). Advances every subsystem by one time step.
    void step(double current);

    // Prints time (s), voltage (V), current (A), SOC (%), temperature (C), and status.
    void printStatusLine() const;

    // Resets the simulation clock to 0 s.
    void resetTime();

    // Returns the simulation time in s.
    double getTime() const;

    // Returns the time step in s.
    double getTimestep() const;

    // Accessors: each returns a reference to one subsystem.
    Pack& getPack();
    Charger& getCharger();
    SocEstimator& getSocEstimator();
    EnergyTracker& getEnergyTracker();
    Protection& getProtection();
    Contactor& getContactor();
    LoadProfile& getLoadProfile();
    Logger& getLogger();
    EventLog& getEventLog();

private:
    Pack pack;
    Charger charger;
    SocEstimator socEstimator;
    EnergyTracker energyTracker;
    Protection protection;
    Contactor contactor;
    LoadProfile loadProfile;
    Logger logger;
    EventLog eventLog;
    double time;       // s
    double timestep;   // s
    double lastCurrent;
};

#endif
