// control_tasks.cpp - menu tasks T3, T5, T6, T7 (Drew)
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "tasks.h"
#include "simulator.h"
#include "pack.h"
#include "charger.h"
#include "soc_estimator.h"
#include "energy_tracker.h"
#include "protection.h"
#include "contactor.h"
#include "event_log.h"
#include "control_params.h"

using namespace ControlParams;
using namespace std;

// T3-T7 helper (Drew): Reads a number; on bad input clears it and returns false.
template <typename T>
static bool readNumber(T& value)
{
    if (cin >> value) return true;
    if (cin.eof()) return false;
    cin.clear();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a number." << endl;
    return false;
}

/* T3: run a CC-CV charge quietly, then print one summary
 Uses its own loop with sim.step() instead of sim.runCharge(), so there is
 no per-step output, and it always stops on a fault or a time limit. */
void chargeCycle(Simulator& sim)
{
    Pack& pack = sim.getPack();
    Charger& charger = sim.getCharger();
    EnergyTracker& energy = sim.getEnergyTracker();
    Protection& prot = sim.getProtection();
    EventLog& events = sim.getEventLog();

    if (prot.isFaulted()) {
        cout << "Cannot charge: " << prot.getFaultReason() << endl;
        cout << "Use option 7 to reset the fault first." << endl;
        return;
    }

    double startSOC = pack.getSOC();
    double startWhIn = energy.getWhIn();
    double startTime = sim.getTime();
    double cvStartTime = -1.0;  // stays negative if CV never starts

    // Safety limit: 48 hours of simulated time
    const long maxSteps = static_cast<long>(MAX_CHARGE_HOURS * SECONDS_PER_HOUR / sim.getTimestep());
    long steps = 0;

    cout << "Charging..." << endl;
    charger.reset();
    events.add(sim.getTime(), "Charge cycle started");
    while (!charger.isDone() && !prot.isFaulted() && steps < maxSteps) {
        double current = charger.getChargeCurrent(pack);
        if (charger.getMode() == Charger::CV && cvStartTime < 0.0) {
            cvStartTime = sim.getTime();
        }
        sim.step(current);
        steps++;
    }

    events.add(sim.getTime(), "Charge cycle ended");

    double minutes = (sim.getTime() - startTime) / SECONDS_PER_MINUTE;

    cout << fixed << setprecision(1);
    cout << "\n--- Charge summary ---" << endl;
    if (prot.isFaulted()) {
        cout << "Result: stopped by fault - " << prot.getFaultReason() << endl;
    } else if (charger.isDone()) {
        cout << "Result: charge complete (current tapered below the cutoff)" << endl;
    } else {
        cout << "Result: stopped at the 48-hour time limit" << endl;
    }
    cout << "Time: " << minutes << " min";
    if (cvStartTime >= 0.0) {
        cout << " (CV started at " << (cvStartTime - startTime) / SECONDS_PER_MINUTE << " min)";
    }
    cout << endl;
    cout << "SOC: " << startSOC * PERCENT_PER_UNIT << "% -> " << pack.getSOC() * PERCENT_PER_UNIT << "%" << endl;
    cout << setprecision(3);
    cout << "Energy added: " << energy.getWhIn() - startWhIn << " Wh" << endl;
}

// T5 Show SOC estimate (Drew): Compares the coulomb-counted estimate with the true SOC.
void showSOC(Simulator& sim)
{
    double trueSOC = sim.getPack().getSOC();
    SocEstimator& estimator = sim.getSocEstimator();

    cout << fixed << setprecision(2);
    cout << "\n--- SOC estimate vs. true SOC ---" << endl;
    cout << "True SOC:      " << setw(7) << trueSOC * PERCENT_PER_UNIT << " %" << endl;
    cout << "Estimated SOC: " << setw(7) << estimator.getEstimate() * PERCENT_PER_UNIT << " %" << endl;
    cout << "Error:         " << setw(7) << estimator.getError(trueSOC) * PERCENT_PER_UNIT << " %" << endl;
    cout << "(Negative error means the estimate is below the true SOC.)" << endl;
}

// T6 Show energy report (Drew): Prints energy in/out, efficiency, and cycle count.
void reportEnergy(Simulator& sim)
{
    EnergyTracker& energy = sim.getEnergyTracker();

    cout << fixed << setprecision(3);
    cout << "\n--- Energy report ---" << endl;
    cout << "Energy in:   " << setw(9) << energy.getWhIn() << " Wh" << endl;
    cout << "Energy out:  " << setw(9) << energy.getWhOut() << " Wh" << endl;

    // Efficiency only means something once the pack has been charged AND discharged
    cout << setprecision(1);
    if (energy.getWhIn() <= 0.0) {
        cout << "Efficiency:        n/a (no charging recorded yet)" << endl;
    } else if (energy.getWhOut() <= 0.0) {
        cout << "Efficiency:        n/a (no discharge recorded yet)" << endl;
    } else {
        cout << "Efficiency:  " << setw(9) << energy.getEfficiency() << " %" << endl;
    }

    cout << setprecision(2);
    cout << "Cycle count: " << setw(9) << energy.getCycleCount() << " equivalent full cycles" << endl;
}

// T7 helper (Drew): Prints every protection limit plus the current fault and warning status.
static void printLimits(Protection& prot)
{
    const char* units[Protection::NUM_CHECKS] = {"V", "V", "A", "C", "%"};

    cout << fixed << setprecision(2);
    cout << "\n--- Protection limits ---" << endl;
    cout << left << setw(22) << "Check"
         << right << setw(7) << "Warning" << "     " << setw(7) << "Fault" << endl;
    for (int i = 0; i < Protection::NUM_CHECKS; i++) {
        double scale = (i == Protection::LOW_SOC) ? PERCENT_PER_UNIT : 1.0;  // show SOC as a percent
        double warn = prot.getLimit(i, Protection::WARNING) * scale;
        double fault = prot.getLimit(i, Protection::FAULT) * scale;
        string label = to_string(i + 1) + ". " + Protection::getCheckName(i);
        cout << left << setw(22) << label
             << right << setw(7) << warn << " " << left << setw(4) << units[i]
             << right << setw(7) << fault << " " << units[i] << endl;
    }
    cout << left;

    if (prot.isFaulted()) {
        cout << "Status: FAULTED - " << prot.getFaultReason() << endl;
    } else {
        cout << "Status: no fault" << endl;
    }
    if (!prot.getActiveWarnings().empty()) {
        cout << "Active warnings:" << endl;
        for (const string& w : prot.getActiveWarnings()) {
            cout << "  " << w << endl;
        }
    }
}

// T7 Set protection thresholds (Drew): Views and changes protection limits, and resets a latched fault.
void setThresholds(Simulator& sim)
{
    Protection& prot = sim.getProtection();

    while (true) {
        printLimits(prot);
        cout << "\n1. Change a limit\n"
             << "2. Reset latched fault\n"
             << "0. Back to main menu\n"
             << "Select an option: ";

        int choice;
        if (!readNumber(choice)) {
            if (cin.eof()) return;
            continue;
        }

        switch (choice) {
            case 0:
                return;

            case 1: {
                int which, level;
                double value;
                cout << "Which check (1-5)? ";
                if (!readNumber(which)) break;
                if (which < 1 || which > Protection::NUM_CHECKS) {
                    cout << "Invalid check." << endl;
                    break;
                }
                cout << "1 = warning, 2 = fault: ";
                if (!readNumber(level)) break;
                if (level != 1 && level != 2) {
                    cout << "Invalid level." << endl;
                    break;
                }

                int index = which - 1;
                bool isSOC = (index == Protection::LOW_SOC);
                cout << "New value" << (isSOC ? " (percent)" : "") << ": ";
                if (!readNumber(value)) break;
                if (isSOC) value /= PERCENT_PER_UNIT;  // stored as a fraction

                Protection::Level lvl = (level == 1) ? Protection::WARNING : Protection::FAULT;
                if (!prot.setLimit(index, lvl, value)) {
                    cout << "Invalid value; limit not changed." << endl;
                    break;
                }
                cout << "Limit updated." << endl;

                // Warn if the warning level is now past the fault level
                double warn = prot.getLimit(index, Protection::WARNING);
                double fault = prot.getLimit(index, Protection::FAULT);
                bool lowSide = (index == Protection::UNDER_VOLTAGE || index == Protection::LOW_SOC);
                if (lowSide ? warn <= fault : warn >= fault) {
                    cout << "Note: the warning limit is past the fault limit, "
                         << "so this check will fault without warning first." << endl;
                }
                break;
            }

            case 2:
                if (!prot.isFaulted()) {
                    cout << "No fault to reset." << endl;
                    break;
                }
                prot.resetFault();
                // Re-check at rest: if the condition is still there, it trips again
                if (prot.check(sim.getPack(), 0.0) == Protection::FAULT) {
                    cout << "Fault condition still present: " << prot.getFaultReason() << endl;
                    cout << "Contactor stays open." << endl;
                } else {
                    sim.getContactor().close();
                    sim.getEventLog().add(sim.getTime(), "Fault reset; contactor closed");
                    cout << "Fault cleared. Contactor closed." << endl;
                }
                break;

            default:
                cout << "Invalid option." << endl;
        }
    }
}