#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>

pqxx::connection connectDatabase();
void createStudentTable(pqxx::connection& connection);

#endif
