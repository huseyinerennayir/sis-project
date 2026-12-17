#include "validation.hpp"
#include <stdexcept>
#include <algorithm>
#include <regex>

void validateStudent(const Student& student) {
    if (student.id.find_first_not_of(" \t\r\n") == std::string::npos ||
        student.name.find_first_not_of(" \t\r\n") == std::string::npos ||
        student.surname.find_first_not_of(" \t\r\n") == std::string::npos ||
        student.department.find_first_not_of(" \t\r\n") == std::string::npos ||
        student.email.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("All student fields are required.");
    }

    if (!std::all_of(student.id.begin(), student.id.end(),
        [](char c) { return c >= '0' && c <= '9'; })) {
        throw std::invalid_argument("Student ID must contain only digits.");
    }

    const std::regex emailPattern(R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)");

    if (!std::regex_match(student.email, emailPattern)) {
        throw std::invalid_argument("Invalid email format.");
    }
}
