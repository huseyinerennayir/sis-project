#ifndef DATABASE_HPP
#define DATABASE_HPP
#include <map>
#include <pqxx/pqxx>
#include <vector>
#include "student.hpp"

pqxx::connection connectDatabase();

void createStudentTable(pqxx::connection& connection);

void addStudent(pqxx::connection& connection,
                const Student& student);

std::vector<Student> listStudents(
    pqxx::connection& connection);
bool updateStudent(
    pqxx::connection& connection,
    const std::string& id,
    const std::map<std::string, std::string>& fields);

bool deleteStudent(
    pqxx::connection& connection,
    const std::string& id);
#endif
