#include "validation.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        return 1;
    }

    std::string test = argv[1];

    Student student{
        "1001", "Ali", "Yilmaz", "CSE", "ali@school.edu"
    };

    std::string expectedError;

    if (test == "valid_student") {
        // Valid student data.
    } else if (test == "leading_zero_id") {
        student.id = "001001";
    } else if (test == "empty_id") {
        student.id = "";
        expectedError = "All student fields are required.";
    } else if (test == "invalid_id") {
        student.id = "ABC";
        expectedError = "Student ID must contain only digits.";
    } else if (test == "empty_name") {
        student.name = "";
        expectedError = "All student fields are required.";
    } else if (test == "blank_name") {
        student.name = "   ";
        expectedError = "All student fields are required.";
    } else if (test == "empty_surname") {
        student.surname = "";
        expectedError = "All student fields are required.";
    } else if (test == "empty_department") {
        student.department = "";
        expectedError = "All student fields are required.";
    } else if (test == "empty_email") {
        student.email = "";
        expectedError = "All student fields are required.";
    } else if (test == "invalid_email") {
        student.email = "invalid";
        expectedError = "Invalid email format.";
    } else {
        std::cerr << "Unknown test.\n";
        return 1;
    }

    try {
        validateStudent(student);

        if (!expectedError.empty()) {
            std::cerr << "Expected validation error.\n";
            return 1;
        }
    } catch (const std::invalid_argument& e) {
        if (expectedError.empty() ||
            expectedError != e.what()) {
            std::cerr << "Unexpected error: " << e.what() << '\n';
            return 1;
        }
    }

    std::cout << test << ": PASSED\n";
    return 0;
}
