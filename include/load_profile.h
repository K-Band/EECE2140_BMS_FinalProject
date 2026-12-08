// load_profile.h - constant, pulsed, and CSV discharge current profiles (Anthony)
#ifndef LOAD_PROFILE_H
#define LOAD_PROFILE_H

#include <string>
#include <vector>

enum class ProfileType { CONSTANT, PULSED, CSV };

// Discharge current as a function of time. Currents are positive (discharge).
class LoadProfile {
public:
    // Starts with the default constant-current profile from sim_params.h.
    LoadProfile();

    // current: A. Selects a constant discharge current.
    void setConstant(double current);

    // highCurrent, lowCurrent: A; period: s (half high, half low). Selects a pulsed current.
    void setPulsed(double highCurrent, double lowCurrent, double period);

    // filename: CSV with "time,current" rows (s, A). Returns false if the file is invalid.
    bool loadCSV(const std::string& filename);

    // time: s since the start of the run. Returns the discharge current in A.
    double getCurrent(double time) const;

    // Returns the selected profile type.
    ProfileType getType() const;

private:
    ProfileType type;
    double constantCurrent;
    double pulseHigh;
    double pulseLow;
    double pulsePeriod;          // s, full period (half high, half low)
    std::vector<double> csvTimes;
    std::vector<double> csvCurrents;
};

#endif
