// common.cpp - time helpers
#include "common.h"

#include <cctype>
#include <iomanip>
#include <sstream>

using namespace std;

string timeText(const int minutes) {
    const int day = minutes / MINUTES_PER_DAY;
    const int inDay = minutes % MINUTES_PER_DAY;
    ostringstream out;
    out << setfill('0') << setw(2) << inDay / 60 << ':' << setw(2) << inDay % 60;
    if (day > 0) {
        out << "(+" << day << ")";
    }
    return out.str();
}

int parseTime(const string& text) {
    const bool shapeOk = text.size() == 5 && text[2] == ':' &&
                         isdigit(static_cast<unsigned char>(text[0])) &&
                         isdigit(static_cast<unsigned char>(text[1])) &&
                         isdigit(static_cast<unsigned char>(text[3])) &&
                         isdigit(static_cast<unsigned char>(text[4]));
    if (!shapeOk) {
        throw ValidationError("Time must look like HH:MM, for example 07:30");
    }
    const int hours = stoi(text.substr(0, 2));
    const int mins = stoi(text.substr(3, 2));
    if (hours > 23 || mins > 59) {
        throw ValidationError("Hours must be 00-23 and minutes 00-59");
    }
    return hours * 60 + mins;
}
