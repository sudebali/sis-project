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

bool StudentRepository::update(int id, const StudentUpdate& changes) {
    std::string setClause;
    pqxx::params params;
    int index = 1;

    auto addField = [&](const char* column, const std::optional<std::string>& value) {
        if (!value) {
            return;
        }
        if (!setClause.empty()) {
            setClause += ", ";
        }
        setClause += std::string(column) + " = $" + std::to_string(index++);
        params.append(*value);
    };
    addField("name", changes.name);
    addField("surname", changes.surname);
    addField("department", changes.department);
    addField("email", changes.email);
    params.append(id);

    pqxx::work tx(conn_);
    const pqxx::result result = tx.exec_params(
        "UPDATE students SET " + setClause + " WHERE id = $" + std::to_string(index), params);
    tx.commit();
    return result.affected_rows() > 0;
}

bool StudentRepository::remove(int id) {
    pqxx::work tx(conn_);
    const pqxx::result result = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    tx.commit();
    return result.affected_rows() > 0;
}
