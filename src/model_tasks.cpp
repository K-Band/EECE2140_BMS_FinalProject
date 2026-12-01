// model_tasks.cpp - menu tasks T1 (configure pack) and T2 (thermal state) (Kavi)
#include <iostream>
#include <limits>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include "tasks.h"
#include "simulator.h"
#include "cell_params.h"


using namespace std;
using namespace CellParams;

// T1 helper (Kavi): Reads a number in [minVal, maxVal]; re-prompts on bad input, returns false if input ends.
static bool readNumber(const string& prompt, double minVal, double maxVal,
                       double& value, bool wholeNumber = false) {
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal &&
            (!wholeNumber || value == floor(value))) {
            return true;
        }
        if (cin.eof()) return false;   // input ended: stop asking instead of looping forever
        cout << "Please enter a " << (wholeNumber ? "whole number" : "number")
             << " from " << minVal << " to " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// T1 helper (Kavi): Builds a prompt such as "Cells in series (1-20): ".
static string rangePrompt(const string& label, double minVal, double maxVal) {
    ostringstream text;
    text << label << " (" << minVal << "-" << maxVal << "): ";
    return text.str();
}

// T1 Configure pack (Kavi): Sets cell count, capacity, resistance, and starting SOC of the pack.
void configurePack(Simulator& sim)
{
    ostringstream defaults;
    defaults << fixed << setprecision(1) << "(LG HG2 defaults: " << DEFAULT_SERIES_CELLS << " cells, "
             << CELL_CAPACITY_AH << " Ah, " << setprecision(0) << CELL_RESISTANCE_OHM * MOHM_PER_OHM
             << " mOhm, " << FULL_SOC * PERCENT_PER_UNIT << "% SOC)";
    cout << "\n--- Configure Pack ---\n" << defaults.str() << "\n";

    double cells, capacityAh, resistanceMilliOhm, startPercent;
    if (!readNumber(rangePrompt("Cells in series", MIN_SERIES_CELLS, MAX_SERIES_CELLS),
                    MIN_SERIES_CELLS, MAX_SERIES_CELLS, cells, true) ||
        !readNumber(rangePrompt("Cell capacity in Ah", MIN_CAPACITY_AH, MAX_CAPACITY_AH),
                    MIN_CAPACITY_AH, MAX_CAPACITY_AH, capacityAh) ||
        !readNumber(rangePrompt("Cell resistance in mOhm", MIN_RESISTANCE_MOHM, MAX_RESISTANCE_MOHM),
                    MIN_RESISTANCE_MOHM, MAX_RESISTANCE_MOHM, resistanceMilliOhm) ||
        !readNumber(rangePrompt("Starting SOC in %", MIN_START_SOC_PCT, MAX_START_SOC_PCT),
                    MIN_START_SOC_PCT, MAX_START_SOC_PCT, startPercent)) {
        cout << "\nInput ended. Pack not changed.\n";
        return;
    }

    double startSOC = startPercent / PERCENT_PER_UNIT;
    sim.getPack().configure(static_cast<int>(cells), capacityAh, resistanceMilliOhm / MOHM_PER_OHM, startSOC);
    
    sim.getSocEstimator().setCapacity(capacityAh);
    sim.getSocEstimator().reset(startSOC);
    sim.getEnergyTracker().setCapacity(capacityAh);

    cout << "\nPack configured:\n";
    sim.getPack().printCellStatus();
}

// T2 Show thermal state (Kavi): Shows voltage, SOC, and temperature of every cell.
void showThermal(Simulator& sim)
{
    cout << "\n--- Thermal State ---\n";
    sim.getPack().printCellStatus();
}