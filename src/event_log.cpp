
#include "event_log.h"
#include <iostream>
#include <iomanip>

void EventLog::add(double time, const std::string& message) {
    events.push_back({time, message});
}

void EventLog::print() const {
    if (events.empty()) {
        std::cout << "Event log is empty.\n";
        return;
    }

    // Save the original output formatting
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();

    // Display timestamps with one decimal place
    for (const Event& e : events) {
        std::cout << std::right
                  << std::fixed
                  << std::setprecision(1)
                  << std::setw(8)
                  << e.time << " s: "
                  << e.message << "\n";
    }

    // Restore the original output formatting
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

void EventLog::clear() { events.clear(); }

int EventLog::size() const { return static_cast<int>(events.size()); }
