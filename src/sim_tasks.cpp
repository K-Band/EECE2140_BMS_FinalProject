// sim_tasks.cpp - menu tasks T4, T8, T9, T10, T0 (Anthony)
#include <iostream>
#include <sstream>
#include <string>
#include <limits>
#include <fstream>
#include "tasks.h"
#include "simulator.h"
#include "sim_params.h"

using namespace std;


// T4 Run discharge (Anthony): Asks for a constant, pulsed, or CSV load, then runs the discharge.
void dischargeCycle(Simulator& sim)
{
    int choice;
    double current;
    double high, low, period;
    string filename;

    cout << "\n===== Discharge Cycle =====" << endl;
    cout << "1. Constant current" << endl;
    cout << "2. Pulsed current" << endl;
    cout << "3. CSV load profile" << endl;
    cout << "0. Return to main menu" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }

    switch (choice)
    {
        case 1:
        {
            cout << "Enter current (A): ";
            cin >> current;

            if (cin.fail() || current <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid current!" << endl;
                return;
            }

            sim.getLoadProfile().setConstant(current);
            cout << "Constant current has been set." << endl;
            break;
        }

        case 2:
        {
            cout << "Enter high current (A): ";
            cin >> high;

            if (cin.fail() || high <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid high current!" << endl;
                return;
            }

            cout << "Enter low current (A): ";
            cin >> low;

            if (cin.fail() || low < 0 || low > high)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid low current!" << endl;
                return;
            }

            cout << "Enter period (seconds): ";
            cin >> period;

            if (cin.fail() || period <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid period!" << endl;
                return;
            }

            sim.getLoadProfile().setPulsed(high, low, period);
            cout << "Pulsed current has been set." << endl;
            break;
        }

        case 3:
        {
            cout << "Enter CSV filename: ";
            cin >> filename;

            if (sim.getLoadProfile().loadCSV(filename))
            {
                cout << "CSV file loaded successfully." << endl;
            }
            else
            {
                cout << "Unable to load CSV file." << endl;
                return;
            }

            break;
        }

        case 0:
            return;

        default:
            cout << "Invalid option!" << endl;
            return;
    }

    if (sim.getProtection().isFaulted())
    {
        cout << "Cannot discharge. A fault is active." << endl;
        return;
    }

    cout << "\nStarting discharge simulation..." << endl;
    sim.runDischarge();
}


// T8 View event log (Anthony): Prints every recorded event.
void viewEvents(Simulator& sim)
{
    cout << "\n===== Event Log =====" << endl;

    cout << "Total events: "
         << sim.getEventLog().size() << endl;

    sim.getEventLog().print();
}


// T9 Toggle CSV logging (Anthony): Turns CSV logging on (asking for a file name) or off.
void toggleLog(Simulator& sim)
{
    string filename;
    string overwrite;

    cout << "\n===== CSV Logging =====" << endl;

    if (sim.getLogger().isEnabled())
    {
        sim.getLogger().disable();
        cout << "CSV logging has been disabled." << endl;
    }
    else
    {
        cout << "Enter filename (0 for default): ";

        if (!(cin >> filename))
        {
            return;
        }

        if (filename == "0")
        {
            filename = SimParams::DEFAULT_LOG_FILE;
        }

        // Check if the file already exists
        ifstream existingFile(filename);

        if (existingFile.is_open())
        {
            existingFile.close();

            cout << "File already exists." << endl;
            cout << "Do you want to overwrite it? (y/n): ";
            cin >> overwrite;

            if (overwrite != "y" && overwrite != "Y")
            {
                cout << "CSV logging cancelled. Existing file was not modified." << endl;
                return;
            }
        }

        if (sim.getLogger().enable(filename))
        {
            cout << "CSV logging enabled." << endl;
            cout << "Filename: " << filename << endl;
        }
        else
        {
            cout << "Unable to enable CSV logging." << endl;
        }
    }
}


// T10 Run demo scenario (Anthony): Runs a 3 A demo discharge from the present state and shows the event log.
void runScenario(Simulator& sim)
{
    cout << "\n===== BMS Demo Scenario =====" << endl;

    if (sim.getProtection().isFaulted())
    {
        cout << "Cannot start demo. A fault is active." << endl;
        return;
    }

    if (!sim.getContactor().isClosed())
    {
        cout << "Cannot start demo. Contactor is open." << endl;
        return;
    }

    // Check if the battery has enough charge to run the demo
    double socLimit = sim.getProtection().getLimit(
        Protection::LOW_SOC, Protection::WARNING);

    if (sim.getPack().getSOC() <= socLimit)
    {
        cout << "Cannot start demo. Battery is at or below the low-SOC limit." << endl;
        return;
    }

    cout << "\nInitial battery status:" << endl;
    sim.printStatusLine();

    // Constant-current discharge at the demo current
    sim.getLoadProfile().setConstant(SimParams::DEMO_CURRENT_A);

    ostringstream demoLine;
    demoLine << "\nRunning discharge at " << SimParams::DEMO_CURRENT_A << " A...";
    cout << demoLine.str() << endl;
    sim.runDischarge();

    cout << "\nEvent Log:" << endl;
    sim.getEventLog().print();

    cout << "\nDemo scenario completed." << endl;
}


// T0 Exit (Anthony): Closes the log file before the program exits.
void exitProgram(Simulator& sim)
{
    sim.getLogger().disable();

    cout << "Exiting BMS simulator." << endl;
}
