// flights.h - flight classes: inheritance + polymorphism
//   TransportItem (abstract)
//      |-- PassengerFlight : 20 + ceil(passengers / 12) (+15 international)
//      |-- CargoFlight     : 30 + kg / 5000            (+20 hazardous)
#ifndef FLIGHTS_H
#define FLIGHTS_H

#include <ostream>
#include <string>

#include "common.h"

class TransportItem {
public:
    TransportItem(const std::string& flightNumber, const std::string& airline,
                  const int arrival, const int departure);
    virtual ~TransportItem() {}     // virtual: delete through a base pointer is safe

    // ---- each flight type MUST define these (pure virtual) ----
    virtual std::string getType() const = 0;
    virtual int turnaroundMinutes() const = 0;
    virtual bool needsCargoGate() const = 0;
    virtual std::string details() const = 0;        // e.g. "180 pax, domestic"
    virtual std::string csvDetails() const = 0;     // e.g. "180,0"

    // ---- shared logic, written ONCE, uses the virtual rule ----
    int getActualArrival() const;
    int getReadyTime() const;
    int getActualDeparture() const;
    int getSlack() const;

    // ---- getters ----
    const std::string& getFlightNumber() const { return flightNumber_; }
    const std::string& getAirline() const { return airline_; }
    int getArrival() const { return arrival_; }
    int getDeparture() const { return departure_; }
    const std::string& getGate() const { return gate_; }
    const std::string& getStatus() const { return status_; }
    int getDelay() const { return delay_; }

    // ---- setters ----
    void setGate(const std::string& gate) { gate_ = gate; }
    void setStatus(const std::string& status) { status_ = status; }
    void setDelay(const int minutes);               // validates 0-720

private:
    std::string flightNumber_;
    std::string airline_;
    int arrival_;           // minutes after midnight
    int departure_;
    std::string gate_;      // "" = no gate yet
    std::string status_;    // Scheduled, Delayed, Departed
    int delay_;             // arrival delay in minutes
};

// Prints one table row. Calls the virtual functions -> right version per type.
std::ostream& operator<<(std::ostream& out, const TransportItem& flight);
void printFlightHeader();

class PassengerFlight : public TransportItem {
public:
    PassengerFlight(const std::string& flightNumber, const std::string& airline,
                    const int arrival, const int departure,
                    const int passengers, const bool international);

    std::string getType() const override;
    int turnaroundMinutes() const override;
    bool needsCargoGate() const override;
    std::string details() const override;
    std::string csvDetails() const override;

private:
    int passengers_;
    bool international_;
};

class CargoFlight : public TransportItem {
public:
    CargoFlight(const std::string& flightNumber, const std::string& airline,
                const int arrival, const int departure,
                const int weightKg, const bool hazardous);

    std::string getType() const override;
    int turnaroundMinutes() const override;
    bool needsCargoGate() const override;
    std::string details() const override;
    std::string csvDetails() const override;

private:
    int weightKg_;
    bool hazardous_;
};

#endif
