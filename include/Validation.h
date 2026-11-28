// Validation.h
// Small helper checks shared by the domain classes.

#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

namespace validation {

// Throws ValidationException if text is empty or contains a comma
// (commas would break the CSV persistence format).
void requireText(const std::string& text, const std::string& fieldName);

// Throws ValidationException if value is outside [low, high].
void requireRange(long value, long low, long high, const std::string& fieldName);

// Upper-cases and trims an identifier like " xa101 " -> "XA101".
std::string normaliseId(const std::string& text);

} // namespace validation

#endif // VALIDATION_H
