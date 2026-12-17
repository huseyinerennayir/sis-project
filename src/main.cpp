#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include "database.hpp"
#include "validation.hpp"
#include "logger.hpp"

void printUsage() {
    std::cout << "Usage:\n"
              << "  sis add --id ID --name NAME --surname SURNAME "
              << "--dept DEPARTMENT --email EMAIL\n"
              << "  sis list\n"
              << "  sis update --id ID [fields to update]\n"
              << "  sis delete --id ID\n";
}

std::map<std::string, std::string> parseFields(
    int argc, char* argv[]) {

    if ((argc - 2) % 2 != 0) {
        throw std::invalid_argument("Missing argument value.");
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

    return fields;
}

int main(int argc, char* argv[]) {
    try {
        logEvent("INFO", "Application started.");

        std::string command = argc > 1 ? argv[1] : "";
        std::map<std::string, std::string> fields;
        Student student;
        std::string id;

        if (command == "add") {
            if (argc != 12) {
                throw std::invalid_argument(
                    "Five student fields are required.");
            }

            fields = parseFields(argc, argv);

            student = {
                fields.at("--id"),
                fields.at("--name"),
                fields.at("--surname"),
                fields.at("--dept"),
                fields.at("--email")
            };

        } else if (command == "update") {
            fields = parseFields(argc, argv);

            if (fields.count("--id") == 0 || fields.size() < 2) {
                throw std::invalid_argument(
                    "Student ID and update fields are required.");
            }

            id = fields.at("--id");
            validateStudentId(id);
            fields.erase("--id");

        } else if (command == "delete") {
            if (argc != 4 || std::string(argv[2]) != "--id") {
                throw std::invalid_argument(
                    "Student ID is required.");
            }

            id = argv[3];
            validateStudentId(id);

            std::cout << "Delete student " << id
                      << "? (yes/no): ";

            std::string confirmation;

            if (!std::getline(std::cin, confirmation) ||
                confirmation != "yes") {
                logEvent("INFO", "Deletion cancelled.");
                std::cout << "Deletion cancelled.\n";
                return 0;
            }

        } else if (argc != 1 &&
                   !(command == "list" && argc == 2)) {
            throw std::invalid_argument("Invalid command.");
        }

        auto connection = connectDatabase();
        logEvent("INFO", "Database connection successful.");

        createStudentTable(connection);

        if (command == "add") {
            addStudent(connection, student);
            logEvent("INFO", "Student added successfully.");
            std::cout << "Student added successfully.\n";

        } else if (command == "list") {
            auto students = listStudents(connection);
            logEvent("INFO", "Students listed successfully.");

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

        } else if (command == "update") {
            if (!updateStudent(connection, id, fields)) {
                logEvent("ERROR", "Update failed: student not found.");
                std::cerr << "Student not found.\n";
                return 1;
            }

            logEvent("INFO", "Student updated successfully.");
            std::cout << "Student updated successfully.\n";

        } else if (command == "delete") {
            if (!deleteStudent(connection, id)) {
                logEvent("ERROR", "Delete failed: student not found.");
                std::cerr << "Student not found.\n";
                return 1;
            }

            logEvent("INFO", "Student deleted successfully.");
            std::cout << "Student deleted successfully.\n";

        } else {
            logEvent("INFO", "Student table is ready.");
            std::cout << "Database connection successful.\n";
            std::cout << "Student table is ready.\n";
            printUsage();
        }

        return 0;

    } catch (const pqxx::unique_violation&) {
        logEvent("ERROR", "Duplicate student ID.");
        std::cerr << "Student ID already exists.\n";

    } catch (const std::invalid_argument& e) {
        logEvent("ERROR", "Invalid input or command.");
        std::cerr << e.what() << '\n';
        printUsage();

    } catch (const pqxx::broken_connection&) {
        logEvent("ERROR", "Database connection failed.");
        std::cerr << "Database connection failed.\n";

    } catch (const std::exception&) {
        logEvent("ERROR", "Database operation failed.");
        std::cerr << "Database operation failed.\n";
    }

    return 1;
}
