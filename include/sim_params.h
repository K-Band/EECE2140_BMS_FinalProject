// sim_params.h - simulation loop, load profile, display, and logging parameters, with units (Anthony)
#ifndef SIM_PARAMS_H
#define SIM_PARAMS_H

// Simulation parameters. Each value is defined once and named with its unit.
namespace SimParams {

// Simulation loop
inline constexpr double TIMESTEP_S           = 1.0;      // fixed time step
inline constexpr double MAX_DISCHARGE_TIME_S = 14400.0;  // 4 h safety limit for one discharge run
inline constexpr double MAX_CHARGE_TIME_S    = 14400.0;  // 4 h limit for Simulator::runCharge (T3 uses its own 48 h limit)

// Default load profile (before the user picks one in T4)
inline constexpr double DEFAULT_CONSTANT_CURRENT_A = 3.0;   // 1C for a 3.0 Ah HG2 cell
inline constexpr double DEFAULT_PULSE_HIGH_A       = 6.0;
inline constexpr double DEFAULT_PULSE_LOW_A        = 1.0;
inline constexpr double DEFAULT_PULSE_PERIOD_S     = 20.0;  // full period: half high, half low

// Demo scenario (T10)
inline constexpr double DEMO_CURRENT_A = 3.0;   // constant discharge current

// Status display
inline constexpr int SOC_BAR_WIDTH = 20;        // characters in the ASCII SOC bar

// CSV logging (T9)
inline constexpr char DEFAULT_LOG_FILE[] = "bms_log.csv";

}  // namespace SimParams

#endif
