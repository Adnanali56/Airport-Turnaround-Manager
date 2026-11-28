// Types.cpp - string conversions for the shared enumerations.

#include "Types.h"
#include "Exceptions.h"

std::string toString(GateSize size) {
    switch (size) {
        case GateSize::Regional: return "Regional";
        case GateSize::Narrow:   return "Narrow";
        case GateSize::Wide:     return "Wide";
    }
    return "Unknown";
}

std::string toString(FlightStatus status) {
    switch (status) {
        case FlightStatus::Scheduled: return "Scheduled";
        case FlightStatus::AtGate:    return "AtGate";
        case FlightStatus::Delayed:   return "Delayed";
        case FlightStatus::Departed:  return "Departed";
        case FlightStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

std::string toString(ServiceType type) {
    switch (type) {
        case ServiceType::Fuel:        return "Fuel";
        case ServiceType::Cleaning:    return "Cleaning";
        case ServiceType::Catering:    return "Catering";
        case ServiceType::Baggage:     return "Baggage";
        case ServiceType::CargoLoad:   return "CargoLoad";
        case ServiceType::Maintenance: return "Maintenance";
        case ServiceType::Inspection:  return "Inspection";
    }
    return "Unknown";
}

GateSize gateSizeFromString(const std::string& text) {
    if (text == "Regional") return GateSize::Regional;
    if (text == "Narrow")   return GateSize::Narrow;
    if (text == "Wide")     return GateSize::Wide;
    throw ValidationException("unknown gate size '" + text + "'");
}

FlightStatus flightStatusFromString(const std::string& text) {
    if (text == "Scheduled") return FlightStatus::Scheduled;
    if (text == "AtGate")    return FlightStatus::AtGate;
    if (text == "Delayed")   return FlightStatus::Delayed;
    if (text == "Departed")  return FlightStatus::Departed;
    if (text == "Cancelled") return FlightStatus::Cancelled;
    throw ValidationException("unknown flight status '" + text + "'");
}

ServiceType serviceTypeFromString(const std::string& text) {
    if (text == "Fuel")        return ServiceType::Fuel;
    if (text == "Cleaning")    return ServiceType::Cleaning;
    if (text == "Catering")    return ServiceType::Catering;
    if (text == "Baggage")     return ServiceType::Baggage;
    if (text == "CargoLoad")   return ServiceType::CargoLoad;
    if (text == "Maintenance") return ServiceType::Maintenance;
    if (text == "Inspection")  return ServiceType::Inspection;
    throw ValidationException("unknown service type '" + text + "'");
}

bool isActiveStatus(FlightStatus status) {
    return status == FlightStatus::Scheduled || status == FlightStatus::AtGate ||
           status == FlightStatus::Delayed;
}
