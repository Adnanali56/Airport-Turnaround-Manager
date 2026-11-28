// Gate.h
// A physical airport gate. Gates are composed into Airport (stored in a
// LinkedList<Gate>). A flight may use a gate only if the gate is open, large
// enough, and (for cargo flights) cargo-capable.

#ifndef GATE_H
#define GATE_H

#include "Types.h"

#include <iostream>
#include <string>

class Gate {
public:
    Gate();
    Gate(const std::string& id, const std::string& terminal, GateSize size,
         bool cargoCapable, bool open = true);
    Gate(const Gate& other) = default;              // value members only
    Gate& operator=(const Gate& other) = default;

    // Getters
    const std::string& getId() const;
    const std::string& getTerminal() const;
    GateSize getSize() const;
    bool isCargoCapable() const;
    bool isOpen() const;

    // Setters (validated)
    void setId(const std::string& id);
    void setTerminal(const std::string& terminal);
    void setSize(GateSize size);
    void setCargoCapable(bool cargoCapable);
    void setOpen(bool open);

    std::string toCSV() const;

    bool operator==(const Gate& other) const;       // same gate id
    friend std::ostream& operator<<(std::ostream& os, const Gate& gate);

private:
    std::string id_;
    std::string terminal_;
    GateSize size_;
    bool cargoCapable_;
    bool open_;
};

#endif // GATE_H
