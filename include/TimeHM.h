// TimeHM.h
// A small value class for a time of day stored as minutes after midnight.
// Times may run into the following days (up to day +2, 23:59) so that a
// late-evening delay does not wrap around to the morning. Next-day times
// print as "HH:MM+1" (or "+2").
//
// Overloaded operators: + (add minutes), - (difference in minutes),
// <, <=, >, >=, ==, != and << (stream output).

#ifndef TIMEHM_H
#define TIMEHM_H

#include <iostream>
#include <string>

class TimeHM {
public:
    static const int MINUTES_PER_DAY = 24 * 60;
    static const int MAX_MINUTES = 3 * MINUTES_PER_DAY - 1;   // day +2, 23:59

    TimeHM();                              // default: 00:00
    explicit TimeHM(int totalMinutes);     // throws ValidationException
    TimeHM(int hour, int minute);          // throws ValidationException

    // Getters
    int getTotalMinutes() const;
    int getHour() const;     // 0..23 (within its own day)
    int getMinute() const;
    bool isNextDay() const;

    // Setter with validation
    void setTotalMinutes(int totalMinutes);

    int getDayOffset() const;   // 0 = today, 1 = tomorrow, 2 = day after

    // Parse "HH:MM", "HH:MM+1" or "HH:MM+2". Throws ValidationException on bad text.
    static TimeHM parse(const std::string& text);
    std::string toString() const;

    // Operators
    TimeHM operator+(int minutes) const;          // later time
    int operator-(const TimeHM& other) const;     // minutes between two times
    bool operator<(const TimeHM& other) const;
    bool operator<=(const TimeHM& other) const;
    bool operator>(const TimeHM& other) const;
    bool operator>=(const TimeHM& other) const;
    bool operator==(const TimeHM& other) const;
    bool operator!=(const TimeHM& other) const;

    friend std::ostream& operator<<(std::ostream& os, const TimeHM& t);

private:
    int totalMinutes_;
};

#endif // TIMEHM_H
