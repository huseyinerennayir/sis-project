#include "database.hpp"
#include <cstdlib>
#include <string>
#include <stdexcept>

static std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(
            std::string("Missing variable: ") + name
        );
    }

    return value;
}

static std::string quoteValue(const std::string& value) {
    std::string result = "'";

    for (char c : value) {
        if (c == '\'' || c == '\\') {
            result += '\\';
        }
        result += c;
    }

    return result + "'";
}

pqxx::connection connectDatabase() {
    std::string user = getEnv("POSTGRES_USER");
    std::string password = getEnv("POSTGRES_PASSWORD");
    std::string dbname = getEnv("POSTGRES_DB");

    std::string connectionString =
        "host=sis-db port=5432 connect_timeout=5"
        " user=" + quoteValue(user) +
        " password=" + quoteValue(password) +
        " dbname=" + quoteValue(dbname);

    return pqxx::connection(connectionString);
}
void createStudentTable(pqxx::connection& connection) {
    pqxx::work transaction(connection);

    transaction.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id TEXT PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "surname TEXT NOT NULL, "
        "department TEXT NOT NULL, "
        "email TEXT NOT NULL"
        ")"
    );

    transaction.commit();
}
