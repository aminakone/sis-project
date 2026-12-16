#include "validation.h"

#include <cctype>
#include <regex>

namespace sis {

namespace {
ValidationResult good() { return {true, ""}; }
ValidationResult bad(const std::string& message) { return {false, message}; }
}  // namespace

ValidationResult validate_id(const std::string& value) {
    if (value.empty()) return bad("ID is required");
    if (value.size() > 9) return bad("ID must have at most 9 digits");
    for (unsigned char c : value) {
        if (!std::isdigit(c)) return bad("ID must contain digits only");
    }
    if (std::stol(value) <= 0) return bad("ID must be a positive number");
    return good();
}

ValidationResult validate_name(const std::string& field, const std::string& value) {
    if (value.empty()) return bad(field + " is required");
    if (value.size() > 50) return bad(field + " must be at most 50 characters");
    for (unsigned char c : value) {
        bool allowed = std::isalpha(c) || c >= 128 || c == ' ' || c == '-' || c == '\'';
        if (!allowed) return bad(field + " contains invalid characters");
    }
    return good();
}

ValidationResult validate_dept(const std::string& value) {
    if (value.empty()) return bad("Department is required");
    if (value.size() > 30) return bad("Department must be at most 30 characters");
    for (unsigned char c : value) {
        bool allowed = std::isalnum(c) || c == ' ' || c == '-';
        if (!allowed) return bad("Department contains invalid characters");
    }
    return good();
}

ValidationResult validate_email(const std::string& value) {
    if (value.empty()) return bad("Email is required");
    if (value.size() > 100) return bad("Email must be at most 100 characters");
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if (!std::regex_match(value, pattern)) return bad("Email format is invalid");
    return good();
}

}  // namespace sis
