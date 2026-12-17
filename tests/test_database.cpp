#include "database.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        return 1;
    }

    std::string test = argv[1];

    try {
        auto connection = connectDatabase();

        {
            pqxx::work tx(connection);
            tx.exec(
                "CREATE TEMP TABLE students ("
                "id TEXT PRIMARY KEY, "
                "name TEXT NOT NULL, "
                "surname TEXT NOT NULL, "
                "department TEXT NOT NULL, "
                "email TEXT NOT NULL)"
            );
            tx.commit();
        }

        Student student{
            "1001", "Ali", "Yilmaz",
            "CSE", "ali@school.edu"
        };

        if (test == "db_connection") {
            require(connection.is_open(),
                    "Connection failed.");

        } else if (test == "db_empty_list") {
            require(listStudents(connection).empty(),
                    "Expected an empty list.");

        } else if (test == "db_create_read") {
            addStudent(connection, student);
            auto students = listStudents(connection);

            require(students.size() == 1,
                    "Expected one student.");

            require(students[0].id == student.id &&
                    students[0].name == student.name &&
                    students[0].surname == student.surname &&
                    students[0].department == student.department &&
                    students[0].email == student.email,
                    "Student information mismatch.");

        } else if (test == "db_duplicate_id") {
            addStudent(connection, student);

            bool rejected = false;

            try {
                addStudent(connection, student);
            } catch (const pqxx::unique_violation&) {
                rejected = true;
            }

            require(rejected, "Duplicate ID was accepted.");
            require(listStudents(connection).size() == 1,
                    "Duplicate record detected.");

        } else if (test == "db_update") {
            addStudent(connection, student);

            require(updateStudent(connection, "1001",
                    {{"--name", "Mehmet"}}),
                    "Update failed.");

            auto students = listStudents(connection);

            require(students.size() == 1,
                    "Expected one student.");

            require(students[0].name == "Mehmet" &&
                    students[0].id == student.id &&
                    students[0].surname == student.surname &&
                    students[0].department == student.department &&
                    students[0].email == student.email,
                    "Incorrect update.");

        } else if (test == "db_update_missing") {
            require(!updateStudent(connection, "9999",
                    {{"--name", "Mehmet"}}),
                    "Missing student was updated.");

        } else if (test == "db_invalid_update") {
            addStudent(connection, student);

            bool rejected = false;

            try {
                updateStudent(connection, "1001",
                              {{"--email", "invalid"}});
            } catch (const std::invalid_argument&) {
                rejected = true;
            }

            require(rejected, "Invalid update was accepted.");

            auto students = listStudents(connection);

            require(students.size() == 1,
                    "Unexpected record count.");

            require(students[0].email == student.email,
                    "Original email was not preserved.");

        } else if (test == "db_delete") {
            addStudent(connection, student);

            require(deleteStudent(connection, "1001"),
                    "Deletion failed.");

            require(listStudents(connection).empty(),
                    "Student was not deleted.");

        } else if (test == "db_delete_missing") {
            require(!deleteStudent(connection, "9999"),
                    "Missing student was deleted.");

        } else if (test == "db_rollback") {
            bool rejected = false;

            try {
                pqxx::work tx(connection);

                tx.exec(
                    "INSERT INTO students VALUES "
                    "('1001', 'Ali', 'Yilmaz', "
                    "'CSE', 'ali@school.edu')"
                );

                tx.exec(
                    "INSERT INTO students VALUES "
                    "('1001', 'Ali', 'Yilmaz', "
                    "'CSE', 'ali@school.edu')"
                );

                tx.commit();

            } catch (const pqxx::unique_violation&) {
                rejected = true;
            }

            require(rejected,
                    "Expected transaction failure.");

            require(listStudents(connection).empty(),
                    "Rollback failed.");

        } else {
            throw std::runtime_error("Unknown test.");
        }

        std::cout << test << ": PASSED\n";
        return 0;

    } catch (const std::exception&) {
        std::cerr << test << ": FAILED\n";
        return 1;
    }
}
