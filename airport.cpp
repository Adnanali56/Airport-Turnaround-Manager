// airport.cpp - Airport: all the rules, keeps every data structure in step
#include "airport.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

Airport::Airport() : flights_(16) {}

Airport::~Airport() {
    deleteAllFlights();
}

// ================= flights =================

bool Airport::hasFlight(const string& flightNumber) const {
    return flights_.contains(flightNumber);
}

void Airport::addFlight(TransportItem* flight) {
    if (flights_.contains(flight->getFlightNumber())) {
        const string number = flight->getFlightNumber();
        delete flight;                              // we own it, so we clean it up
        throw DuplicateError("Flight " + number);
    }
    flights_.insert(flight->getFlightNumber(), flight);
    if (flight->getStatus() != "Departed") {
        departures_.push(DepartureSlot(flight->getActualDeparture(), flight->getFlightNumber()));
    }
}

TransportItem& Airport::getFlight(const string& flightNumber) {
    TransportItem** found = flights_.find(flightNumber);
    if (found == nullptr) {
        throw NotFoundError("Flight " + flightNumber);
    }
    return **found;
}

const TransportItem& Airport::getFlight(const string& flightNumber) const {
    TransportItem* const* found = flights_.find(flightNumber);
    if (found == nullptr) {
        throw NotFoundError("Flight " + flightNumber);
    }
    return **found;
}

// Removes the flight from EVERY structure, then frees its memory.
void Airport::removeFlight(const string& flightNumber) {
    TransportItem* flight = &getFlight(flightNumber);           // throws if missing
    departures_.removeIf([&flightNumber](const DepartureSlot& s) {
        return s.getFlightNumber() == flightNumber;
    });
    events_.removeIf([&flightNumber](const ServiceEvent& e) {
        return e.getFlightNumber() == flightNumber;
    });
    flights_.remove(flightNumber);
    delete flight;
}

int Airport::flightCount() const {
    return flights_.size();
}

// ================= gates =================

void Airport::addGate(const string& id, const bool cargoGate) {
    const Gate* existing = gates_.findIf([&id](const Gate& g) { return g.getId() == id; });
    if (existing != nullptr) {
        throw DuplicateError("Gate " + id);
    }
    gates_.pushBack(Gate(id, cargoGate));
}

const Gate& Airport::getGate(const string& id) const {
    const Gate* gate = gates_.findIf([&id](const Gate& g) { return g.getId() == id; });
    if (gate == nullptr) {
        throw NotFoundError("Gate " + id);
    }
    return *gate;
}

void Airport::assignGate(const string& flightNumber, const string& gateId) {
    TransportItem& flight = getFlight(flightNumber);
    const Gate& gate = getGate(gateId);

    if (flight.getStatus() == "Departed") {
        throw ValidationError("Flight " + flightNumber + " has already departed");
    }
    if (flight.needsCargoGate() != gate.isCargoGate()) {        // virtual call
        throw ValidationError(flight.getType() + " flight " + flightNumber + " needs a " +
                              (flight.needsCargoGate() ? "cargo" : "passenger") +
                              " gate, but " + gateId + " is a " +
                              (gate.isCargoGate() ? "cargo" : "passenger") + " gate");
    }
    const string other = findConflict(flight, gateId);
    if (!other.empty()) {
        throw GateConflictError("Gate " + gateId + " is busy: " + flightNumber +
                                " would overlap " + other + " (includes 10-min buffer)");
    }
    flight.setGate(gateId);
}

int Airport::gateCount() const {
    return gates_.size();
}

// Returns the flight number that overlaps at this gate, or "" if the gate is free.
string Airport::findConflict(const TransportItem& flight, const string& gateId) const {
    string conflict = "";
    flights_.forEach([&](const string&, TransportItem* const& other) {
        const bool sameFlight = other == &flight;
        const bool otherGate = other->getGate() != gateId;
        const bool gone = other->getStatus() == "Departed";
        if (!sameFlight && !otherGate && !gone && timesOverlap(flight, *other)) {
            conflict = other->getFlightNumber();
        }
    });
    return conflict;
}

// A flight uses its gate from actual arrival until actual departure + 10 min.
bool Airport::timesOverlap(const TransportItem& a, const TransportItem& b) {
    const int aStart = a.getActualArrival();
    const int aEnd = a.getActualDeparture() + GATE_BUFFER_MINUTES;
    const int bStart = b.getActualArrival();
    const int bEnd = b.getActualDeparture() + GATE_BUFFER_MINUTES;
    return aStart < bEnd && bStart < aEnd;
}

// ================= operations =================

// Delay -> new departure time -> take the old heap entry out, push the new one.
string Airport::applyDelay(const string& flightNumber, const int minutes) {
    TransportItem& flight = getFlight(flightNumber);
    if (flight.getStatus() == "Departed") {
        throw ValidationError("Flight " + flightNumber + " has already departed");
    }
    flight.setDelay(minutes);
    flight.setStatus(minutes > 0 ? "Delayed" : "Scheduled");

    departures_.removeIf([&flightNumber](const DepartureSlot& s) {    // O(n)
        return s.getFlightNumber() == flightNumber;
    });
    departures_.push(DepartureSlot(flight.getActualDeparture(), flightNumber));  // O(log n)

    if (!flight.getGate().empty()) {
        const string other = findConflict(flight, flight.getGate());
        if (!other.empty()) {
            return "WARNING: " + flightNumber + " now overlaps " + other + " at gate " +
                   flight.getGate() + ". Move one of them (option 6).";
        }
    }
    return "";
}

DepartureSlot Airport::releaseNextDeparture() {
    const DepartureSlot next = departures_.pop();               // O(log n)
    TransportItem& flight = getFlight(next.getFlightNumber());
    flight.setStatus("Departed");
    flight.setGate("");                                         // gate is free again
    return next;
}

// ================= service events =================

void Airport::addEvent(const int time, const string& flightNumber, const string& description) {
    getFlight(flightNumber);                                    // throws if missing
    events_.insertSorted(ServiceEvent(time, flightNumber, description));
}

int Airport::eventCount() const {
    return events_.size();
}

// ================= printing / reports =================

// Flights sorted by departure time (hash table has no order, so sort first)
void Airport::printFlights() const {
    LinkedList<SortRow> sorted;
    flights_.forEach([&sorted](const string&, TransportItem* const& f) {
        sorted.insertSorted(SortRow(f->getActualDeparture(), f));
    });
    printFlightHeader();
    sorted.forEach([](const SortRow& row) { cout << row.getFlight() << '\n'; });
    cout << flights_.size() << " flight(s)\n";
}

void Airport::printGates() const {
    cout << left << setw(6) << "Gate" << setw(11) << "Type" << "Flights using it\n" << right;
    cout << string(40, '-') << '\n';
    gates_.forEach([this](const Gate& gate) {
        string users = "";
        flights_.forEach([&](const string& number, TransportItem* const& f) {
            if (f->getGate() == gate.getId()) {
                users += number + " ";
            }
        });
        cout << left << setw(6) << gate.getId() << setw(11)
             << (gate.isCargoGate() ? "Cargo" : "Passenger")
             << (users.empty() ? "(free)" : users) << right << '\n';
    });
}

void Airport::printEvents(const string& onlyFlight) const {
    int shown = 0;
    events_.forEach([&](const ServiceEvent& e) {
        if (onlyFlight.empty() || e.getFlightNumber() == onlyFlight) {
            cout << "  " << timeText(e.getTime()) << "  " << left << setw(8)
                 << e.getFlightNumber() << right << e.getDescription() << '\n';
            ++shown;
        }
    });
    if (shown == 0) {
        cout << "  (no service events)\n";
    }
}

// Ranked by slack, smallest first -> the riskiest flights are at the top.
void Airport::printTurnaroundReport() const {
    LinkedList<SortRow> ranked;
    flights_.forEach([&ranked](const string&, TransportItem* const& f) {
        if (f->getStatus() != "Departed") {
            ranked.insertSorted(SortRow(f->getSlack(), f));
        }
    });
    cout << left << setw(8) << "Flight" << setw(10) << "Type" << setw(10) << "Arrives"
         << setw(7) << "Turn" << setw(10) << "Departs" << setw(7) << "Slack" << "Risk\n" << right;
    cout << string(60, '-') << '\n';
    int atRisk = 0;
    ranked.forEach([&atRisk](const SortRow& row) {
        const TransportItem& f = row.getFlight();
        const bool risky = f.getSlack() < 0;
        if (risky) {
            ++atRisk;
        }
        cout << left << setw(8) << f.getFlightNumber() << setw(10) << f.getType()
             << setw(10) << timeText(f.getActualArrival())
             << setw(7) << (to_string(f.turnaroundMinutes()) + "m")
             << setw(10) << timeText(f.getActualDeparture())
             << setw(7) << f.getSlack() << (risky ? "AT RISK" : "ok") << right << '\n';
    });
    cout << atRisk << " flight(s) at risk\n";
}

// Pops a COPY of the heap (copy constructor), so the real queue is unchanged.
void Airport::printDepartureQueue() const {
    PriorityQueue<DepartureSlot> copy = departures_;
    int position = 1;
    while (!copy.isEmpty()) {
        const DepartureSlot slot = copy.pop();
        cout << "  " << setw(2) << position << ". " << timeText(slot.getTime()) << "  "
             << slot.getFlightNumber() << '\n';
        ++position;
    }
    if (position == 1) {
        cout << "  (queue is empty)\n";
    }
}

void Airport::printHashStats() const {
    cout << "  Flights stored : " << flights_.size() << '\n'
         << "  Buckets        : " << flights_.bucketCount() << '\n'
         << "  Load factor    : " << fixed << setprecision(2) << flights_.loadFactor()
         << " (grows at 0.75)\n"
         << "  Longest chain  : " << flights_.longestChain() << '\n';
    cout.unsetf(ios::fixed);
}

// ================= gate rotation (circular list) =================

// Copies every gate id into the list, then joins the tail to the head.
int Airport::buildGateRotation() {
    gateRotation_.clear();
    gates_.forEach([this](const Gate& g) { gateRotation_.pushBack(g.getId()); });
    if (!gateRotation_.isEmpty()) {
        gateRotation_.makeCircular();
    }
    return gateRotation_.size();
}

// Round-robin: take the gate at the front, then move the head one step.  O(1)
string Airport::nextGateInRotation() {
    if (gateRotation_.isEmpty()) {
        throw AirportError("Gate rotation is empty. Build it first (option 1)");
    }
    const string gate = gateRotation_.front();
    gateRotation_.rotate(1);
    return gate;
}

LinkedList<string>& Airport::gateRotation() {
    return gateRotation_;
}

const LinkedList<string>& Airport::gateRotation() const {
    return gateRotation_;
}

// ================= files / demo =================

// flights.csv: type,number,airline,arrival,departure,delay,gate,status,detail1,detail2
void Airport::save() const {
    ofstream gateFile("gates.csv");
    ofstream flightFile("flights.csv");
    ofstream eventFile("events.csv");
    if (!gateFile || !flightFile || !eventFile) {
        throw AirportError("Could not write the data files");
    }
    gates_.forEach([&gateFile](const Gate& g) {
        gateFile << g.getId() << ',' << (g.isCargoGate() ? 1 : 0) << '\n';
    });
    flights_.forEach([&flightFile](const string&, TransportItem* const& f) {
        flightFile << (f->needsCargoGate() ? 'C' : 'P') << ',' << f->getFlightNumber() << ','
                   << f->getAirline() << ',' << f->getArrival() << ',' << f->getDeparture() << ','
                   << f->getDelay() << ',' << f->getGate() << ',' << f->getStatus() << ','
                   << f->csvDetails() << '\n';
    });
    events_.forEach([&eventFile](const ServiceEvent& e) {
        eventFile << e.getTime() << ',' << e.getFlightNumber() << ',' << e.getDescription() << '\n';
    });
}

// Splits "a,b,c" into parts[]. Returns how many parts.
static int splitCsv(const string& line, string parts[], const int maxParts) {
    stringstream stream(line);
    string part;
    int count = 0;
    while (count < maxParts && getline(stream, part, ',')) {
        parts[count] = part;
        ++count;
    }
    return count;
}

// Bad lines are skipped and counted, so one broken line does not stop the load.
bool Airport::load(int& skippedLines) {
    ifstream gateFile("gates.csv");
    ifstream flightFile("flights.csv");
    if (!gateFile || !flightFile) {
        return false;
    }
    clearAll();
    skippedLines = 0;
    string line;
    string parts[10];

    while (getline(gateFile, line)) {
        try {
            if (splitCsv(line, parts, 10) != 2) {
                throw ValidationError("wrong number of fields");
            }
            addGate(parts[0], parts[1] == "1");
        } catch (const exception&) {
            ++skippedLines;
        }
    }

    while (getline(flightFile, line)) {
        try {
            if (splitCsv(line, parts, 10) != 10) {
                throw ValidationError("wrong number of fields");
            }
            const int arrival = stoi(parts[3]);
            const int departure = stoi(parts[4]);
            TransportItem* flight = nullptr;
            if (parts[0] == "P") {
                flight = new PassengerFlight(parts[1], parts[2], arrival, departure,
                                             stoi(parts[8]), parts[9] == "1");
            } else if (parts[0] == "C") {
                flight = new CargoFlight(parts[1], parts[2], arrival, departure,
                                         stoi(parts[8]), parts[9] == "1");
            } else {
                throw ValidationError("unknown flight type");
            }
            flight->setDelay(stoi(parts[5]));
            flight->setGate(parts[6]);
            flight->setStatus(parts[7]);
            addFlight(flight);
        } catch (const exception&) {
            ++skippedLines;
        }
    }

    ifstream eventFile("events.csv");
    while (eventFile && getline(eventFile, line)) {
        try {
            if (splitCsv(line, parts, 10) != 3) {
                throw ValidationError("wrong number of fields");
            }
            addEvent(stoi(parts[0]), parts[1], parts[2]);
        } catch (const exception&) {
            ++skippedLines;
        }
    }
    return true;
}

// A made-up demo day (all data is synthetic)
void Airport::loadDemoData() {
    clearAll();
    addGate("A1", false);
    addGate("A2", false);
    addGate("A3", false);
    addGate("A4", false);
    addGate("C1", true);
    addGate("C2", true);

    addFlight(new PassengerFlight("SK101", "Skyline Air", parseTime("06:00"), parseTime("06:45"), 120, false));
    addFlight(new CargoFlight("MF221", "Midwest Freight", parseTime("06:40"), parseTime("08:10"), 90000, true));
    addFlight(new PassengerFlight("PA205", "Prairie Air", parseTime("07:20"), parseTime("08:30"), 180, false));
    addFlight(new PassengerFlight("LJ512", "Lakeshore Jet", parseTime("09:00"), parseTime("10:00"), 150, true));
    addFlight(new CargoFlight("NW94", "Northwind Cargo", parseTime("09:30"), parseTime("10:20"), 52000, false));
    addFlight(new PassengerFlight("CE733", "Cardinal Express", parseTime("11:00"), parseTime("11:40"), 70, false));
    addFlight(new PassengerFlight("RV310", "River Air", parseTime("13:15"), parseTime("14:00"), 200, true));
    addFlight(new CargoFlight("MF350", "Midwest Freight", parseTime("15:00"), parseTime("16:00"), 30000, false));

    assignGate("SK101", "A1");
    assignGate("MF221", "C1");
    assignGate("PA205", "A2");
    assignGate("LJ512", "A2");
    assignGate("NW94", "C2");
    assignGate("CE733", "A1");
    assignGate("RV310", "A3");

    addEvent(parseTime("07:25"), "PA205", "Cleaning");
    addEvent(parseTime("07:30"), "PA205", "Fueling");
    addEvent(parseTime("06:45"), "MF221", "Hazmat inspection");
    addEvent(parseTime("09:35"), "NW94", "Unload pallets");
    addEvent(parseTime("09:10"), "LJ512", "Catering");
}

void Airport::clearAll() {
    deleteAllFlights();
    flights_ = HashTable<TransportItem*>(16);
    gates_.clear();
    events_.clear();
    departures_ = PriorityQueue<DepartureSlot>();
    gateRotation_.clear();
}

void Airport::deleteAllFlights() {
    flights_.forEach([](const string&, TransportItem* const& f) { delete f; });
}
