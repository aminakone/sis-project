#pragma once
#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <vector>

namespace sis {

struct Student {
    int id;
    std::string name;
    std::string surname;
    std::string dept;
    std::string email;
};

// Reads DB_HOST, DB_PORT, POSTGRES_USER, POSTGRES_PASSWORD, POSTGRES_DB.
std::string connection_string_from_env();

class Database {
public:
    Database();

    void add(const Student& student);
    std::vector<Student> list();
    void update(int id,
                const std::optional<std::string>& name,
                const std::optional<std::string>& surname,
                const std::optional<std::string>& dept,
                const std::optional<std::string>& email);
    void remove(int id);

private:
    pqxx::connection conn_;
};

}  // namespace sis
