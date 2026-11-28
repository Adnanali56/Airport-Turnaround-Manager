// PassengerFlight.cpp

#include "PassengerFlight.h"
#include "Exceptions.h"
#include "Validation.h"

#include <sstream>

PassengerFlight::PassengerFlight()
    : TransportItem(), passengerCount_(0), connectingPassengers_(0), international_(false) {}

PassengerFlight::PassengerFlight(const std::string& flightNumber, const std::string& airline,
                                 const std::string& origin, const std::string& destination,
                                 const TimeHM& arrival, const TimeHM& departure,
                                 int passengerCount, int connectingPassengers, bool international)
    : TransportItem(flightNumber, airline, origin, destination, arrival, departure),
      passengerCount_(0), connectingPassengers_(0), international_(international) {
    setPassengers(passengerCount, connectingPassengers);
}

PassengerFlight::PassengerFlight(const PassengerFlight& other)
    : TransportItem(other),                       // copy the base part first
      passengerCount_(other.passengerCount_),
      connectingPassengers_(other.connectingPassengers_),
      international_(other.international_) {}

std::string PassengerFlight::getType() const { return "Passenger"; }

int PassengerFlight::requiredTurnaroundMinutes() const {
    const int boardingMinutes = (passengerCount_ + 11) / 12;     // ceil(pax / 12)
    return 20 + boardingMinutes + (international_ ? 15 : 0);
}

int PassengerFlight::priorityScore() const {
    return connectingPassengers_ / 10 + (international_ ? 5 : 0);
}

GateSize PassengerFlight::requiredGateSize() const {
    if (passengerCount_ <= 90) return GateSize::Regional;
    if (passengerCount_ <= 220) return GateSize::Narrow;
    return GateSize::Wide;
}

bool PassengerFlight::needsCargoGate() const { return false; }

TransportItem* PassengerFlight::clone() const {
    return new PassengerFlight(*this);             // uses copy constructor
}

std::string PassengerFlight::toCSV() const {
    std::ostringstream out;
    out << "P," << TransportItem::toCSV() << ',' << passengerCount_ << ','
        << connectingPassengers_ << ',' << (international_ ? 1 : 0);
    return out.str();
}

void PassengerFlight::print(std::ostream& os) const {
    TransportItem::print(os);                      // shared columns
    os << " | pax " << passengerCount_ << " (conn " << connectingPassengers_ << ")"
       << (international_ ? " INTL" : "")
       << " | turn " << requiredTurnaroundMinutes() << "m";
}

int PassengerFlight::getPassengerCount() const { return passengerCount_; }
int PassengerFlight::getConnectingPassengers() const { return connectingPassengers_; }
bool PassengerFlight::isInternational() const { return international_; }

void PassengerFlight::setPassengers(int passengerCount, int connectingPassengers) {
    validation::requireRange(passengerCount, 0, MAX_PASSENGERS, "passenger count");
    validation::requireRange(connectingPassengers, 0, passengerCount, "connecting passengers");
    passengerCount_ = passengerCount;
    connectingPassengers_ = connectingPassengers;
}

void PassengerFlight::setInternational(bool international) { international_ = international; }
