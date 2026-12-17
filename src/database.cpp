#include "database.hpp"
#include <cstdlib>
#include <string>
#include <stdexcept>
#include "validation.hpp"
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
void addStudent(pqxx::connection& connection,
                const Student& student) {
    validateStudent(student);
    pqxx::work transaction(connection);

    transaction.exec_params(
        "INSERT INTO students "
        "(id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    transaction.commit();
}
std::vector<Student> listStudents(
    pqxx::connection& connection) {

    pqxx::work transaction(connection);

    auto result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    std::vector<Student> students;

    for (const auto& row : result) {
        students.push_back({
            row["id"].as<std::string>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }

    transaction.commit();

    return students;
}

bool updateStudent(
    pqxx::connection& connection,
    const std::string& id,
    const std::map<std::string, std::string>& fields) {

    validateStudentId(id);

    if (fields.empty()) {
        throw std::invalid_argument("No fields to update.");
    }

    pqxx::work transaction(connection);

    auto result = transaction.exec_params(
        "SELECT id, name, surname, department, email "
        "FROM students WHERE id = $1 FOR UPDATE",
        id
    );

    if (result.empty()) {
        return false;
    }

    Student student{
        result[0]["id"].as<std::string>(),
        result[0]["name"].as<std::string>(),
        result[0]["surname"].as<std::string>(),
        result[0]["department"].as<std::string>(),
        result[0]["email"].as<std::string>()
    };

    for (const auto& field : fields) {
        if (field.first == "--name") {
            student.name = field.second;
        } else if (field.first == "--surname") {
            student.surname = field.second;
        } else if (field.first == "--dept") {
            student.department = field.second;
        } else if (field.first == "--email") {
            student.email = field.second;
        } else {
            throw std::invalid_argument("Unknown update option.");
        }
    }

    validateStudent(student);

    transaction.exec_params(
        "UPDATE students SET name = $1, surname = $2, "
        "department = $3, email = $4 WHERE id = $5",
        student.name,
        student.surname,
        student.department,
        student.email,
        id
    );

    transaction.commit();
    return true;
}

bool deleteStudent(
    pqxx::connection& connection,
    const std::string& id) {

    validateStudentId(id);

    pqxx::work transaction(connection);

    auto result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1 RETURNING id",
        id
    );

    bool deleted = !result.empty();

    transaction.commit();
    return deleted;
}
