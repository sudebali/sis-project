#pragma once

#include <stdexcept>
#include <string>

// Input validation for CLI options.
// Every function either returns the cleaned value or throws ValidationError.
namespace validation {

class ValidationError : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

// Positive whole number, e.g. "1001"
int parseId(const std::string& text);

// 1-100 characters; letters, spaces, '-' and '\'' only (no digits). Surrounding spaces are removed.
std::string validateName(const std::string& value, const std::string& field);

// 2-10 characters, letters and digits only; returned in upper case (e.g. "cse" -> "CSE")
std::string validateDepartment(const std::string& value);

// Simple e-mail format check (name@domain.tld); returned in lower case
std::string validateEmail(const std::string& value);

}  // namespace validation
