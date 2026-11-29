// model_tasks.cpp - menu tasks T1 (configure pack) and T2 (thermal state) (Kavi)
#include <iostream>
#include <limits>
#include <string>
#include <cmath>
#include "tasks.h"
#include "simulator.h"


using namespace std;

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

// T1 Configure pack (Kavi): Sets cell count, capacity, resistance, and starting SOC of the pack.
void configurePack(Simulator& sim)
{
    cout << "\n--- Configure Pack ---\n"
         << "(LG HG2 defaults: 4 cells, 3.0 Ah, 20 mOhm, 100% SOC)\n";

    double cells, capacityAh, resistanceMilliOhm, startPercent;
    if (!readNumber("Cells in series (1-20): ", 1, 20, cells, true) ||
        !readNumber("Cell capacity in Ah (0.5-10): ", 0.5, 10.0, capacityAh) ||
        !readNumber("Cell resistance in mOhm (1-500): ", 1, 500, resistanceMilliOhm) ||
        !readNumber("Starting SOC in % (0-100): ", 0, 100, startPercent)) {
        cout << "\nInput ended. Pack not changed.\n";
        return;
    }

    double startSOC = startPercent / 100.0;
    sim.getPack().configure(static_cast<int>(cells), capacityAh, resistanceMilliOhm / 1000.0, startSOC);
    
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