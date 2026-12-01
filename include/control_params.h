// control_params.h - Named constants for the control and safety subsystem (Drew)
//
// Every tunable number used by Charger, SocEstimator, EnergyTracker, Protection,
// and the control tasks (T3, T5-T7) lives here, with its units in the name and
// a comment. Change a value here instead of editing a literal in a .cpp file.
//
// Values marked VERIFY must match the literals currently in the code, so this
// refactor does not change any output shown in the report.
#pragma once

namespace ControlParams {

// Unit conversions
constexpr double SECONDS_PER_HOUR   = 3600.0;  // s/h: A*s -> Ah, W*s -> Wh
constexpr double SECONDS_PER_MINUTE = 60.0;    // s/min: for the T3 summary
constexpr double PERCENT_PER_UNIT   = 100.0;   // SOC fraction (0-1) -> percent

// Charger (CC-CV, LG 18650HG2 cell)
constexpr double CHARGE_CURRENT_A   = 3.0;     // A, current held in the CC phase   VERIFY
constexpr double CV_VOLTAGE_V       = 4.2;     // V per cell, target in the CV phase
constexpr double CHARGE_CUTOFF_A    = 0.15;    // A, charge ends below this (C/20)  VERIFY
constexpr double CV_GAIN_A_PER_V    = 5.0;     // A/V, how strongly CV corrects voltage error
constexpr double MAX_CHARGE_HOURS   = 48.0;    // h, safety time limit for the T3 charge loop

// SOC estimator
constexpr double SENSOR_NOISE_A     = 0.05;    // A, standard deviation of Gaussian noise  VERIFY
constexpr double SENSOR_OFFSET_A    = 0.02;    // A, constant sensor bias                  VERIFY
constexpr unsigned int SENSOR_SEED  = 42;      // fixed RNG seed so every run is repeatable

// Default capacity
// Used only until T1 configures the pack and calls setCapacity().
// If the model constants header defines the HG2 capacity, use that instead.
constexpr double DEFAULT_CAPACITY_AH = 3.0;    // Ah, LG 18650HG2 rated capacity  VERIFY

// Protection limits
// Voltages are per cell. Overvoltage, overcurrent, and overtemperature trip
// ABOVE their limits; undervoltage and low SOC trip BELOW theirs.
constexpr double OV_WARN_V          = 4.25;    // V
constexpr double OV_FAULT_V         = 4.30;    // V
constexpr double UV_WARN_V          = 3.00;    // V
constexpr double UV_FAULT_V         = 2.70;    // V
constexpr double OC_WARN_A          = 5.0;     // A, magnitude in either direction
constexpr double OC_FAULT_A         = 7.5;     // A
constexpr double OT_WARN_C          = 45.0;    // degrees C
constexpr double OT_FAULT_C         = 60.0;    // degrees C
constexpr double LOW_SOC_WARN       = 0.10;    // fraction (10%); also the discharge stop point
constexpr double LOW_SOC_FAULT      = 0.05;    // fraction (5%)

}  // namespace ControlParams