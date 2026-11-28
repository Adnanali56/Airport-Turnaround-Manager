// TransportItem.cpp

#include "TransportItem.h"
#include "Exceptions.h"
#include "Validation.h"

#include <iomanip>
#include <sstream>

namespace {
const int MAX_DELAY_MINUTES = 720;    // 12 hours
const int MAX_GROUND_MINUTES = 720;   // 12 hours
}

TransportItem::TransportItem()
    : flightNumber_("UNSET"), airline_("Unknown"), origin_("UNK"), destination_("UNK"),
      arrival_(), departure_(60), gateId_(), delayMinutes_(0), status_(FlightStatus::Scheduled) {}

TransportItem::TransportItem(const std::string& flightNumber, const std::string& airline,
                             const std::string& origin, const std::string& destination,
                             const TimeHM& arrival, const TimeHM& departure)
    : flightNumber_(), airline_(), origin_(), destination_(), arrival_(), departure_(),
      gateId_(), delayMinutes_(0), status_(FlightStatus::Scheduled) {
    setFlightNumber(flightNumber);
    setAirline(airline);
    setOrigin(origin);
    setDestination(destination);
    setSchedule(arrival, departure);
}

TransportItem::TransportItem(const TransportItem& other)
    : flightNumber_(other.flightNumber_), airline_(other.airline_), origin_(other.origin_),
      destination_(other.destination_), arrival_(other.arrival_), departure_(other.departure_),
      gateId_(other.gateId_), delayMinutes_(other.delayMinutes_), status_(other.status_) {}

TransportItem& TransportItem::operator=(const TransportItem& other) {
    if (this != &other) {
        flightNumber_ = other.flightNumber_;
        airline_ = other.airline_;
        origin_ = other.origin_;
        destination_ = other.destination_;
        arrival_ = other.arrival_;
        departure_ = other.departure_;
        gateId_ = other.gateId_;
        delayMinutes_ = other.delayMinutes_;
        status_ = other.status_;
    }
    return *this;
}

TransportItem::~TransportItem() = default;

// ----- Derived timing values -----

TimeHM TransportItem::getEffectiveArrival() const {
    return arrival_ + delayMinutes_;
}

TimeHM TransportItem::getEffectiveDeparture() const {
    // requiredTurnaroundMinutes() is virtual: Passenger and Cargo differ.
    const TimeHM earliestReady = getEffectiveArrival() + requiredTurnaroundMinutes();
    return earliestReady > departure_ ? earliestReady : departure_;
}

int TransportItem::getScheduledGroundMinutes() const {
    return departure_ - arrival_;
}

int TransportItem::getTurnaroundSlack() const {
    return (departure_ - getEffectiveArrival()) - requiredTurnaroundMinutes();
}

bool TransportItem::isAtRisk() const {
    return getTurnaroundSlack() < 0;
}

// ----- Getters -----

const std::string& TransportItem::getFlightNumber() const { return flightNumber_; }
const std::string& TransportItem::getAirline() const { return airline_; }
const std::string& TransportItem::getOrigin() const { return origin_; }
const std::string& TransportItem::getDestination() const { return destination_; }
const TimeHM& TransportItem::getArrival() const { return arrival_; }
const TimeHM& TransportItem::getDeparture() const { return departure_; }
const std::string& TransportItem::getGateId() const { return gateId_; }
int TransportItem::getDelayMinutes() const { return delayMinutes_; }
FlightStatus TransportItem::getStatus() const { return status_; }
bool TransportItem::hasGate() const { return !gateId_.empty(); }

// ----- Setters -----

void TransportItem::setFlightNumber(const std::string& flightNumber) {
    const std::string clean = validation::normaliseId(flightNumber);
    validation::requireText(clean, "flight number");
    if (clean.size() < 3 || clean.size() > 8) {
        throw ValidationException("flight number must be 3-8 characters");
    }
    flightNumber_ = clean;
}

void TransportItem::setAirline(const std::string& airline) {
    validation::requireText(airline, "airline");
    airline_ = airline;
}

void TransportItem::setOrigin(const std::string& origin) {
    const std::string clean = validation::normaliseId(origin);
    validation::requireText(clean, "origin");
    origin_ = clean;
}

void TransportItem::setDestination(const std::string& destination) {
    const std::string clean = validation::normaliseId(destination);
    validation::requireText(clean, "destination");
    destination_ = clean;
}

void TransportItem::setSchedule(const TimeHM& arrival, const TimeHM& departure) {
    // Invariant: the aircraft must arrive before it leaves.
    if (!(arrival < departure)) {
        throw ValidationException("departure must be later than arrival");
    }
    if (arrival.isNextDay()) {
        throw ValidationException("scheduled arrival must be on the operating day (00:00-23:59)");
    }
    if (departure - arrival > MAX_GROUND_MINUTES) {
        throw ValidationException("scheduled ground time cannot exceed 12 hours");
    }
    arrival_ = arrival;
    departure_ = departure;
}

void TransportItem::setGateId(const std::string& gateId) {
    gateId_ = validation::normaliseId(gateId);   // empty string = unassigned
}

void TransportItem::setDelayMinutes(int delayMinutes) {
    validation::requireRange(delayMinutes, 0, MAX_DELAY_MINUTES, "delay minutes");
    delayMinutes_ = delayMinutes;
}

void TransportItem::setStatus(FlightStatus status) { status_ = status; }

// ----- Output -----

std::string TransportItem::toCSV() const {
    // Type column is written by the derived class first; see derived toCSV().
    std::ostringstream out;
    out << flightNumber_ << ',' << airline_ << ',' << origin_ << ',' << destination_ << ','
        << arrival_ << ',' << departure_ << ',' << gateId_ << ','
        << toString(status_) << ',' << delayMinutes_;
    return out.str();
}

void TransportItem::print(std::ostream& os) const {
    os << std::left << std::setw(9) << flightNumber_
       << std::setw(10) << getType()
       << std::setw(16) << airline_ << ' '
       << origin_ << "->" << std::setw(5) << destination_
       << " ARR " << arrival_ << "  DEP " << departure_
       << "  Gate " << std::setw(4) << (gateId_.empty() ? "--" : gateId_)
       << " " << std::setw(9) << toString(status_);
    if (delayMinutes_ > 0) {
        os << " delay " << delayMinutes_ << "m -> ETD " << getEffectiveDeparture();
    }
}

// ----- Operators -----

bool TransportItem::operator==(const TransportItem& other) const {
    return flightNumber_ == other.flightNumber_;
}

bool TransportItem::operator<(const TransportItem& other) const {
    return getEffectiveDeparture() < other.getEffectiveDeparture();
}

std::ostream& operator<<(std::ostream& os, const TransportItem& item) {
    item.print(os);          // virtual dispatch: derived print() runs
    return os;
}
