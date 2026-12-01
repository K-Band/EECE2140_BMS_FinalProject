// cell_params.h - LG 18650HG2 cell and battery-model parameters, with units (Kavi)
#ifndef CELL_PARAMS_H
#define CELL_PARAMS_H

// Battery model parameters. Each value is defined once and named with its unit.
namespace CellParams {

// Cell: LG INR18650-HG2 datasheet, nominal values
inline constexpr double CELL_CAPACITY_AH      = 3.0;    // rated capacity
inline constexpr double CELL_RESISTANCE_OHM   = 0.020;  // internal resistance at 25 C
inline constexpr double FULL_SOC              = 1.0;    // SOC at full charge
inline constexpr int    DEFAULT_SERIES_CELLS  = 4;      // default 4S pack

// Resistance vs. temperature (linear model)
inline constexpr double REFERENCE_TEMP_C            = 25.0;  // temperature of the base resistance
inline constexpr double RESISTANCE_TEMP_COEFF_PER_C = 0.01;  // change in R per deg C
inline constexpr double MIN_RESISTANCE_FRACTION     = 0.5;   // lower limit: 50% of base R

// Thermal model (estimates for one cell in still air)
inline constexpr double COOLING_COEFF_W_PER_K    = 0.1;   // heat lost per kelvin above ambient
inline constexpr double THERMAL_CAPACITY_J_PER_K = 50.0;  // about 46 g x 1 J/(g*K)
inline constexpr double AMBIENT_TEMP_C           = 25.0;  // default ambient temperature

// OCV vs. SOC: typical NMC curve at 25 C (placeholder for HG2 test data)
inline constexpr double OCV_SOC_POINTS[] = {0.00, 0.05, 0.10, 0.20, 0.30, 0.40, 0.50,
                                            0.60, 0.70, 0.80, 0.90, 0.95, 1.00};
inline constexpr double OCV_VOLTS[]      = {3.00, 3.30, 3.45, 3.55, 3.61, 3.66, 3.72,
                                            3.80, 3.88, 3.97, 4.06, 4.12, 4.20};

// Input limits for T1 (Configure pack)
inline constexpr int    MIN_SERIES_CELLS     = 1;
inline constexpr int    MAX_SERIES_CELLS     = 20;
inline constexpr double MIN_CAPACITY_AH      = 0.5;
inline constexpr double MAX_CAPACITY_AH      = 10.0;
inline constexpr double MIN_RESISTANCE_MOHM  = 1.0;
inline constexpr double MAX_RESISTANCE_MOHM  = 500.0;
inline constexpr double MIN_START_SOC_PCT    = 0.0;
inline constexpr double MAX_START_SOC_PCT    = 100.0;

// Unit conversions
inline constexpr double SECONDS_PER_HOUR = 3600.0;
inline constexpr double MOHM_PER_OHM     = 1000.0;
inline constexpr double PERCENT_PER_UNIT = 100.0;

}  // namespace CellParams

#endif
