// load_profile.cpp - constant, pulsed, and CSV discharge current profiles (Anthony)

#include "load_profile.h"
#include "sim_params.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

using namespace std;


// LoadProfile (Anthony): Starts with a 3 A constant-current profile.
LoadProfile::LoadProfile()
    : type(ProfileType::CONSTANT),
      constantCurrent(SimParams::DEFAULT_CONSTANT_CURRENT_A),
      pulseHigh(SimParams::DEFAULT_PULSE_HIGH_A),
      pulseLow(SimParams::DEFAULT_PULSE_LOW_A),
      pulsePeriod(SimParams::DEFAULT_PULSE_PERIOD_S)
{
}


// LoadProfile (Anthony): Selects a constant discharge current.
void LoadProfile::setConstant(double current)
{
    type = ProfileType::CONSTANT;
    constantCurrent = current;
}


// LoadProfile (Anthony): Selects a pulsed current: high for half the period, low for the other half.
void LoadProfile::setPulsed(double highCurrent, double lowCurrent, double period)
{
    type = ProfileType::PULSED;
    pulseHigh = highCurrent;
    pulseLow = lowCurrent;
    pulsePeriod = period;
}


// LoadProfile (Anthony): Loads time,current rows from a CSV file; returns false if the file is invalid.
bool LoadProfile::loadCSV(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Unable to open CSV file." << endl;
        return false;
    }

    vector<double> times;
    vector<double> currents;
    string line;

    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        stringstream ss(line);
        string timeText, currentText;

        getline(ss, timeText, ',');
        getline(ss, currentText, ',');

        double t, current;

        stringstream timeStream(timeText);
        stringstream currentStream(currentText);

        if (!(timeStream >> t) || !(currentStream >> current))
        {
            // Skip CSV column header
            if (timeText == "time")
            {
                continue;
            }

            cout << "Invalid CSV data." << endl;
            return false;
        }

        if (!isfinite(t) || !isfinite(current) ||
            t < 0 || current < 0)
        {
            cout << "Invalid CSV values." << endl;
            return false;
        }

        if (!times.empty() && t <= times.back())
        {
            cout << "CSV times must be increasing." << endl;
            return false;
        }

        times.push_back(t);
        currents.push_back(current);
    }

    file.close();

    // Check if CSV contains any load data
    if (times.empty())
    {
        cout << "CSV file is empty or contains no data." << endl;
        return false;
    }

    if (times[0] != 0)
    {
        cout << "CSV must start at time 0." << endl;
        return false;
    }

    csvTimes = times;
    csvCurrents = currents;

    type = ProfileType::CSV;

    return true;
}


// LoadProfile (Anthony): Returns the discharge current at the given time into the run.
double LoadProfile::getCurrent(double time) const
{
    if (type == ProfileType::CONSTANT)
    {
        return constantCurrent;
    }

    else if (type == ProfileType::PULSED)
    {
        if (pulsePeriod <= 0)
        {
            return 0;
        }

        double phase = fmod(time, pulsePeriod);

        if (phase < pulsePeriod / 2.0)
        {
            return pulseHigh;
        }
        else
        {
            return pulseLow;
        }
    }

    else if (type == ProfileType::CSV)
    {
        if (csvTimes.empty())
        {
            return 0;
        }

        if (time < csvTimes[0] || time > csvTimes.back())
        {
            return 0;
        }

        for (int i = static_cast<int>(csvTimes.size()) - 1; i >= 0; i--)
        {
            if (time >= csvTimes[i])
            {
                return csvCurrents[i];
            }
        }
    }

    return 0;
}


// LoadProfile (Anthony): Returns the selected profile type.
ProfileType LoadProfile::getType() const
{
    return type;
}
