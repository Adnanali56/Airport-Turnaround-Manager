// ServiceEvent.cpp

#include "ServiceEvent.h"
#include "Validation.h"

#include <iomanip>
#include <sstream>

ServiceEvent::ServiceEvent()
    : id_("E0000"), flightNumber_("UNSET"), type_(ServiceType::Fuel), start_(),
      durationMinutes_(10), completed_(false) {}

ServiceEvent::ServiceEvent(const std::string& id, const std::string& flightNumber,
                           ServiceType type, const TimeHM& start, int durationMinutes,
                           bool completed)
    : id_(), flightNumber_(), type_(type), start_(start), durationMinutes_(10),
      completed_(completed) {
    setId(id);
    setFlightNumber(flightNumber);
    setDurationMinutes(durationMinutes);
}

const std::string& ServiceEvent::getId() const { return id_; }
const std::string& ServiceEvent::getFlightNumber() const { return flightNumber_; }
ServiceType ServiceEvent::getType() const { return type_; }
const TimeHM& ServiceEvent::getStart() const { return start_; }
TimeHM ServiceEvent::getEnd() const { return start_ + durationMinutes_; }
int ServiceEvent::getDurationMinutes() const { return durationMinutes_; }
bool ServiceEvent::isCompleted() const { return completed_; }

void ServiceEvent::setId(const std::string& id) {
    const std::string clean = validation::normaliseId(id);
    validation::requireText(clean, "event id");
    id_ = clean;
}

void ServiceEvent::setFlightNumber(const std::string& flightNumber) {
    const std::string clean = validation::normaliseId(flightNumber);
    validation::requireText(clean, "flight number");
    flightNumber_ = clean;
}

void ServiceEvent::setType(ServiceType type) { type_ = type; }
void ServiceEvent::setStart(const TimeHM& start) { start_ = start; }

void ServiceEvent::setDurationMinutes(int durationMinutes) {
    validation::requireRange(durationMinutes, 1, 240, "service duration (min)");
    durationMinutes_ = durationMinutes;
}

void ServiceEvent::setCompleted(bool completed) { completed_ = completed; }

std::string ServiceEvent::toCSV() const {
    std::ostringstream out;
    out << id_ << ',' << flightNumber_ << ',' << toString(type_) << ',' << start_ << ','
        << durationMinutes_ << ',' << (completed_ ? 1 : 0);
    return out.str();
}

bool ServiceEvent::operator<(const ServiceEvent& other) const { return start_ < other.start_; }
bool ServiceEvent::operator==(const ServiceEvent& other) const { return id_ == other.id_; }

std::ostream& operator<<(std::ostream& os, const ServiceEvent& event) {
    os << std::left << std::setw(6) << event.id_ << " " << std::setw(8) << event.flightNumber_
       << std::setw(12) << toString(event.type_) << event.start_ << " - " << event.getEnd()
       << " (" << event.durationMinutes_ << "m) " << (event.completed_ ? "[DONE]" : "[open]");
    return os;
}
