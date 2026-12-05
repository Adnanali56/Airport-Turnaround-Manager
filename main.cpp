// main.cpp - Airport Gate & Flight Turnaround Manager
// Adnan Mustafa Ali - CSC-3422 / CSC-6021 Data Structures II
//
// Build:  g++ -std=c++17 -Wall -Wextra -o airport *.cpp
// Run:    ./airport
//
// Files:
//   common.h / common.cpp ............ error classes, constants, time helpers
//   linkedlist.h / linkedlist.tpp .... LinkedList<T> (also circular)
//   hashtable.h / hashtable.tpp ...... HashTable<V>  (separate chaining)
//   priorityqueue.h / .tpp ........... PriorityQueue<T> (binary min-heap)
//   flights.h / flights.cpp .......... TransportItem, PassengerFlight, CargoFlight
//   airport.h / airport.cpp .......... Gate, ServiceEvent, DepartureSlot, SortRow, Airport
//   menu.h / menu.cpp ................ input helpers + Menu
//   main.cpp ......................... starts the program
#include <iostream>

#include "airport.h"
#include "menu.h"

using namespace std;

int main() {
    Airport airport;
    try {
        int skipped = 0;
        if (airport.load(skipped)) {
            cout << "Loaded " << airport.flightCount() << " flights and " << airport.gateCount()
                 << " gates from the data files (skipped " << skipped << " bad lines).\n";
        } else {
            airport.loadDemoData();
            cout << "No data files yet - loaded the demo day ("
                 << airport.flightCount() << " flights).\n";
        }
        Menu menu(airport);
        menu.run();
    } catch (const InputClosedError&) {
        airport.save();
        cout << "\nInput ended - data saved. Goodbye!\n";
    } catch (const exception& e) {
        cout << "Unexpected error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
