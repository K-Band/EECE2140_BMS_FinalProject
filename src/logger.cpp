// logger.cpp - per-time-step CSV data logger (Anthony)
#include "logger.h"
#include "sim_params.h"

// Logger (Anthony): Creates a disabled logger with the default file name.
Logger::Logger() : enabled(false), fileName(SimParams::DEFAULT_LOG_FILE) {}

// Logger (Anthony): Closes the log file if it is still open.
Logger::~Logger()
{
    disable();
}

// Logger (Anthony): Opens the CSV file and writes the header row; returns false on failure.
bool Logger::enable(const std::string& filename)
{
    disable();

    fileName = filename;
    file.open(fileName);

    if (!file.is_open())
    {
        return false;
    }

    file << "Time,Voltage,Current,SOC,EstimatedSOC,Temperature,Faulted\n";

    enabled = true;
    return true;
}

// Logger (Anthony): Closes the CSV file and stops logging.
void Logger::disable()
{
    if (file.is_open())
    {
        file.close();
    }

    enabled = false;
}

// Logger (Anthony): Returns true while logging is on.
bool Logger::isEnabled() const
{
    return enabled;
}

// Logger (Anthony): Returns the current log file name.
std::string Logger::getFileName() const
{
    return fileName;
}

// Logger (Anthony): Writes one CSV row for the current time step.
void Logger::logRow(double time, double voltage, double current, double soc,
                    double estimatedSoc, double temperature, bool faulted)
{
    if (!enabled || !file.is_open())
    {
        return;
    }

    file << time << ","
         << voltage << ","
         << current << ","
         << soc << ","
         << estimatedSoc << ","
         << temperature << ","
         << faulted << "\n";
}
