// menu.cpp - input helpers and the Menu class
#include "menu.h"

#include <chrono>
#include <iomanip>
#include <iostream>

#include "hashtable.h"
#include "linkedlist.h"

using namespace std;

// =====================================================================
// INPUT HELPERS - keep asking until the input is valid (no crashes)
// =====================================================================
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        throw InputClosedError();
    }
    // trim spaces at both ends
    const size_t first = line.find_first_not_of(" \t\r");
    if (first == string::npos) {
        return "";
    }
    const size_t last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

int readInt(const string& prompt, const int low, const int high) {
    while (true) {
        const string text = readLine(prompt);
        try {
            size_t used = 0;
            const int value = stoi(text, &used);
            if (used == text.size() && value >= low && value <= high) {
                return value;
            }
        } catch (const exception&) {
            // not a number -> ask again
        }
        cout << "  Please enter a whole number from " << low << " to " << high << ".\n";
    }
}

string readText(const string& prompt) {
    while (true) {
        const string text = readLine(prompt);
        if (text.empty()) {
            cout << "  This cannot be empty.\n";
        } else if (text.find(',') != string::npos) {
            cout << "  Please do not use commas.\n";
        } else {
            return text;
        }
    }
}

// Flight numbers and gate ids: upper case, e.g. "pa205" -> "PA205"
string readId(const string& prompt) {
    string text = readText(prompt);
    for (char& c : text) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return text;
}

int readTime(const string& prompt) {
    while (true) {
        try {
            return parseTime(readLine(prompt));
        } catch (const ValidationError& e) {
            cout << "  " << e.what() << '\n';
        }
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        const string text = readLine(prompt);
        if (text == "y" || text == "Y") {
            return true;
        }
        if (text == "n" || text == "N") {
            return false;
        }
        cout << "  Please type y or n.\n";
    }
}

// =====================================================================
// MENU - only input and output; all rules live in Airport
// =====================================================================
Menu::Menu(Airport& airport) : airport_(airport) {}

void Menu::run() {
    while (true) {
        cout << "\n========== Airport Turnaround Manager ==========\n"
             << "  1. Add passenger flight\n"
             << "  2. Add cargo flight\n"
             << "  3. Add gate\n"
             << "  4. Search flight (hash table)\n"
             << "  5. Show flights and gates\n"
             << "  6. Assign gate\n"
             << "  7. Apply delay\n"
             << "  8. Release next departure (heap)\n"
             << "  9. Service events (sorted list)\n"
             << " 10. Reports\n"
             << " 11. Gate rotation (circular list)\n"
             << " 12. Delete flight\n"
             << " 13. Save / load / demo data\n"
             << " 14. Performance test\n"
             << " 15. Save and exit\n";
        const int choice = readInt("Choose: ", 1, 15);
        if (choice == 15) {
            airport_.save();
            cout << "Saved to flights.csv, gates.csv, events.csv. Goodbye!\n";
            return;
        }
        try {
            switch (choice) {
                case 1: addPassengerFlight(); break;
                case 2: addCargoFlight(); break;
                case 3: addGate(); break;
                case 4: searchFlight(); break;
                case 5: showAll(); break;
                case 6: assignGate(); break;
                case 7: applyDelay(); break;
                case 8: releaseNext(); break;
                case 9: eventsMenu(); break;
                case 10: reportsMenu(); break;
                case 11: rotationMenu(); break;
                case 12: deleteFlight(); break;
                case 13: filesMenu(); break;
                case 14: runBenchmark(); break;
            }
        } catch (const AirportError& e) {
            cout << "  Error: " << e.what() << '\n';     // show it, keep running
        }
    }
}

void Menu::addPassengerFlight() {
    const string number = readId("Flight number: ");
    if (airport_.hasFlight(number)) {
        throw DuplicateError("Flight " + number);        // check before asking more
    }
    const string airline = readText("Airline: ");
    const int arrival = readTime("Arrival (HH:MM): ");
    const int departure = readTime("Departure (HH:MM): ");
    const int passengers = readInt("Passengers (1-600): ", 1, 600);
    const bool international = readYesNo("International? (y/n): ");

    airport_.addFlight(new PassengerFlight(number, airline, arrival, departure,
                                           passengers, international));
    const TransportItem& f = airport_.getFlight(number);
    cout << "Added " << number << ". Turnaround needed: " << f.turnaroundMinutes()
         << " min, slack: " << f.getSlack() << " min.\n";
}

void Menu::addCargoFlight() {
    const string number = readId("Flight number: ");
    if (airport_.hasFlight(number)) {
        throw DuplicateError("Flight " + number);
    }
    const string airline = readText("Airline: ");
    const int arrival = readTime("Arrival (HH:MM): ");
    const int departure = readTime("Departure (HH:MM): ");
    const int weight = readInt("Cargo weight kg (1-150000): ", 1, 150000);
    const bool hazardous = readYesNo("Hazardous? (y/n): ");

    airport_.addFlight(new CargoFlight(number, airline, arrival, departure, weight, hazardous));
    const TransportItem& f = airport_.getFlight(number);
    cout << "Added " << number << ". Turnaround needed: " << f.turnaroundMinutes()
         << " min, slack: " << f.getSlack() << " min.\n";
}

void Menu::addGate() {
    const string id = readId("Gate id: ");
    const bool cargo = readYesNo("Cargo gate? (y/n): ");
    airport_.addGate(id, cargo);
    cout << "Gate " << id << " added.\n";
}

void Menu::searchFlight() const {
    const string number = readId("Flight number: ");
    const auto start = chrono::steady_clock::now();
    const bool found = airport_.hasFlight(number);               // hash lookup
    const auto stop = chrono::steady_clock::now();
    const double microseconds = chrono::duration<double, micro>(stop - start).count();
    if (!found) {
        throw NotFoundError("Flight " + number);
    }
    const TransportItem& f = airport_.getFlight(number);
    printFlightHeader();
    cout << f << '\n';                                            // operator<<
    cout << "Turnaround " << f.turnaroundMinutes() << " min | ready "
         << timeText(f.getReadyTime()) << " | slack " << f.getSlack() << " min\n";
    cout << "Service events:\n";
    airport_.printEvents(number);
    cout << "Hash lookup took " << fixed << setprecision(2) << microseconds << " microseconds\n";
    cout.unsetf(ios::fixed);
}

void Menu::showAll() const {
    airport_.printFlights();
    cout << '\n';
    airport_.printGates();
}

void Menu::assignGate() {
    const string number = readId("Flight number: ");
    const string gate = readId("Gate id: ");
    airport_.assignGate(number, gate);
    cout << number << " assigned to gate " << gate << ".\n";
}

void Menu::applyDelay() {
    const string number = readId("Flight number: ");
    const TransportItem& f = airport_.getFlight(number);
    const int oldDeparture = f.getActualDeparture();
    const int minutes = readInt("Arrival delay in minutes (0-720): ", 0, MAX_DELAY_MINUTES);
    const string warning = airport_.applyDelay(number, minutes);
    cout << number << " (" << f.getType() << ", needs " << f.turnaroundMinutes()
         << " min) now arrives " << timeText(f.getActualArrival()) << ".\n"
         << "Departure: " << timeText(oldDeparture) << " -> " << timeText(f.getActualDeparture())
         << " (departure queue updated)\n";
    if (!warning.empty()) {
        cout << warning << '\n';
    }
}

void Menu::releaseNext() {
    const DepartureSlot slot = airport_.releaseNextDeparture();
    cout << "Released " << slot.getFlightNumber() << " at " << timeText(slot.getTime())
         << ". Its gate is free again.\n";
}

void Menu::eventsMenu() {
    cout << "  1. Add service event\n"
         << "  2. Show timeline\n"
         << "  3. Back\n";
    const int choice = readInt("Choose: ", 1, 3);
    if (choice == 1) {
        const string number = readId("Flight number: ");
        const int time = readTime("Time (HH:MM): ");
        const string description = readText("Description: ");
        airport_.addEvent(time, number, description);
        cout << "Event added in time order (" << airport_.eventCount() << " events).\n";
    } else if (choice == 2) {
        airport_.printEvents("");
    }
}

void Menu::reportsMenu() const {
    cout << "  1. Turnaround risk report\n"
         << "  2. Departure queue\n"
         << "  3. Hash table stats\n"
         << "  4. Back\n";
    const int choice = readInt("Choose: ", 1, 4);
    if (choice == 1) {
        airport_.printTurnaroundReport();
    } else if (choice == 2) {
        airport_.printDepartureQueue();
    } else if (choice == 3) {
        airport_.printHashStats();
    }
}

void Menu::printRotation() const {
    const LinkedList<string>& ring = airport_.gateRotation();
    if (ring.isEmpty()) {
        cout << "  Rotation is empty.\n";
        return;
    }
    cout << "  ";
    ring.forEach([](const string& gate) { cout << gate << " -> "; });
    cout << (ring.isCircular() ? "(back to " + ring.front() + ")" : "NULL") << '\n';
}

void Menu::rotationMenu() {
    while (true) {
        cout << "\n  --- Gate rotation (circular linked list) ---\n";
        printRotation();
        cout << "   1. Build from gates\n"
             << "   2. Show\n"
             << "   3. Has cycle? (Floyd)\n"
             << "   4. Is circular?\n"
             << "   5. Make circular\n"
             << "   6. Disconnect circle\n"
             << "   7. Reverse\n"
             << "   8. Rotate head by k\n"
             << "   9. Next gate (round-robin)\n"
             << "  10. Clear\n"
             << "  11. Back\n";
        const int choice = readInt("  Choose: ", 1, 11);
        if (choice == 11) {
            return;
        }
        try {
            LinkedList<string>& ring = airport_.gateRotation();
            switch (choice) {
                case 1: cout << "  Built a circular rotation of " << airport_.buildGateRotation()
                             << " gates.\n"; break;
                case 2: printRotation(); break;
                case 3: cout << "  hasCycle: " << (ring.hasCycle() ? "true" : "false") << '\n'; break;
                case 4: cout << "  isCircular: " << (ring.isCircular() ? "true" : "false") << '\n'; break;
                case 5: ring.makeCircular(); cout << "  Tail now points to head.\n"; break;
                case 6: ring.disconnectCircular(); cout << "  Tail now points to NULL.\n"; break;
                case 7: ring.reverse(); cout << "  Reversed.\n"; break;
                case 8: ring.rotate(readInt("  Rotate by k (-100 to 100): ", -100, 100));
                        cout << "  Rotated.\n"; break;
                case 9: cout << "  Next gate: " << airport_.nextGateInRotation() << '\n'; break;
                case 10: ring.clear(); cout << "  Cleared.\n"; break;
            }
        } catch (const AirportError& e) {
            cout << "  Error: " << e.what() << '\n';
        }
    }
}

void Menu::deleteFlight() {
    const string number = readId("Flight number: ");
    airport_.getFlight(number);                                  // throws if missing
    if (readYesNo("Delete " + number + " permanently? (y/n): ")) {
        airport_.removeFlight(number);
        cout << number << " deleted from the hash table, heap and timeline.\n";
    } else {
        cout << "Nothing deleted.\n";
    }
}

void Menu::filesMenu() {
    cout << "  1. Save\n"
         << "  2. Load saved files\n"
         << "  3. Load demo day\n"
         << "  4. Back\n";
    const int choice = readInt("Choose: ", 1, 4);
    if (choice == 1) {
        airport_.save();
        cout << "Saved " << airport_.flightCount() << " flights and " << airport_.gateCount()
             << " gates.\n";
    } else if (choice == 2) {
        int skipped = 0;
        if (airport_.load(skipped)) {
            cout << "Loaded " << airport_.flightCount() << " flights, " << airport_.gateCount()
                 << " gates. Skipped bad lines: " << skipped << '\n';
        } else {
            cout << "No saved files found.\n";
        }
    } else if (choice == 3) {
        airport_.loadDemoData();
        cout << "Demo day loaded: " << airport_.flightCount() << " flights, "
             << airport_.gateCount() << " gates.\n";
    }
}

// Times my HashTable against a plain linked-list scan for growing n.
void Menu::runBenchmark() const {
    const int sizes[] = {1000, 5000, 10000, 20000};
    const int searches = 1000;
    cout << setw(8) << "n" << setw(18) << "hash find (us)" << setw(18) << "list scan (us)"
         << setw(12) << "faster" << '\n';
    for (const int n : sizes) {
        HashTable<int> table(16);
        LinkedList<string> list;
        for (int i = 0; i < n; ++i) {
            const string key = "FL" + to_string(i);
            table.insert(key, i);
            list.pushBack(key);
        }
        const string target = "FL" + to_string(n - 1);     // last item = worst case for the list
        int found = 0;

        auto start = chrono::steady_clock::now();
        for (int s = 0; s < searches; ++s) {
            if (table.find(target) != nullptr) {
                ++found;
            }
        }
        const double hashTime =
            chrono::duration<double, micro>(chrono::steady_clock::now() - start).count() / searches;

        start = chrono::steady_clock::now();
        for (int s = 0; s < searches; ++s) {
            if (list.findIf([&target](const string& k) { return k == target; }) != nullptr) {
                ++found;
            }
        }
        const double listTime =
            chrono::duration<double, micro>(chrono::steady_clock::now() - start).count() / searches;

        cout << setw(8) << n << fixed << setprecision(3) << setw(18) << hashTime << setw(18)
             << listTime << setprecision(0) << setw(11) << listTime / hashTime << "x\n";
        cout.unsetf(ios::fixed);
        if (found != 2 * searches) {
            cout << "  (unexpected: a key was not found)\n";
        }
    }
    cout << "Hash stays flat (O(1)); the list scan grows with n (O(n)).\n";
}
