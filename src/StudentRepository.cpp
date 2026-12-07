#include "StudentRepository.hpp"

void StudentRepository::add(const Student& student) {
    pqxx::work tx(conn_);
    tx.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id, student.name, student.surname, student.department, student.email);
    tx.commit();
}

std::vector<Student> StudentRepository::list() {
    pqxx::read_transaction tx(conn_);
    const pqxx::result rows = tx.exec(
        "SELECT id, name, surname, department, email FROM students ORDER BY id");

    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        Student s;
        s.id = row[0].as<int>();
        s.name = row[1].as<std::string>();
        s.surname = row[2].as<std::string>();
        s.department = row[3].as<std::string>();
        s.email = row[4].as<std::string>();
        students.push_back(s);
    }
    return students;
}
