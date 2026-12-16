#include <functional>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "database.h"
#include "validation.h"

namespace {

struct Failure : std::runtime_error {
    using std::runtime_error::runtime_error;
};

#define CHECK(cond)                                                                   \
    do {                                                                              \
        if (!(cond))                                                                  \
            throw Failure(std::string("CHECK failed: ") + #cond + " (line " +         \
                          std::to_string(__LINE__) + ")");                            \
    } while (0)

#define CHECK_THROWS(expr)                                                            \
    do {                                                                              \
        bool threw = false;                                                           \
        try {                                                                         \
            expr;                                                                     \
        } catch (const std::exception&) {                                             \
            threw = true;                                                             \
        }                                                                             \
        if (!threw)                                                                   \
            throw Failure(std::string("expected an exception: ") + #expr + " (line " + \
                          std::to_string(__LINE__) + ")");                            \
    } while (0)

// ---------- unit tests: validation (no database needed) ----------

void unit_valid_id() {
    CHECK(sis::validate_id("1001").ok);
    CHECK(sis::validate_id("123456789").ok);
}

void unit_invalid_id() {
    CHECK(!sis::validate_id("").ok);
    CHECK(!sis::validate_id("abc").ok);
    CHECK(!sis::validate_id("0").ok);
    CHECK(!sis::validate_id("1234567890").ok);
}

void unit_valid_name() {
    CHECK(sis::validate_name("Name", "Ali").ok);
    CHECK(sis::validate_name("Surname", "O'Neil-Smith").ok);
}

void unit_invalid_name() {
    CHECK(!sis::validate_name("Name", "").ok);
    CHECK(!sis::validate_name("Name", "Al1").ok);
}

void unit_valid_email() {
    CHECK(sis::validate_email("ali@school.edu").ok);
    CHECK(sis::validate_email("ali.yilmaz+cse@stu.school.edu.tr").ok);
}

void unit_invalid_email() {
    CHECK(!sis::validate_email("").ok);
    CHECK(!sis::validate_email("ali.school.edu").ok);
    CHECK(!sis::validate_email("ali@school").ok);
}

void unit_dept() {
    CHECK(sis::validate_dept("CSE").ok);
    CHECK(!sis::validate_dept("").ok);
    CHECK(!sis::validate_dept("CSE;DROP").ok);
}

// ---------- integration tests: CRUD against PostgreSQL ----------

constexpr int kA = 990001;
constexpr int kB = 990002;

void clean(sis::Database& db) {
    for (int id : {kA, kB}) {
        try {
            db.remove(id);
        } catch (const std::exception&) {
        }
    }
}

struct Guard {
    sis::Database& db;
    explicit Guard(sis::Database& d) : db(d) { clean(db); }
    ~Guard() { clean(db); }
};

sis::Student make(int id, const std::string& email) {
    return {id, "Test", "User", "CSE", email};
}

const sis::Student* find(const std::vector<sis::Student>& all, int id) {
    for (const auto& s : all) {
        if (s.id == id) return &s;
    }
    return nullptr;
}

void integration_add_and_list() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    auto all = db.list();
    const sis::Student* s = find(all, kA);
    CHECK(s != nullptr);
    CHECK(s->email == "test-a@example.com");
}

void integration_duplicate_id_rejected() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    CHECK_THROWS(db.add(make(kA, "test-other@example.com")));
}

void integration_duplicate_email_rejected() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    CHECK_THROWS(db.add(make(kB, "test-a@example.com")));
}

void integration_update_changes_email() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    db.update(kA, std::nullopt, std::nullopt, std::nullopt, std::string("test-new@example.com"));
    auto all = db.list();
    const sis::Student* s = find(all, kA);
    CHECK(s != nullptr);
    CHECK(s->email == "test-new@example.com");
}

void integration_update_missing_throws() {
    sis::Database db;
    Guard g(db);
    CHECK_THROWS(db.update(kA, std::nullopt, std::nullopt, std::nullopt,
                           std::string("test-x@example.com")));
}

void integration_delete_removes() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    db.remove(kA);
    auto all = db.list();
    CHECK(find(all, kA) == nullptr);
}

void integration_delete_missing_throws() {
    sis::Database db;
    Guard g(db);
    CHECK_THROWS(db.remove(kA));
}

void integration_failed_update_rolls_back() {
    sis::Database db;
    Guard g(db);
    db.add(make(kA, "test-a@example.com"));
    db.add(make(kB, "test-b@example.com"));
    // Name is valid but the email collides: the whole transaction must roll back.
    CHECK_THROWS(db.update(kB, std::string("Changed"), std::nullopt, std::nullopt,
                           std::string("test-a@example.com")));
    auto all = db.list();
    const sis::Student* b = find(all, kB);
    CHECK(b != nullptr);
    CHECK(b->name == "Test");
    CHECK(b->email == "test-b@example.com");
}

struct TestCase {
    const char* group;
    const char* name;
    void (*fn)();
};

}  // namespace

int main(int argc, char** argv) {
    const std::string filter = argc > 1 ? argv[1] : "all";

    const std::vector<TestCase> tests = {
        {"unit", "valid id", unit_valid_id},
        {"unit", "invalid id", unit_invalid_id},
        {"unit", "valid name", unit_valid_name},
        {"unit", "invalid name", unit_invalid_name},
        {"unit", "valid email", unit_valid_email},
        {"unit", "invalid email", unit_invalid_email},
        {"unit", "department", unit_dept},
        {"integration", "add and list", integration_add_and_list},
        {"integration", "duplicate id rejected", integration_duplicate_id_rejected},
        {"integration", "duplicate email rejected", integration_duplicate_email_rejected},
        {"integration", "update changes email", integration_update_changes_email},
        {"integration", "update missing student throws", integration_update_missing_throws},
        {"integration", "delete removes student", integration_delete_removes},
        {"integration", "delete missing student throws", integration_delete_missing_throws},
        {"integration", "failed update rolls back", integration_failed_update_rolls_back},
    };

    int passed = 0;
    int failed = 0;
    for (const auto& t : tests) {
        if (filter != "all" && filter != t.group) continue;
        try {
            t.fn();
            std::cout << "[PASS] " << t.group << ": " << t.name << "\n";
            ++passed;
        } catch (const std::exception& e) {
            std::cout << "[FAIL] " << t.group << ": " << t.name << " - " << e.what() << "\n";
            ++failed;
        }
    }
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
