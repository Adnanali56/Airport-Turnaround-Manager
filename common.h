// common.h - error classes, constants and time helpers used by every file
#ifndef COMMON_H
#define COMMON_H

#include <stdexcept>
#include <string>

// ---------------- error classes ----------------
class AirportError : public std::runtime_error {
public:
    explicit AirportError(const std::string& message) : std::runtime_error(message) {}
};

class NotFoundError : public AirportError {
public:
    explicit NotFoundError(const std::string& what) : AirportError(what + " was not found") {}
};

class DuplicateError : public AirportError {
public:
    explicit DuplicateError(const std::string& what) : AirportError(what + " already exists") {}
};

class ValidationError : public AirportError {
public:
    explicit ValidationError(const std::string& message) : AirportError(message) {}
};

class GateConflictError : public AirportError {
public:
    explicit GateConflictError(const std::string& message) : AirportError(message) {}
};

// Thrown when keyboard input ends (Ctrl+D). Not an AirportError on purpose,
// so the menu does not catch it and main() can save and exit.
class InputClosedError : public std::runtime_error {
public:
    InputClosedError() : std::runtime_error("Input closed") {}
};

// ---------------- constants ----------------
const int MINUTES_PER_DAY = 1440;
const int GATE_BUFFER_MINUTES = 10;     // gate stays busy 10 min after departure
const int MAX_DELAY_MINUTES = 720;      // 12 hours

// ---------------- time helpers ----------------
// Times are stored as minutes after midnight: 07:30 -> 450
std::string timeText(const int minutes);        // 450 -> "07:30", 1500 -> "01:00(+1)"
int parseTime(const std::string& text);         // "07:30" -> 450, throws ValidationError

#endif
