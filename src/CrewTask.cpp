// CrewTask.cpp

#include "CrewTask.h"
#include "Validation.h"

#include <iomanip>
#include <sstream>

CrewTask::CrewTask()
    : id_("T0000"), flightNumber_("UNSET"), crewMember_("Unassigned"), role_("Ramp"),
      start_(), durationMinutes_(15), completed_(false) {}

CrewTask::CrewTask(const std::string& id, const std::string& flightNumber,
                   const std::string& crewMember, const std::string& role,
                   const TimeHM& start, int durationMinutes, bool completed)
    : id_(), flightNumber_(), crewMember_(), role_(), start_(start), durationMinutes_(15),
      completed_(completed) {
    setId(id);
    setFlightNumber(flightNumber);
    setCrewMember(crewMember);
    setRole(role);
    setDurationMinutes(durationMinutes);
}

const std::string& CrewTask::getId() const { return id_; }
const std::string& CrewTask::getFlightNumber() const { return flightNumber_; }
const std::string& CrewTask::getCrewMember() const { return crewMember_; }
const std::string& CrewTask::getRole() const { return role_; }
const TimeHM& CrewTask::getStart() const { return start_; }
int CrewTask::getDurationMinutes() const { return durationMinutes_; }
bool CrewTask::isCompleted() const { return completed_; }

void CrewTask::setId(const std::string& id) {
    const std::string clean = validation::normaliseId(id);
    validation::requireText(clean, "task id");
    id_ = clean;
}

void CrewTask::setFlightNumber(const std::string& flightNumber) {
    const std::string clean = validation::normaliseId(flightNumber);
    validation::requireText(clean, "flight number");
    flightNumber_ = clean;
}

void CrewTask::setCrewMember(const std::string& crewMember) {
    validation::requireText(crewMember, "crew member");
    crewMember_ = crewMember;
}

void CrewTask::setRole(const std::string& role) {
    validation::requireText(role, "role");
    role_ = role;
}

void CrewTask::setStart(const TimeHM& start) { start_ = start; }

void CrewTask::setDurationMinutes(int durationMinutes) {
    validation::requireRange(durationMinutes, 1, 480, "task duration (min)");
    durationMinutes_ = durationMinutes;
}

void CrewTask::setCompleted(bool completed) { completed_ = completed; }

std::string CrewTask::toCSV() const {
    std::ostringstream out;
    out << id_ << ',' << flightNumber_ << ',' << crewMember_ << ',' << role_ << ','
        << start_ << ',' << durationMinutes_ << ',' << (completed_ ? 1 : 0);
    return out.str();
}

bool CrewTask::operator==(const CrewTask& other) const { return id_ == other.id_; }

std::ostream& operator<<(std::ostream& os, const CrewTask& task) {
    os << std::left << std::setw(6) << task.id_ << " " << std::setw(8) << task.flightNumber_
       << std::setw(16) << task.crewMember_ << std::setw(12) << task.role_
       << task.start_ << " (" << task.durationMinutes_ << "m) "
       << (task.completed_ ? "[DONE]" : "[open]");
    return os;
}
