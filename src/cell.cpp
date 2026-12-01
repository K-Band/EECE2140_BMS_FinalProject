// cell.cpp - one LG 18650HG2 cell: SOC, terminal voltage, temperature-dependent resistance (Kavi)
#include "cell.h"

using namespace CellParams;

// Cell (Kavi): Creates a cell with the given capacity, resistance, and starting SOC at 25 C.
Cell::Cell(double capacityAh, double baseResistance, double startSOC)
    : capacityAh(capacityAh), soc(startSOC), baseResistance(baseResistance),
      temperature(AMBIENT_TEMP_C), presentCurrent(0.0) {}

// Cell (Kavi): Advances SOC and temperature by one time step.
void Cell::update(double current, double dt) {
    presentCurrent = current;
    
    soc -= current * dt / (SECONDS_PER_HOUR * capacityAh);   // A*s to Ah, as a fraction of capacity
    if(soc < 0.0) soc = 0.0;
    if(soc > FULL_SOC) soc = FULL_SOC;

    temperature = thermal.step(temperature, current, getResistance(), dt);
}

// Cell (Kavi): Returns the terminal voltage: OCV minus the I*R drop.
double Cell::getTerminalVoltage() const {
    return getOCV() - presentCurrent * getResistance();
}

// Cell (Kavi): Returns the open-circuit voltage at the present SOC.
double Cell::getOCV() const { return ocvTable.lookup(soc); }

// Cell (Kavi): Returns internal resistance, adjusted linearly for temperature.
double Cell::getResistance() const {
    // R(T) = R25 * (1 + alpha * (25 C - T))
    double r = baseResistance * (1.0 + RESISTANCE_TEMP_COEFF_PER_C * (REFERENCE_TEMP_C - temperature));
    if(r < MIN_RESISTANCE_FRACTION * baseResistance) r = MIN_RESISTANCE_FRACTION * baseResistance;

    return r;
}

// Cell (Kavi): Returns the state of charge (0.0-1.0).
double Cell::getSOC() const { return soc; }
// Cell (Kavi): Returns the cell temperature in deg C.
double Cell::getTemperature() const { return temperature; }
// Cell (Kavi): Returns the cell capacity in Ah.
double Cell::getCapacity() const { return capacityAh; }