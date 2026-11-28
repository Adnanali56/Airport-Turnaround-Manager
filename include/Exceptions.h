// Exceptions.h
// Custom exception hierarchy for the Airport Gate & Flight Turnaround Manager.
// Every exception derives from AirportException (which derives from
// std::runtime_error), so the menu layer can catch one base type and still
// show a specific message.

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Base class for every application-specific error.
class AirportException : public std::runtime_error {
public:
    explicit AirportException(const std::string& message)
        : std::runtime_error(message) {}
};

// A record (flight, gate, event, task) could not be found.
class NotFoundException : public AirportException {
public:
    explicit NotFoundException(const std::string& what)
        : AirportException("Not found: " + what) {}
};

// A key that must be unique already exists (e.g. duplicate flight number).
class DuplicateKeyException : public AirportException {
public:
    explicit DuplicateKeyException(const std::string& key)
        : AirportException("Duplicate key: " + key) {}
};

// A value broke a business rule (negative passengers, bad time, etc.).
class ValidationException : public AirportException {
public:
    explicit ValidationException(const std::string& message)
        : AirportException("Invalid value: " + message) {}
};

// Two flights would occupy the same gate at overlapping times,
// or a flight is not compatible with a gate.
class GateConflictException : public AirportException {
public:
    explicit GateConflictException(const std::string& message)
        : AirportException("Gate conflict: " + message) {}
};

// A file could not be opened, read, or written.
class FileException : public AirportException {
public:
    explicit FileException(const std::string& message)
        : AirportException("File error: " + message) {}
};

// A line in a CSV file could not be parsed.
class ParseException : public AirportException {
public:
    ParseException(const std::string& file, int line, const std::string& message)
        : AirportException("Parse error in " + file + " line " +
                           std::to_string(line) + ": " + message) {}
};

// An operation was attempted on an empty data structure (pop on empty heap).
class EmptyStructureException : public AirportException {
public:
    explicit EmptyStructureException(const std::string& structure)
        : AirportException("Operation on empty " + structure) {}
};

// Standard input was closed (Ctrl+D / end of piped script). The menu catches
// this to save and exit cleanly instead of looping forever.
class InputClosedException : public AirportException {
public:
    InputClosedException() : AirportException("Input stream closed") {}
};

#endif // EXCEPTIONS_H
