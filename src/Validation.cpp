// Validation.cpp

#include "Validation.h"
#include "Exceptions.h"

#include <cctype>

namespace validation {

void requireText(const std::string& text, const std::string& fieldName) {
    if (text.empty()) {
        throw ValidationException(fieldName + " cannot be empty");
    }
    if (text.find(',') != std::string::npos) {
        throw ValidationException(fieldName + " cannot contain commas");
    }
}

void requireRange(long value, long low, long high, const std::string& fieldName) {
    if (value < low || value > high) {
        throw ValidationException(fieldName + " must be between " + std::to_string(low) +
                                  " and " + std::to_string(high));
    }
}

std::string normaliseId(const std::string& text) {
    std::size_t start = 0;
    std::size_t end = text.size();
    while (start < end && std::isspace(static_cast<unsigned char>(text[start]))) ++start;
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    std::string out = text.substr(start, end - start);
    for (char& c : out) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}

} // namespace validation
