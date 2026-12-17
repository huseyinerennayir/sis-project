#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <vector>
#include "student.hpp"

pqxx::connection connectDatabase();

void createStudentTable(pqxx::connection& connection);

void addStudent(pqxx::connection& connection,
                const Student& student);

std::vector<Student> listStudents(
    pqxx::connection& connection);

#endif
