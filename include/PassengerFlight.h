// PassengerFlight.h
// Derived class: a passenger aircraft turnaround.
//
// Turnaround rule: 20 min base + 1 min per 12 passengers (deplane, clean,
// board) + 15 min extra for international flights (security/catering).
// Gate size: <= 90 seats Regional, <= 220 Narrow, otherwise Wide.
// Priority: protects connecting passengers and international departures.

#ifndef PASSENGERFLIGHT_H
#define PASSENGERFLIGHT_H

#include "TransportItem.h"

class PassengerFlight : public TransportItem {
public:
    static const int MAX_PASSENGERS = 600;

    PassengerFlight();
    PassengerFlight(const std::string& flightNumber, const std::string& airline,
                    const std::string& origin, const std::string& destination,
                    const TimeHM& arrival, const TimeHM& departure,
                    int passengerCount, int connectingPassengers, bool international);
    PassengerFlight(const PassengerFlight& other);       // copy constructor
    PassengerFlight& operator=(const PassengerFlight& other) = default;
    ~PassengerFlight() override = default;

    // Overridden polymorphic rules
    std::string getType() const override;
    int requiredTurnaroundMinutes() const override;
    int priorityScore() const override;
    GateSize requiredGateSize() const override;
    bool needsCargoGate() const override;
    TransportItem* clone() const override;
    std::string toCSV() const override;
    void print(std::ostream& os) const override;

    // Getters / setters
    int getPassengerCount() const;
    int getConnectingPassengers() const;
    bool isInternational() const;
    void setPassengers(int passengerCount, int connectingPassengers);
    void setInternational(bool international);

private:
    int passengerCount_;
    int connectingPassengers_;
    bool international_;
};

#endif // PASSENGERFLIGHT_H
