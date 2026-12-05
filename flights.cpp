// flights.cpp - TransportItem, PassengerFlight, CargoFlight
#include "flights.h"

#include <iomanip>
#include <iostream>

using namespace std;

// ================= TransportItem =================

TransportItem::TransportItem(const string& flightNumber, const string& airline,
                             const int arrival, const int departure)
    : flightNumber_(flightNumber), airline_(airline), arrival_(arrival),
      departure_(departure), gate_(""), status_("Scheduled"), delay_(0) {
    if (flightNumber_.empty()) {
        throw ValidationError("Flight number cannot be empty");
    }
    if (airline_.empty()) {
        throw ValidationError("Airline cannot be empty");
    }
    if (departure_ <= arrival_) {
        departure_ += MINUTES_PER_DAY;      // departs the next day
    }
}

int TransportItem::getActualArrival() const {
    return arrival_ + delay_;
}

int TransportItem::getReadyTime() const {
    return getActualArrival() + turnaroundMinutes();    // virtual call
}

// Cannot leave before it is ready, and never before the schedule.
int TransportItem::getActualDeparture() const {
    return getReadyTime() > departure_ ? getReadyTime() : departure_;
}

// Spare minutes. Negative -> the turnaround does not fit -> AT RISK
int TransportItem::getSlack() const {
    return departure_ - getActualArrival() - turnaroundMinutes();
}

void TransportItem::setDelay(const int minutes) {
    if (minutes < 0 || minutes > MAX_DELAY_MINUTES) {
        throw ValidationError("Delay must be 0 to 720 minutes");
    }
    delay_ = minutes;
}

ostream& operator<<(ostream& out, const TransportItem& flight) {
    out << left << setw(8) << flight.getFlightNumber()
        << setw(10) << flight.getType()
        << setw(18) << flight.getAirline()
        << setw(10) << timeText(flight.getActualArrival())
        << setw(10) << timeText(flight.getActualDeparture())
        << setw(6) << (flight.getGate().empty() ? "-" : flight.getGate())
        << setw(7) << flight.getDelay()
        << setw(11) << flight.getStatus()
        << flight.details() << right;
    return out;
}

void printFlightHeader() {
    cout << left << setw(8) << "Flight" << setw(10) << "Type" << setw(18) << "Airline"
         << setw(10) << "Arrives" << setw(10) << "Departs" << setw(6) << "Gate"
         << setw(7) << "Delay" << setw(11) << "Status" << "Details" << right << '\n';
    cout << string(95, '-') << '\n';
}

// ================= PassengerFlight =================

PassengerFlight::PassengerFlight(const string& flightNumber, const string& airline,
                                 const int arrival, const int departure,
                                 const int passengers, const bool international)
    : TransportItem(flightNumber, airline, arrival, departure),
      passengers_(passengers), international_(international) {
    if (passengers_ < 1 || passengers_ > 600) {
        throw ValidationError("Passengers must be 1 to 600");
    }
}

string PassengerFlight::getType() const {
    return "Passenger";
}

// 20 min base + 1 min per 12 passengers (rounded up) + 15 if international
int PassengerFlight::turnaroundMinutes() const {
    const int boarding = (passengers_ + 11) / 12;
    return 20 + boarding + (international_ ? 15 : 0);
}

bool PassengerFlight::needsCargoGate() const {
    return false;
}

string PassengerFlight::details() const {
    return to_string(passengers_) + " pax, " + (international_ ? "international" : "domestic");
}

string PassengerFlight::csvDetails() const {
    return to_string(passengers_) + "," + (international_ ? "1" : "0");
}

// ================= CargoFlight =================

CargoFlight::CargoFlight(const string& flightNumber, const string& airline,
                         const int arrival, const int departure,
                         const int weightKg, const bool hazardous)
    : TransportItem(flightNumber, airline, arrival, departure),
      weightKg_(weightKg), hazardous_(hazardous) {
    if (weightKg_ < 1 || weightKg_ > 150000) {
        throw ValidationError("Cargo weight must be 1 to 150000 kg");
    }
}

string CargoFlight::getType() const {
    return "Cargo";
}

// 30 min base + 1 min per 5000 kg + 20 if hazardous
int CargoFlight::turnaroundMinutes() const {
    return 30 + weightKg_ / 5000 + (hazardous_ ? 20 : 0);
}

bool CargoFlight::needsCargoGate() const {
    return true;
}

string CargoFlight::details() const {
    return to_string(weightKg_) + " kg" + (hazardous_ ? ", hazardous" : "");
}

string CargoFlight::csvDetails() const {
    return to_string(weightKg_) + "," + (hazardous_ ? "1" : "0");
}
