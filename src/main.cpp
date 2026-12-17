#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include "database.hpp"

void printUsage() {
    std::cout << "Usage:\n"
              << "  sis add --id ID --name NAME "
              << "--surname SURNAME --dept DEPARTMENT "
              << "--email EMAIL\n"
              << "  sis list\n";
}

Student parseStudent(int argc, char* argv[]) {
    if (argc != 12) {
        throw std::invalid_argument(
            "Five student fields are required."
        );
    }

    std::map<std::string, std::string> fields;

    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];

        if (key != "--id" && key != "--name" &&
            key != "--surname" && key != "--dept" &&
            key != "--email") {
            throw std::invalid_argument("Unknown option.");
        }

        if (!fields.emplace(key, argv[i + 1]).second) {
            throw std::invalid_argument("Duplicate option.");
        }
    }

    return {
        fields.at("--id"),
        fields.at("--name"),
        fields.at("--surname"),
        fields.at("--dept"),
        fields.at("--email")
    };
}

int main(int argc, char* argv[]) {
    try {
        std::string command = argc > 1 ? argv[1] : "";

        Student student;

        if (command == "add") {
            student = parseStudent(argc, argv);
        } else if (argc != 1 &&
                   !(command == "list" && argc == 2)) {
            throw std::invalid_argument("Invalid command.");
        }

        auto connection = connectDatabase();
        createStudentTable(connection);

        if (command == "add") {
            addStudent(connection, student);
            std::cout << "Student added successfully.\n";
        } else if (command == "list") {
            auto students = listStudents(connection);

            if (students.empty()) {
                std::cout << "No students found.\n";
            }

            for (const auto& s : students) {
                std::cout << s.id << " | "
                          << s.name << " | "
                          << s.surname << " | "
                          << s.department << " | "
                          << s.email << '\n';
            }
        } else {
            std::cout << "Database connection successful.\n";
            std::cout << "Student table is ready.\n";
            printUsage();
        }

        return 0;

    } catch (const pqxx::unique_violation&) {
        std::cerr << "Student ID already exists.\n";
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        printUsage();
    } catch (const std::exception&) {
        std::cerr << "Database operation failed.\n";
    }

    return 1;
}
