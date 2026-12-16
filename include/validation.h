#pragma once
#include <string>

namespace sis {

struct ValidationResult {
    bool ok;
    std::string message;
};

ValidationResult validate_id(const std::string& value);
ValidationResult validate_name(const std::string& field, const std::string& value);
ValidationResult validate_dept(const std::string& value);
ValidationResult validate_email(const std::string& value);

}  // namespace sis
