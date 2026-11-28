// ServiceEvent.h
// One piece of ground-service work for a flight (fuel, cleaning, baggage...).
// Airport keeps all events in a LinkedList<ServiceEvent> ordered by start
// time, which gives a ready-made timeline when the list is traversed.

#ifndef SERVICEEVENT_H
#define SERVICEEVENT_H

#include "TimeHM.h"
#include "Types.h"

#include <iostream>
#include <string>

class ServiceEvent {
public:
    ServiceEvent();
    ServiceEvent(const std::string& id, const std::string& flightNumber, ServiceType type,
                 const TimeHM& start, int durationMinutes, bool completed = false);

    const std::string& getId() const;
    const std::string& getFlightNumber() const;
    ServiceType getType() const;
    const TimeHM& getStart() const;
    TimeHM getEnd() const;
    int getDurationMinutes() const;
    bool isCompleted() const;

    void setId(const std::string& id);
    void setFlightNumber(const std::string& flightNumber);
    void setType(ServiceType type);
    void setStart(const TimeHM& start);
    void setDurationMinutes(int durationMinutes);
    void setCompleted(bool completed);

    std::string toCSV() const;

    bool operator<(const ServiceEvent& other) const;    // earlier start first
    bool operator==(const ServiceEvent& other) const;   // same id
    friend std::ostream& operator<<(std::ostream& os, const ServiceEvent& event);

private:
    std::string id_;
    std::string flightNumber_;
    ServiceType type_;
    TimeHM start_;
    int durationMinutes_;
    bool completed_;
};

#endif // SERVICEEVENT_H
