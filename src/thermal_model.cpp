// thermal_model.cpp - heating/cooling model for one cell (Kavi)
#include "thermal_model.h"

// ThermalModel (Kavi): Stores the cooling coefficient, thermal capacity, and ambient temperature.
ThermalModel::ThermalModel(double coolingCoeff, double thermalCapacity, double ambientC)
    : k(coolingCoeff), cth(thermalCapacity), tAmb(ambientC) {}

// ThermalModel (Kavi): Returns the temperature after one step of I^2R heating and ambient cooling.
double ThermalModel::step(double temperature, double current, double resistance, double dt) const {
    double heating = current * current * resistance;   // W, I^2 R
    double cooling = k * (temperature - tAmb);         // W, heat lost to ambient
    return temperature + (heating - cooling) * dt / cth;
}

// ThermalModel (Kavi): Sets the ambient temperature in deg C.
void ThermalModel::setAmbient(double tempC) { tAmb = tempC; }
// ThermalModel (Kavi): Returns the ambient temperature in deg C.
double ThermalModel::getAmbient() const { return tAmb; }