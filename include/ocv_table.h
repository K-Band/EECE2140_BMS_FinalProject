// ocv_table.h - open-circuit voltage vs. SOC lookup table with linear interpolation (Kavi)
#ifndef OCV_TABLE_H
#define OCV_TABLE_H

#include <vector>

// Open-circuit voltage (OCV) vs. state of charge (SOC) lookup table for one cell.
// SOC is a fraction from 0.0 (empty) to 1.0 (full).
class OcvTable {
public:
    // Loads the table from cell_params.h.
    OcvTable();

    // soc: 0.0-1.0 (clamped). Returns OCV in V, interpolated between table points.
    double lookup(double soc) const;

    // Returns OCV at 0% SOC in V.
    double getMinVoltage() const;

    // Returns OCV at 100% SOC in V.
    double getMaxVoltage() const;

private:
    std::vector<double> socPoints;     // ascending SOC points, 0.0 to 1.0
    std::vector<double> ocvValues;     // OCV (V) matching each SOC point
};

#endif
