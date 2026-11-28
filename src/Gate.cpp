// Gate.cpp

#include "Gate.h"
#include "Validation.h"

#include <iomanip>
#include <sstream>

Gate::Gate()
    : id_("UNSET"), terminal_("A"), size_(GateSize::Narrow), cargoCapable_(false), open_(true) {}

Gate::Gate(const std::string& id, const std::string& terminal, GateSize size,
           bool cargoCapable, bool open)
    : id_(), terminal_(), size_(size), cargoCapable_(cargoCapable), open_(open) {
    setId(id);              // reuse setter validation
    setTerminal(terminal);
}

const std::string& Gate::getId() const { return id_; }
const std::string& Gate::getTerminal() const { return terminal_; }
GateSize Gate::getSize() const { return size_; }
bool Gate::isCargoCapable() const { return cargoCapable_; }
bool Gate::isOpen() const { return open_; }

void Gate::setId(const std::string& id) {
    const std::string clean = validation::normaliseId(id);
    validation::requireText(clean, "gate id");
    id_ = clean;
}

void Gate::setTerminal(const std::string& terminal) {
    const std::string clean = validation::normaliseId(terminal);
    validation::requireText(clean, "terminal");
    terminal_ = clean;
}

void Gate::setSize(GateSize size) { size_ = size; }
void Gate::setCargoCapable(bool cargoCapable) { cargoCapable_ = cargoCapable; }
void Gate::setOpen(bool open) { open_ = open; }

std::string Gate::toCSV() const {
    std::ostringstream out;
    out << id_ << ',' << terminal_ << ',' << toString(size_) << ','
        << (cargoCapable_ ? 1 : 0) << ',' << (open_ ? 1 : 0);
    return out.str();
}

bool Gate::operator==(const Gate& other) const { return id_ == other.id_; }

std::ostream& operator<<(std::ostream& os, const Gate& gate) {
    os << "Gate " << std::left << std::setw(5) << gate.id_
       << " Terminal " << std::setw(3) << gate.terminal_
       << " Size " << std::setw(9) << toString(gate.size_)
       << (gate.cargoCapable_ ? "Cargo-OK  " : "Pax-only  ")
       << (gate.open_ ? "OPEN" : "CLOSED");
    return os;
}
