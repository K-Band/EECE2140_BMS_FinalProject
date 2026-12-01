// pack.cpp - series pack of identical cells (Kavi)
#include "pack.h"
#include <iostream>
#include <iomanip>

// Pack (Kavi): Creates the default 4-cell HG2 pack (3.0 Ah, 20 mOhm) at full charge.
Pack::Pack() : numSeries(0) {
    configure(CellParams::DEFAULT_SERIES_CELLS, CellParams::CELL_CAPACITY_AH,
              CellParams::CELL_RESISTANCE_OHM, CellParams::FULL_SOC);
}

// Pack (Kavi): Rebuilds the pack with the given number of identical cells.
void Pack::configure(int numCells, double capacityAh, double resistance, double startSOC) {
    if (numCells < 1) numCells = 1;
    numSeries = numCells;
    cells.assign(numCells, Cell(capacityAh, resistance, startSOC));
}

// Pack (Kavi): Applies the same current to every cell for one time step.
void Pack::applyCurrent(double current, double dt) {
    for (Cell& c : cells) c.update(current, dt);
}

// Pack (Kavi): Returns the total pack voltage as the sum of all cell voltages.
double Pack::getVoltage() const {
    double total = 0.0;
    for (const Cell& c : cells) total += c.getTerminalVoltage();
    return total;
}

// Pack (Kavi): Returns the highest cell voltage in the pack.
double Pack::getMaxCellVoltage() const {
    if (cells.empty()) return 0.0;
    double maxV = cells[0].getTerminalVoltage();
    for (const Cell& c : cells) {
        if (c.getTerminalVoltage() > maxV) maxV = c.getTerminalVoltage();
    }
    return maxV;
}

// Pack (Kavi): Returns the lowest cell voltage in the pack.
double Pack::getMinCellVoltage() const {
    if (cells.empty()) return 0.0;
    double minV = cells[0].getTerminalVoltage();
    for (const Cell& c : cells) {
        if (c.getTerminalVoltage() < minV) minV = c.getTerminalVoltage();
    }
    return minV;
}

// Pack (Kavi): Returns the temperature of the hottest cell.
double Pack::getMaxTemperature() const {
    if (cells.empty()) return 0.0;
    double maxT = cells[0].getTemperature();
    for (const Cell& c : cells) {
        if (c.getTemperature() > maxT) maxT = c.getTemperature();
    }
    return maxT;
}

// Pack (Kavi): Returns the average SOC of all cells.
double Pack::getSOC() const {
    if (cells.empty()) return 0.0;
    double total = 0.0;
    for (const Cell& c : cells) total += c.getSOC();
    return total / cells.size();
}

// Pack (Kavi): Returns the pack capacity in amp-hours.
double Pack::getCapacity() const { return cells.empty() ? 0.0 : cells[0].getCapacity(); }

// Pack (Kavi): Returns the number of cells in series.
int Pack::getNumCells() const { return numSeries; }

// Pack (Kavi): Prints a table of each cell's voltage, SOC, and temperature.
void Pack::printCellStatus() const {
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Cell   Voltage (V)   SOC (%)   Temp (C)\n";
    for (size_t i = 0; i < cells.size(); i++) {
        std::cout << std::setw(4)  << i + 1
                  << std::setw(14) << cells[i].getTerminalVoltage()
                  << std::setw(10) << std::setprecision(1) << cells[i].getSOC() * CellParams::PERCENT_PER_UNIT
                  << std::setw(11) << cells[i].getTemperature()
                  << std::setprecision(3) << "\n";
    }
    std::cout << "Pack: " << getVoltage() << " V, "
              << std::setprecision(1) << getSOC() * CellParams::PERCENT_PER_UNIT << "% SOC, max "
              << getMaxTemperature() << " C\n";
}