#include <iostream>
#include <exception>
#include "database.hpp"

int main() {
    std::cout << "Student Information System" << std::endl;

    try {
        auto connection = connectDatabase();

        std::cout << "Database connection successful."
                  << std::endl;

        createStudentTable(connection);

        std::cout << "Student table is ready."
                  << std::endl;

    } catch (const std::exception&) {
        std::cerr << "Database operation failed."
                  << std::endl;
        return 1;
    }

    return 0;
}
