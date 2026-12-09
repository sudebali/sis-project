#include "Validator.hpp"

#include <algorithm>
#include <cctype>
#include <regex>

namespace validation {

namespace {

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(" \t");
    return text.substr(first, last - first + 1);
}

}  // namespace

int parseId(const std::string& text) {
    const std::string value = trim(text);
    if (value.empty() || !std::all_of(value.begin(), value.end(),
                                      [](unsigned char c) { return std::isdigit(c) != 0; })) {
        throw ValidationError("id must be a positive number: '" + text + "'");
    }
    if (value.size() > 9) {
        throw ValidationError("id is too large: '" + text + "'");
    }
    const int id = std::stoi(value);
    if (id <= 0) {
        throw ValidationError("id must be a positive number: '" + text + "'");
    }
    return id;
}

std::string validateName(const std::string& value, const std::string& field) {
    const std::string name = trim(value);
    if (name.empty()) {
        throw ValidationError(field + " cannot be empty");
    }
    if (name.size() > 100) {
        throw ValidationError(field + " is too long (max 100 characters)");
    }
    for (const unsigned char c : name) {
        // c >= 0x80: part of a UTF-8 letter such as ş, ı, ğ, ü
        const bool allowed = std::isalpha(c) != 0 || c == ' ' || c == '-' || c == '\'' || c >= 0x80;
        if (!allowed) {
            throw ValidationError(field + " may only contain letters, spaces, '-' and ''': '" + value + "'");
        }
    }
    return name;
}

std::string validateDepartment(const std::string& value) {
    std::string dept = trim(value);
    if (dept.size() < 2 || dept.size() > 10) {
        throw ValidationError("dept must be 2-10 characters (e.g. CSE): '" + value + "'");
    }
    for (char& c : dept) {
        const auto uc = static_cast<unsigned char>(c);
        if (std::isalnum(uc) == 0) {
            throw ValidationError("dept may only contain letters and digits: '" + value + "'");
        }
        c = static_cast<char>(std::toupper(uc));
    }
    return dept;
}

std::string validateEmail(const std::string& value) {
    std::string email = trim(value);
    std::transform(email.begin(), email.end(), email.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    static const std::regex pattern(R"(^[a-z0-9._%+-]+@[a-z0-9-]+(\.[a-z0-9-]+)*\.[a-z]{2,}$)");
    if (email.size() > 255 || !std::regex_match(email, pattern)) {
        throw ValidationError("invalid email address: '" + value + "'");
    }
    return email;
}

}  // namespace validation
