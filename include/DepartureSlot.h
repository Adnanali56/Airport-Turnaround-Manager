// DepartureSlot.h
// The element stored in the departure priority queue. It is a lightweight
// snapshot (flight number + effective departure + priority) so the heap does
// not hold pointers that could dangle if a flight is deleted.
//
// operator< defines "leaves first":
//   1. earlier effective departure time
//   2. if equal, higher priority score
//   3. if still equal, alphabetical flight number (deterministic order)

#ifndef DEPARTURESLOT_H
#define DEPARTURESLOT_H

#include "TimeHM.h"

#include <iostream>
#include <string>

class DepartureSlot {
public:
    DepartureSlot() : flightNumber_(), departure_(), priority_(0) {}
    DepartureSlot(const std::string& flightNumber, const TimeHM& departure, int priority)
        : flightNumber_(flightNumber), departure_(departure), priority_(priority) {}

    const std::string& getFlightNumber() const { return flightNumber_; }
    const TimeHM& getDeparture() const { return departure_; }
    int getPriority() const { return priority_; }

    bool operator<(const DepartureSlot& other) const {
        if (departure_ != other.departure_) return departure_ < other.departure_;
        if (priority_ != other.priority_) return priority_ > other.priority_;
        return flightNumber_ < other.flightNumber_;
    }

    friend std::ostream& operator<<(std::ostream& os, const DepartureSlot& slot) {
        os << slot.departure_ << "  " << slot.flightNumber_ << "  (priority " << slot.priority_ << ")";
        return os;
    }

private:
    std::string flightNumber_;
    TimeHM departure_;
    int priority_;
};

#endif // DEPARTURESLOT_H
