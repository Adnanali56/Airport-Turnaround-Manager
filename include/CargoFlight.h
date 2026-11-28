// CargoFlight.h
// Derived class: a freighter turnaround.
//
// Turnaround rule: 30 min base + 1 min per 5,000 kg of freight (loading)
// + 20 min for hazardous goods (inspection) .
// Gate: always needs a cargo-capable gate; > 60,000 kg needs a Wide gate.
// Priority: refrigerated (perishable) freight leaves first, then hazardous.

#ifndef CARGOFLIGHT_H
#define CARGOFLIGHT_H

#include "TransportItem.h"

class CargoFlight : public TransportItem {
public:
    static const int MAX_CARGO_KG = 150000;

    CargoFlight();
    CargoFlight(const std::string& flightNumber, const std::string& airline,
                const std::string& origin, const std::string& destination,
                const TimeHM& arrival, const TimeHM& departure,
                int cargoWeightKg, bool hazardous, bool refrigerated);
    CargoFlight(const CargoFlight& other);               // copy constructor
    CargoFlight& operator=(const CargoFlight& other) = default;
    ~CargoFlight() override = default;

    std::string getType() const override;
    int requiredTurnaroundMinutes() const override;
    int priorityScore() const override;
    GateSize requiredGateSize() const override;
    bool needsCargoGate() const override;
    TransportItem* clone() const override;
    std::string toCSV() const override;
    void print(std::ostream& os) const override;

    int getCargoWeightKg() const;
    bool isHazardous() const;
    bool isRefrigerated() const;
    void setCargoWeightKg(int cargoWeightKg);
    void setHazardous(bool hazardous);
    void setRefrigerated(bool refrigerated);

private:
    int cargoWeightKg_;
    bool hazardous_;
    bool refrigerated_;
};

#endif // CARGOFLIGHT_H
