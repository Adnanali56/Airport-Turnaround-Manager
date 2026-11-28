// CrewTask.h
// A task assigned to a (synthetic) ground-crew member for a flight's turnaround.

#ifndef CREWTASK_H
#define CREWTASK_H

#include "TimeHM.h"

#include <iostream>
#include <string>

class CrewTask {
public:
    CrewTask();
    CrewTask(const std::string& id, const std::string& flightNumber,
             const std::string& crewMember, const std::string& role,
             const TimeHM& start, int durationMinutes, bool completed = false);

    const std::string& getId() const;
    const std::string& getFlightNumber() const;
    const std::string& getCrewMember() const;
    const std::string& getRole() const;
    const TimeHM& getStart() const;
    int getDurationMinutes() const;
    bool isCompleted() const;

    void setId(const std::string& id);
    void setFlightNumber(const std::string& flightNumber);
    void setCrewMember(const std::string& crewMember);
    void setRole(const std::string& role);
    void setStart(const TimeHM& start);
    void setDurationMinutes(int durationMinutes);
    void setCompleted(bool completed);

    std::string toCSV() const;

    bool operator==(const CrewTask& other) const;
    friend std::ostream& operator<<(std::ostream& os, const CrewTask& task);

private:
    std::string id_;
    std::string flightNumber_;
    std::string crewMember_;
    std::string role_;
    TimeHM start_;
    int durationMinutes_;
    bool completed_;
};

#endif // CREWTASK_H
