#pragma once

#include <pqxx/pqxx>
#include <vector>

#include "Student.hpp"

// All SQL for the students table lives here.
// Every write runs inside a transaction: commit on success,
// automatic rollback if an exception is thrown before commit().
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn) : conn_(conn) {}

    void add(const Student& student);
    std::vector<Student> list();

private:
    pqxx::connection& conn_;
};
