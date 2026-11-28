// TimeHM.cpp - implementation of the time-of-day value class.

#include "TimeHM.h"
#include "Exceptions.h"

#include <cctype>
#include <iomanip>
#include <sstream>

TimeHM::TimeHM() : totalMinutes_(0) {}

TimeHM::TimeHM(int totalMinutes) : totalMinutes_(0) {
    setTotalMinutes(totalMinutes);
}

TimeHM::TimeHM(int hour, int minute) : totalMinutes_(0) {
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        throw ValidationException("time must be between 00:00 and 23:59");
    }
    totalMinutes_ = hour * 60 + minute;
}

int TimeHM::getTotalMinutes() const { return totalMinutes_; }
int TimeHM::getHour() const { return (totalMinutes_ % MINUTES_PER_DAY) / 60; }
int TimeHM::getMinute() const { return totalMinutes_ % 60; }
bool TimeHM::isNextDay() const { return totalMinutes_ >= MINUTES_PER_DAY; }
int TimeHM::getDayOffset() const { return totalMinutes_ / MINUTES_PER_DAY; }

void TimeHM::setTotalMinutes(int totalMinutes) {
    if (totalMinutes < 0 || totalMinutes > MAX_MINUTES) {
        throw ValidationException("time is outside the supported two-day window");
    }
    totalMinutes_ = totalMinutes;
}

TimeHM TimeHM::parse(const std::string& text) {
    // Accepted formats: "H:MM", "HH:MM", optionally followed by "+1" or "+2".
    std::string body = text;
    int dayOffset = 0;
    if (body.size() >= 2 && (body.substr(body.size() - 2) == "+1" ||
                             body.substr(body.size() - 2) == "+2")) {
        dayOffset = body[body.size() - 1] - '0';
        body = body.substr(0, body.size() - 2);
    }
    const std::size_t colon = body.find(':');
    if (colon == std::string::npos || colon == 0 || colon > 2 ||
        body.size() - colon - 1 != 2) {
        throw ValidationException("time '" + text + "' must look like HH:MM");
    }
    for (std::size_t i = 0; i < body.size(); ++i) {
        if (i != colon && !std::isdigit(static_cast<unsigned char>(body[i]))) {
            throw ValidationException("time '" + text + "' contains non-digits");
        }
    }
    const int hour = std::stoi(body.substr(0, colon));
    const int minute = std::stoi(body.substr(colon + 1));
    TimeHM result(hour, minute);                     // validates ranges
    if (dayOffset > 0) {
        result.setTotalMinutes(result.totalMinutes_ + dayOffset * MINUTES_PER_DAY);
    }
    return result;
}

std::string TimeHM::toString() const {
    std::ostringstream out;
    out << std::setw(2) << std::setfill('0') << getHour() << ':'
        << std::setw(2) << std::setfill('0') << getMinute();
    if (isNextDay()) {
        out << '+' << getDayOffset();
    }
    return out.str();
}

TimeHM TimeHM::operator+(int minutes) const {
    return TimeHM(totalMinutes_ + minutes);          // constructor validates
}

int TimeHM::operator-(const TimeHM& other) const {
    return totalMinutes_ - other.totalMinutes_;
}

bool TimeHM::operator<(const TimeHM& other) const { return totalMinutes_ < other.totalMinutes_; }
bool TimeHM::operator<=(const TimeHM& other) const { return totalMinutes_ <= other.totalMinutes_; }
bool TimeHM::operator>(const TimeHM& other) const { return totalMinutes_ > other.totalMinutes_; }
bool TimeHM::operator>=(const TimeHM& other) const { return totalMinutes_ >= other.totalMinutes_; }
bool TimeHM::operator==(const TimeHM& other) const { return totalMinutes_ == other.totalMinutes_; }
bool TimeHM::operator!=(const TimeHM& other) const { return totalMinutes_ != other.totalMinutes_; }

std::ostream& operator<<(std::ostream& os, const TimeHM& t) {
    os << t.toString();
    return os;
}
