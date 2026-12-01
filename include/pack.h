// pack.h - series pack of identical cells (Kavi)
#ifndef PACK_H
#define PACK_H

#include <vector>
#include "cell.h"

// Cells connected in series. The same current flows through every cell,
// and the pack voltage is the sum of the cell terminal voltages.
class Pack {
public:
    // Creates the default 4S HG2 pack at full charge.
    Pack();

    // numCells: cells in series (minimum 1); capacityAh: Ah; resistance: ohms; startSOC: 0.0-1.0.
    void configure(int numCells, double capacityAh, double resistance, double startSOC);

    // current: A (positive = discharge); dt: s. Applies the current to every cell.
    void applyCurrent(double current, double dt);

    // Returns pack voltage in V (sum of cell voltages).
    double getVoltage() const;

    // Returns the highest cell voltage in V.
    double getMaxCellVoltage() const;

    // Returns the lowest cell voltage in V.
    double getMinCellVoltage() const;

    // Returns the hottest cell temperature in deg C.
    double getMaxTemperature() const;

    // Returns average SOC as a fraction 0.0-1.0.
    double getSOC() const;

    // Returns pack capacity in Ah (same as one cell in series).
    double getCapacity() const;

    // Returns the number of cells in series.
    int getNumCells() const;

    // Prints each cell's voltage (V), SOC (%), and temperature (C).
    void printCellStatus() const;

private:
    std::vector<Cell> cells;
    int numSeries;
};

#endif
