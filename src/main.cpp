#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>

#include "database.h"
#include "logger.h"
#include "validation.h"

namespace {

using Args = std::map<std::string, std::string>;

void usage() {
    std::cerr << "Usage:\n"
                 "  sis add --id N --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
                 "  sis list\n"
                 "  sis update --id N [--name NAME] [--surname SURNAME] [--dept DEPT] [--email EMAIL]\n"
                 "  sis delete --id N\n";
}

bool parse_args(int argc, char** argv, const std::set<std::string>& allowed, Args& out) {
    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || allowed.count(key.substr(2)) == 0) {
            std::cerr << "Error: unknown option '" << key << "'\n";
            return false;
        }
        if (i + 1 >= argc) {
            std::cerr << "Error: option '" << key << "' needs a value\n";
            return false;
        }
        out[key.substr(2)] = argv[i + 1];
    }
    return true;
}

bool check(const sis::ValidationResult& result) {
    if (!result.ok) std::cerr << "Error: " << result.message << "\n";
    return result.ok;
}

bool has_all(const Args& args, const std::set<std::string>& required) {
    for (const auto& key : required) {
        if (args.count(key) == 0) {
            std::cerr << "Error: missing --" << key << "\n";
            return false;
        }
    }
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        usage();
        return 2;
    }
    const std::string command = argv[1];

    try {
        if (command == "add") {
            Args a;
            if (!parse_args(argc, argv, {"id", "name", "surname", "dept", "email"}, a)) return 2;
            if (!has_all(a, {"id", "name", "surname", "dept", "email"})) return 2;
            if (!check(sis::validate_id(a["id"])) ||
                !check(sis::validate_name("Name", a["name"])) ||
                !check(sis::validate_name("Surname", a["surname"])) ||
                !check(sis::validate_dept(a["dept"])) ||
                !check(sis::validate_email(a["email"]))) {
                return 2;
            }
            sis::Database db;
            db.add({std::stoi(a["id"]), a["name"], a["surname"], a["dept"], a["email"]});
            sis::log(sis::Level::Info, "added student id=" + a["id"]);
            std::cout << "Added student " << a["id"] << "\n";

        } else if (command == "list") {
            sis::Database db;
            auto students = db.list();
            if (students.empty()) {
                std::cout << "No students.\n";
            } else {
                std::cout << std::left << std::setw(10) << "ID" << std::setw(16) << "NAME"
                          << std::setw(16) << "SURNAME" << std::setw(10) << "DEPT" << "EMAIL\n";
                for (const auto& s : students) {
                    std::cout << std::left << std::setw(10) << s.id << std::setw(16) << s.name
                              << std::setw(16) << s.surname << std::setw(10) << s.dept
                              << s.email << "\n";
                }
            }
            sis::log(sis::Level::Info, "listed " + std::to_string(students.size()) + " students");

        } else if (command == "update") {
            Args a;
            if (!parse_args(argc, argv, {"id", "name", "surname", "dept", "email"}, a)) return 2;
            if (!has_all(a, {"id"})) return 2;
            if (a.size() < 2) {
                std::cerr << "Error: give at least one field to update\n";
                return 2;
            }
            if (!check(sis::validate_id(a["id"]))) return 2;
            std::optional<std::string> name, surname, dept, email;
            if (a.count("name")) {
                if (!check(sis::validate_name("Name", a["name"]))) return 2;
                name = a["name"];
            }
            if (a.count("surname")) {
                if (!check(sis::validate_name("Surname", a["surname"]))) return 2;
                surname = a["surname"];
            }
            if (a.count("dept")) {
                if (!check(sis::validate_dept(a["dept"]))) return 2;
                dept = a["dept"];
            }
            if (a.count("email")) {
                if (!check(sis::validate_email(a["email"]))) return 2;
                email = a["email"];
            }
            sis::Database db;
            db.update(std::stoi(a["id"]), name, surname, dept, email);
            sis::log(sis::Level::Info, "updated student id=" + a["id"]);
            std::cout << "Updated student " << a["id"] << "\n";

        } else if (command == "delete") {
            Args a;
            if (!parse_args(argc, argv, {"id"}, a)) return 2;
            if (!has_all(a, {"id"})) return 2;
            if (!check(sis::validate_id(a["id"]))) return 2;
            sis::Database db;
            db.remove(std::stoi(a["id"]));
            sis::log(sis::Level::Info, "deleted student id=" + a["id"]);
            std::cout << "Deleted student " << a["id"] << "\n";

        } else {
            std::cerr << "Error: unknown command '" << command << "'\n";
            usage();
            return 2;
        }
    } catch (const pqxx::broken_connection&) {
        sis::log(sis::Level::Error, "cannot connect to database");
        std::cerr << "Error: cannot connect to the database. Run ./scripts/start.sh first.\n";
        return 1;
    } catch (const std::exception& e) {
        sis::log(sis::Level::Error, e.what());
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
