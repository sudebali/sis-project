#pragma once

#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <vector>

#include "Student.hpp"

// Fields that can be changed with "sis update"; empty optionals are left unchanged
struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;

    bool empty() const { return !name && !surname && !department && !email; }
};

// All SQL for the students table lives here.
// Every write runs inside a transaction: commit on success,
// automatic rollback if an exception is thrown before commit().
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn) : conn_(conn) {}

    void add(const Student& student);
    std::vector<Student> list();

    // Return false if no student with this id exists
    bool update(int id, const StudentUpdate& changes);
    bool remove(int id);

private:
    pqxx::connection& conn_;
};
