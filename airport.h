// airport.h - Gate, ServiceEvent, DepartureSlot, SortRow and the Airport class
//   Airport OWNS every flight, gate and data structure (composition).
#ifndef AIRPORT_H
#define AIRPORT_H

#include <string>

#include "common.h"
#include "flights.h"
#include "hashtable.h"
#include "linkedlist.h"
#include "priorityqueue.h"

// ---------------- small classes ----------------
class Gate {
public:
    Gate(const std::string& id, const bool cargoGate) : id_(id), cargoGate_(cargoGate) {
        if (id_.empty()) {
            throw ValidationError("Gate id cannot be empty");
        }
    }

    const std::string& getId() const { return id_; }
    bool isCargoGate() const { return cargoGate_; }

private:
    std::string id_;
    bool cargoGate_;
};

class ServiceEvent {
public:
    ServiceEvent(const int time, const std::string& flightNumber, const std::string& description)
        : time_(time), flightNumber_(flightNumber), description_(description) {
        if (description_.empty()) {
            throw ValidationError("Description cannot be empty");
        }
    }

    int getTime() const { return time_; }
    const std::string& getFlightNumber() const { return flightNumber_; }
    const std::string& getDescription() const { return description_; }

    // Used by LinkedList::insertSorted -> timeline stays in time order
    bool operator<(const ServiceEvent& other) const { return time_ < other.time_; }

private:
    int time_;
    std::string flightNumber_;
    std::string description_;
};

// One entry in the departure heap: earliest time comes out first.
class DepartureSlot {
public:
    DepartureSlot() : time_(0), flightNumber_("") {}
    DepartureSlot(const int time, const std::string& flightNumber)
        : time_(time), flightNumber_(flightNumber) {}

    int getTime() const { return time_; }
    const std::string& getFlightNumber() const { return flightNumber_; }

    // Earlier time first; same time -> alphabetical flight number
    bool operator<(const DepartureSlot& other) const {
        if (time_ != other.time_) {
            return time_ < other.time_;
        }
        return flightNumber_ < other.flightNumber_;
    }

private:
    int time_;
    std::string flightNumber_;
};

// A flight plus a number to sort by (slack or departure time).
// Put in a LinkedList with insertSorted -> sorted report.
class SortRow {
public:
    SortRow(const int key, const TransportItem* flight) : key_(key), flight_(flight) {}

    int getKey() const { return key_; }
    const TransportItem& getFlight() const { return *flight_; }

    bool operator<(const SortRow& other) const { return key_ < other.key_; }

private:
    int key_;
    const TransportItem* flight_;
};

// ---------------- Airport ----------------
class Airport {
public:
    Airport();
    ~Airport();

    // One Airport owns the flights, so copying is switched off.
    Airport(const Airport&) = delete;
    Airport& operator=(const Airport&) = delete;

    // flights
    bool hasFlight(const std::string& flightNumber) const;
    void addFlight(TransportItem* flight);              // Airport takes ownership
    TransportItem& getFlight(const std::string& flightNumber);
    const TransportItem& getFlight(const std::string& flightNumber) const;
    void removeFlight(const std::string& flightNumber);
    int flightCount() const;

    // gates
    void addGate(const std::string& id, const bool cargoGate);
    const Gate& getGate(const std::string& id) const;
    void assignGate(const std::string& flightNumber, const std::string& gateId);
    int gateCount() const;

    // operations
    std::string applyDelay(const std::string& flightNumber, const int minutes);  // warning or ""
    DepartureSlot releaseNextDeparture();

    // service events
    void addEvent(const int time, const std::string& flightNumber, const std::string& description);
    int eventCount() const;

    // printing / reports
    void printFlights() const;
    void printGates() const;
    void printEvents(const std::string& onlyFlight) const;     // "" = all flights
    void printTurnaroundReport() const;
    void printDepartureQueue() const;
    void printHashStats() const;

    // gate rotation (circular list)
    int buildGateRotation();
    std::string nextGateInRotation();
    LinkedList<std::string>& gateRotation();
    const LinkedList<std::string>& gateRotation() const;

    // files / demo
    void save() const;
    bool load(int& skippedLines);       // false if there are no saved files
    void loadDemoData();
    void clearAll();

private:
    HashTable<TransportItem*> flights_;         // flight number -> flight (owned)
    LinkedList<Gate> gates_;
    LinkedList<ServiceEvent> events_;           // kept sorted by time
    PriorityQueue<DepartureSlot> departures_;   // earliest departure on top
    LinkedList<std::string> gateRotation_;      // circular, round-robin gates

    void deleteAllFlights();
    std::string findConflict(const TransportItem& flight, const std::string& gateId) const;
    static bool timesOverlap(const TransportItem& a, const TransportItem& b);
};

#endif
