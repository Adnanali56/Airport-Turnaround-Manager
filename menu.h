// menu.h - input helpers + Menu class (only input/output; all rules live in Airport)
#ifndef MENU_H
#define MENU_H

#include <string>

#include "airport.h"

// ---------------- input helpers: keep asking until the input is valid ----------------
std::string readLine(const std::string& prompt);                    // throws InputClosedError
int readInt(const std::string& prompt, const int low, const int high);
std::string readText(const std::string& prompt);                    // not empty, no commas
std::string readId(const std::string& prompt);                      // upper case: pa205 -> PA205
int readTime(const std::string& prompt);                            // HH:MM -> minutes
bool readYesNo(const std::string& prompt);

// ---------------- Menu ----------------
class Menu {
public:
    explicit Menu(Airport& airport);
    void run();

private:
    Airport& airport_;

    void addPassengerFlight();
    void addCargoFlight();
    void addGate();
    void searchFlight() const;
    void showAll() const;
    void assignGate();
    void applyDelay();
    void releaseNext();
    void eventsMenu();
    void reportsMenu() const;
    void rotationMenu();
    void deleteFlight();
    void filesMenu();
    void runBenchmark() const;
    void printRotation() const;
};

#endif
