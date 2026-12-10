// Integration tests for StudentRepository.
// They need a running PostgreSQL (./scripts/start.sh) and use ids 900001-900003 only.
#include <algorithm>
#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <vector>

#include "Database.hpp"
#include "StudentRepository.hpp"
#include "TestFramework.hpp"

namespace {

constexpr int kId = 900001;
constexpr int kOtherId = 900002;
constexpr int kMissingId = 900003;

Database& testDb() {
    static Database db(DbConfig::fromEnv());
    return db;
}

StudentRepository repo() {
    return StudentRepository(testDb().connection());
}

void cleanup() {
    repo().remove(kId);
    repo().remove(kOtherId);
    repo().remove(kMissingId);
}

Student sample(int id, const std::string& email) {
    Student s;
    s.id = id;
    s.name = "Test";
    s.surname = "Student";
    s.department = "CSE";
    s.email = email;
    return s;
}

std::optional<Student> findById(int id) {
    const std::vector<Student> all = repo().list();
    const auto it = std::find_if(all.begin(), all.end(), [id](const Student& s) { return s.id == id; });
    if (it == all.end()) {
        return std::nullopt;
    }
    return *it;
}

}  // namespace

TEST(add_then_list_contains_student) {
    cleanup();
    repo().add(sample(kId, "test1@school.edu"));
    const auto found = findById(kId);
    CHECK(found.has_value());
    CHECK_EQ(found->email, std::string("test1@school.edu"));
    cleanup();
}

TEST(add_duplicate_id_throws_and_keeps_one_row) {
    cleanup();
    repo().add(sample(kId, "test1@school.edu"));
    CHECK_THROWS(repo().add(sample(kId, "other@school.edu")), pqxx::unique_violation);
    const auto found = findById(kId);
    CHECK(found.has_value());
    CHECK_EQ(found->email, std::string("test1@school.edu"));  // rollback: first row unchanged
    cleanup();
}

TEST(add_duplicate_email_throws) {
    cleanup();
    repo().add(sample(kId, "same@school.edu"));
    CHECK_THROWS(repo().add(sample(kOtherId, "same@school.edu")), pqxx::unique_violation);
    CHECK(!findById(kOtherId).has_value());
    cleanup();
}

TEST(update_changes_only_given_fields) {
    cleanup();
    repo().add(sample(kId, "before@school.edu"));
    StudentUpdate changes;
    changes.email = "after@school.edu";
    CHECK(repo().update(kId, changes));
    const auto found = findById(kId);
    CHECK(found.has_value());
    CHECK_EQ(found->email, std::string("after@school.edu"));
    CHECK_EQ(found->name, std::string("Test"));  // not touched
    cleanup();
}

TEST(update_and_delete_unknown_id_return_false) {
    cleanup();
    StudentUpdate changes;
    changes.name = "Nobody";
    CHECK(!repo().update(kMissingId, changes));
    CHECK(!repo().remove(kMissingId));
}

TEST(remove_deletes_student) {
    cleanup();
    repo().add(sample(kId, "delete@school.edu"));
    CHECK(repo().remove(kId));
    CHECK(!findById(kId).has_value());
}

int main() {
    try {
        testDb().ensureSchema();
    } catch (const std::exception& e) {
        std::cout << "[ FAIL ] cannot connect to the database: " << e.what() << "\n";
        return 1;
    }
    const int result = runAllTests();
    cleanup();
    return result;
}
