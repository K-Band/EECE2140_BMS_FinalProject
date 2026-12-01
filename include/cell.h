// cell.h - one LG 18650HG2 cell: SOC, terminal voltage, temperature-dependent resistance (Kavi)
#ifndef CELL_H
#define CELL_H

#include "cell_params.h"
#include "ocv_table.h"
#include "thermal_model.h"

// One LG 18650HG2 cell
// Current sign convention (used everywhere in the project):
//   current > 0  -> discharging (current leaves the cell)
//   current < 0  -> charging    (current enters the cell)
class Cell {
public:
    // capacityAh: Ah; baseResistance: ohms at 25 C; startSOC: 0.0-1.0. Starts at ambient temperature.
    Cell(double capacityAh = CellParams::CELL_CAPACITY_AH,
         double baseResistance = CellParams::CELL_RESISTANCE_OHM,
         double startSOC = CellParams::FULL_SOC);

    // current: A (positive = discharge); dt: s. Updates SOC (clamped 0-1) and temperature.
    void update(double current, double dt);

    // Returns terminal voltage in V: OCV - I * R.
    double getTerminalVoltage() const;

    // Returns open-circuit voltage in V.
    double getOCV() const;

    // Returns internal resistance in ohms, adjusted for temperature.
    double getResistance() const;

    // Returns SOC as a fraction 0.0-1.0.
    double getSOC() const;

    // Returns temperature in deg C.
    double getTemperature() const;

    // Returns capacity in Ah.
    double getCapacity() const;

private:
    double capacityAh;
    double soc;
    double baseResistance;   // internal resistance at 25 deg C (ohms)
    double temperature;      // deg C
    double presentCurrent;   // A, most recent current applied
    OcvTable ocvTable;
    ThermalModel thermal;
};

#endif
