// Types.h
// Shared enumerations and their string conversions.

#ifndef TYPES_H
#define TYPES_H

#include <string>

// Physical gate size. A flight may use a gate of its required size or larger.
enum class GateSize { Regional = 1, Narrow = 2, Wide = 3 };

// Life cycle of a flight while it is on the ground.
enum class FlightStatus { Scheduled, AtGate, Delayed, Departed, Cancelled };

// Kinds of ground-service work done during a turnaround.
enum class ServiceType { Fuel, Cleaning, Catering, Baggage, CargoLoad, Maintenance, Inspection };

std::string toString(GateSize size);
std::string toString(FlightStatus status);
std::string toString(ServiceType type);

// Parse functions throw ValidationException on unknown text.
GateSize gateSizeFromString(const std::string& text);
FlightStatus flightStatusFromString(const std::string& text);
ServiceType serviceTypeFromString(const std::string& text);

// True for flights that still need a gate / departure slot.
bool isActiveStatus(FlightStatus status);

#endif // TYPES_H
