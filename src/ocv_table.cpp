// ocv_table.cpp - open-circuit voltage vs. SOC lookup table with linear interpolation (Kavi)
#include "ocv_table.h"
#include <iterator>
#include "cell_params.h"

// OcvTable (Kavi): Builds the OCV-SOC table from CellParams (typical NMC curve at 25 C).
OcvTable::OcvTable()
    : socPoints(std::begin(CellParams::OCV_SOC_POINTS), std::end(CellParams::OCV_SOC_POINTS)),
      ocvValues(std::begin(CellParams::OCV_VOLTS), std::end(CellParams::OCV_VOLTS)) {}

// OcvTable (Kavi): Returns the OCV at any SOC by linear interpolation of the table.
double OcvTable::lookup(double soc) const {
    
    if (soc <= socPoints.front()) return ocvValues.front();
    if (soc >= socPoints.back()) return ocvValues.back();

    // Find the first table point above soc, then interpolate
    // between it and the point just before it
    for (size_t i = 1; i < socPoints.size(); i++) {
        if (soc <= socPoints[i]) {
            double s1 = socPoints[i - 1];
            double s2 = socPoints[i];
            double v1 = ocvValues[i - 1];
            double v2 = ocvValues[i];
            return v1 + (soc - s1) * (v2 - v1) / (s2 - s1);
        }
    }

    return ocvValues.back();   
}

// OcvTable (Kavi): Returns the OCV at 0% SOC.
double OcvTable::getMinVoltage() const { return ocvValues.front(); }
// OcvTable (Kavi): Returns the OCV at 100% SOC.
double OcvTable::getMaxVoltage() const { return ocvValues.back(); }