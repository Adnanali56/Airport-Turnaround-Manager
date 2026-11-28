// TransportItem.h
// Abstract base class for everything that uses a gate and needs a turnaround.
//
//                    TransportItem (abstract)
//                    |                      |
//          PassengerFlight              CargoFlight
//
// POLYMORPHIC TURNAROUND RULES: each derived class overrides
//   requiredTurnaroundMinutes()  - minimum ground time for this aircraft
//   priorityScore()              - tie-breaker in the departure queue
//   requiredGateSize()           - smallest gate it can use
//   needsCargoGate()             - cargo flights need a cargo-capable gate
// Airport calls these through TransportItem* without knowing the real type.
//
// Delay model: a delay is a late INBOUND arrival.
//   effectiveArrival   = scheduled arrival + delay
//   effectiveDeparture = max(scheduled departure,
//                            effectiveArrival + requiredTurnaroundMinutes())
// So a delay only pushes the departure back if it eats all the slack, and
// how much slack a flight has depends on its polymorphic turnaround rule.

#ifndef TRANSPORTITEM_H
#define TRANSPORTITEM_H

#include "TimeHM.h"
#include "Types.h"

#include <iostream>
#include <string>

class TransportItem {
public:
    TransportItem();
    TransportItem(const std::string& flightNumber, const std::string& airline,
                  const std::string& origin, const std::string& destination,
                  const TimeHM& arrival, const TimeHM& departure);
    TransportItem(const TransportItem& other);            // copy constructor
    TransportItem& operator=(const TransportItem& other);
    virtual ~TransportItem();                             // virtual: deleted via base pointer

    // ----- Polymorphic interface (pure virtual) -----
    virtual std::string getType() const = 0;              // "Passenger" / "Cargo"
    virtual int requiredTurnaroundMinutes() const = 0;
    virtual int priorityScore() const = 0;
    virtual GateSize requiredGateSize() const = 0;
    virtual bool needsCargoGate() const = 0;
    virtual TransportItem* clone() const = 0;             // "virtual copy constructor"

    // Derived classes extend these by calling the base version first.
    virtual std::string toCSV() const;
    virtual void print(std::ostream& os) const;

    // ----- Derived timing values (non-virtual, but use virtual rules) -----
    TimeHM getEffectiveArrival() const;
    TimeHM getEffectiveDeparture() const;
    int getScheduledGroundMinutes() const;   // departure - arrival
    int getTurnaroundSlack() const;          // minutes to spare (negative = at risk)
    bool isAtRisk() const;

    // ----- Getters -----
    const std::string& getFlightNumber() const;
    const std::string& getAirline() const;
    const std::string& getOrigin() const;
    const std::string& getDestination() const;
    const TimeHM& getArrival() const;
    const TimeHM& getDeparture() const;
    const std::string& getGateId() const;      // "" when unassigned
    int getDelayMinutes() const;
    FlightStatus getStatus() const;
    bool hasGate() const;

    // ----- Setters (validated) -----
    void setFlightNumber(const std::string& flightNumber);
    void setAirline(const std::string& airline);
    void setOrigin(const std::string& origin);
    void setDestination(const std::string& destination);
    void setSchedule(const TimeHM& arrival, const TimeHM& departure);
    void setGateId(const std::string& gateId);
    void setDelayMinutes(int delayMinutes);
    void setStatus(FlightStatus status);

    // ----- Operators -----
    bool operator==(const TransportItem& other) const;   // same flight number
    bool operator<(const TransportItem& other) const;    // earlier effective departure
    friend std::ostream& operator<<(std::ostream& os, const TransportItem& item);

private:
    std::string flightNumber_;
    std::string airline_;
    std::string origin_;
    std::string destination_;
    TimeHM arrival_;
    TimeHM departure_;
    std::string gateId_;
    int delayMinutes_;
    FlightStatus status_;
};

#endif // TRANSPORTITEM_H
