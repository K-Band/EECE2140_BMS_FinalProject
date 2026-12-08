// event_log.h - timestamped log of charge/discharge and fault events (Anthony)
#ifndef EVENT_LOG_H
#define EVENT_LOG_H

#include <string>
#include <vector>

struct Event {
    double time;          // simulation time (s)
    std::string message;
};

// Timestamped record of warnings, faults, and charge/discharge events.
class EventLog {
public:
    // time: s; message: event text. Adds one timestamped event.
    void add(double time, const std::string& message);

    // Prints every event with its time in s.
    void print() const;

    // Removes all events.
    void clear();

    // Returns the number of events.
    int size() const;

private:
    std::vector<Event> events;
};

#endif
