#include "database.h"

#include <cstdlib>
#include <stdexcept>

namespace sis {

namespace {
std::string env_or(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    return value ? value : fallback;
}
}  // namespace

std::string connection_string_from_env() {
    return "host=" + env_or("DB_HOST", "localhost") +
           " port=" + env_or("DB_PORT", "5432") +
           " user=" + env_or("POSTGRES_USER", "sis_user") +
           " password=" + env_or("POSTGRES_PASSWORD", "") +
           " dbname=" + env_or("POSTGRES_DB", "sis_db") +
           " connect_timeout=5";
}

Database::Database() : conn_(connection_string_from_env()) {
    pqxx::work tx(conn_);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY,"
        "name VARCHAR(50) NOT NULL,"
        "surname VARCHAR(50) NOT NULL,"
        "dept VARCHAR(30) NOT NULL,"
        "email VARCHAR(100) NOT NULL UNIQUE)");
    tx.commit();
}

void Database::add(const Student& s) {
    pqxx::work tx(conn_);
    try {
        tx.exec_params(
            "INSERT INTO students (id, name, surname, dept, email) VALUES ($1, $2, $3, $4, $5)",
            s.id, s.name, s.surname, s.dept, s.email);
        tx.commit();
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error("A student with this ID or email already exists");
    }
}

std::vector<Student> Database::list() {
    pqxx::work tx(conn_);
    pqxx::result rows =
        tx.exec("SELECT id, name, surname, dept, email FROM students ORDER BY id");
    tx.commit();

    std::vector<Student> students;
    for (const auto& row : rows) {
        students.push_back({row[0].as<int>(), row[1].as<std::string>(),
                            row[2].as<std::string>(), row[3].as<std::string>(),
                            row[4].as<std::string>()});
    }
    return students;
}

void Database::update(int id,
                      const std::optional<std::string>& name,
                      const std::optional<std::string>& surname,
                      const std::optional<std::string>& dept,
                      const std::optional<std::string>& email) {
    pqxx::work tx(conn_);

    std::vector<std::string> sets;
    if (name) sets.push_back("name=" + tx.quote(*name));
    if (surname) sets.push_back("surname=" + tx.quote(*surname));
    if (dept) sets.push_back("dept=" + tx.quote(*dept));
    if (email) sets.push_back("email=" + tx.quote(*email));
    if (sets.empty()) throw std::runtime_error("Nothing to update");

    std::string sql = "UPDATE students SET ";
    for (std::size_t i = 0; i < sets.size(); ++i) {
        if (i > 0) sql += ", ";
        sql += sets[i];
    }
    sql += " WHERE id=" + std::to_string(id);

    try {
        pqxx::result result = tx.exec(sql);
        if (result.affected_rows() == 0) {
            throw std::runtime_error("No student with ID " + std::to_string(id));
        }
        tx.commit();
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error("Another student already uses this email");
    }
}

void Database::remove(int id) {
    pqxx::work tx(conn_);
    pqxx::result result = tx.exec_params("DELETE FROM students WHERE id=$1", id);
    if (result.affected_rows() == 0) {
        throw std::runtime_error("No student with ID " + std::to_string(id));
    }
    tx.commit();
}

}  // namespace sis
