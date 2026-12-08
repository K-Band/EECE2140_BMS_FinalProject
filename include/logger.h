// logger.h - per-time-step CSV data logger (Anthony)
#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <string>

// Writes one CSV row per simulation time step when enabled.
class Logger {
public:
    // Creates a disabled logger with the default file name.
    Logger();

    // Closes the log file if it is still open.
    ~Logger();

    // filename: path of the CSV to create. Writes the header row; returns false on failure.
    bool enable(const std::string& filename);

    // Closes the file and stops logging.
    void disable();

    // Returns true while logging is on.
    bool isEnabled() const;

    // Returns the current log file name.
    std::string getFileName() const;

    // time: s; voltage: V; current: A; soc, estimatedSoc: 0.0-1.0; temperature: C.
    // Writes one CSV row if logging is on.
    void logRow(double time, double voltage, double current, double soc,
                double estimatedSoc, double temperature, bool faulted);

private:
    std::ofstream file;
    bool enabled;
    std::string fileName;
};

#endif
