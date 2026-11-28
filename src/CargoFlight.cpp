// CargoFlight.cpp

#include "CargoFlight.h"
#include "Exceptions.h"
#include "Validation.h"

#include <sstream>

CargoFlight::CargoFlight()
    : TransportItem(), cargoWeightKg_(0), hazardous_(false), refrigerated_(false) {}

CargoFlight::CargoFlight(const std::string& flightNumber, const std::string& airline,
                         const std::string& origin, const std::string& destination,
                         const TimeHM& arrival, const TimeHM& departure,
                         int cargoWeightKg, bool hazardous, bool refrigerated)
    : TransportItem(flightNumber, airline, origin, destination, arrival, departure),
      cargoWeightKg_(0), hazardous_(hazardous), refrigerated_(refrigerated) {
    setCargoWeightKg(cargoWeightKg);
}

CargoFlight::CargoFlight(const CargoFlight& other)
    : TransportItem(other),
      cargoWeightKg_(other.cargoWeightKg_),
      hazardous_(other.hazardous_),
      refrigerated_(other.refrigerated_) {}

std::string CargoFlight::getType() const { return "Cargo"; }

int CargoFlight::requiredTurnaroundMinutes() const {
    return 30 + cargoWeightKg_ / 5000 + (hazardous_ ? 20 : 0);
}

int CargoFlight::priorityScore() const {
    return (refrigerated_ ? 8 : 0) + (hazardous_ ? 3 : 0);
}

GateSize CargoFlight::requiredGateSize() const {
    return cargoWeightKg_ > 60000 ? GateSize::Wide : GateSize::Narrow;
}

bool CargoFlight::needsCargoGate() const { return true; }

TransportItem* CargoFlight::clone() const {
    return new CargoFlight(*this);
}

std::string CargoFlight::toCSV() const {
    std::ostringstream out;
    out << "C," << TransportItem::toCSV() << ',' << cargoWeightKg_ << ','
        << (hazardous_ ? 1 : 0) << ',' << (refrigerated_ ? 1 : 0);
    return out.str();
}

void CargoFlight::print(std::ostream& os) const {
    TransportItem::print(os);
    os << " | " << cargoWeightKg_ << " kg"
       << (hazardous_ ? " HAZMAT" : "")
       << (refrigerated_ ? " REEFER" : "")
       << " | turn " << requiredTurnaroundMinutes() << "m";
}

int CargoFlight::getCargoWeightKg() const { return cargoWeightKg_; }
bool CargoFlight::isHazardous() const { return hazardous_; }
bool CargoFlight::isRefrigerated() const { return refrigerated_; }

void CargoFlight::setCargoWeightKg(int cargoWeightKg) {
    validation::requireRange(cargoWeightKg, 0, MAX_CARGO_KG, "cargo weight (kg)");
    cargoWeightKg_ = cargoWeightKg;
}

void CargoFlight::setHazardous(bool hazardous) { hazardous_ = hazardous; }
void CargoFlight::setRefrigerated(bool refrigerated) { refrigerated_ = refrigerated; }
