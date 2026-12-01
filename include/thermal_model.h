// thermal_model.h - heating/cooling model for one cell (Kavi)
#ifndef THERMAL_MODEL_H
#define THERMAL_MODEL_H

#include "cell_params.h"

// Lumped thermal model for one cell:
//   T_next = T + (I^2 * R - k * (T - T_amb)) * dt / Cth
class ThermalModel {
public:
    // coolingCoeff: W/K; thermalCapacity: J/K; ambientC: deg C.
    ThermalModel(double coolingCoeff = CellParams::COOLING_COEFF_W_PER_K,
                 double thermalCapacity = CellParams::THERMAL_CAPACITY_J_PER_K,
                 double ambientC = CellParams::AMBIENT_TEMP_C);

    // temperature: deg C; current: A; resistance: ohms; dt: s. Returns new temperature in deg C.
    double step(double temperature, double current, double resistance, double dt) const;

    // tempC: ambient temperature in deg C.
    void setAmbient(double tempC);

    // Returns ambient temperature in deg C.
    double getAmbient() const;

private:
    double k;      // cooling coefficient (W/K)
    double cth;    // thermal capacity (J/K)
    double tAmb;   // ambient temperature (deg C)
};

#endif
