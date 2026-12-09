#include <exception>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "Database.hpp"
#include "Logger.hpp"
#include "StudentRepository.hpp"
#include "Validator.hpp"

namespace {

using Options = std::map<std::string, std::string>;
using validation::ValidationError;

void printUsage() {
    std::cout << "Student Information System (sis)\n\n"
              << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ...] [--surname ...] [--dept ...] [--email ...]\n"
              << "  sis delete --id <id>\n"
              << "  sis db-check\n"
              << "  sis help\n";
}

Options parseOptions(int argc, char* argv[]) {
    const std::set<std::string> allowed = {"id", "name", "surname", "dept", "email"};
    Options options;
    for (int i = 2; i < argc; ++i) {
        const std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            throw ValidationError("invalid argument '" + key + "'");
        }
        const std::string name = key.substr(2);
        if (allowed.count(name) == 0) {
            throw ValidationError("unknown option '" + key + "'");
        }
        options[name] = argv[++i];
    }
    return options;
}

std::string requireOption(const Options& options, const std::string& key) {
    const auto it = options.find(key);
    if (it == options.end()) {
        throw ValidationError("missing required option --" + key);
    }
    return it->second;
}

std::optional<std::string> optionalOption(const Options& options, const std::string& key) {
    const auto it = options.find(key);
    if (it == options.end()) {
        return std::nullopt;
    }
    return it->second;
}

void printStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(15) << "NAME"
              << std::setw(15) << "SURNAME" << std::setw(10) << "DEPT" << "EMAIL\n";
    for (const auto& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(15) << s.name
                  << std::setw(15) << s.surname << std::setw(10) << s.department << s.email << "\n";
    }
    std::cout << students.size() << " student(s)\n";
}

int run(const std::string& command, const Options& options) {
    // Validate input before touching the database
    Student student;
    StudentUpdate changes;
    if (command == "add") {
        student.id = validation::parseId(requireOption(options, "id"));
        student.name = validation::validateName(requireOption(options, "name"), "name");
        student.surname = validation::validateName(requireOption(options, "surname"), "surname");
        student.department = validation::validateDepartment(requireOption(options, "dept"));
        student.email = validation::validateEmail(requireOption(options, "email"));
    } else if (command == "update" || command == "delete") {
        student.id = validation::parseId(requireOption(options, "id"));
    }
    if (command == "update") {
        if (auto v = optionalOption(options, "name")) changes.name = validation::validateName(*v, "name");
        if (auto v = optionalOption(options, "surname")) changes.surname = validation::validateName(*v, "surname");
        if (auto v = optionalOption(options, "dept")) changes.department = validation::validateDepartment(*v);
        if (auto v = optionalOption(options, "email")) changes.email = validation::validateEmail(*v);
        if (changes.empty()) {
            throw ValidationError("nothing to update: give at least one of --name, --surname, --dept, --email");
        }
    }

    const DbConfig config = DbConfig::fromEnv();
    Database db(config);
    db.ensureSchema();

    if (command == "db-check") {
        Logger::info("db-check: connected to " + config.dbname);
        std::cout << "[sis] Connected to database '" << config.dbname << "' at " << config.host
                  << ":" << config.port << "\n"
                  << "[sis] Table 'students' is ready\n";
        return 0;
    }

    StudentRepository repo(db.connection());
    const std::string id = std::to_string(student.id);

    if (command == "add") {
        repo.add(student);
        Logger::info("add: student " + id + " (" + student.email + ")");
        std::cout << "[sis] Student " << id << " added\n";
        return 0;
    }

    if (command == "list") {
        const std::vector<Student> students = repo.list();
        Logger::info("list: " + std::to_string(students.size()) + " student(s)");
        printStudents(students);
        return 0;
    }

    if (command == "update") {
        if (!repo.update(student.id, changes)) {
            Logger::error("update: student " + id + " not found");
            std::cerr << "Error: student " << id << " not found\n";
            return 1;
        }
        Logger::info("update: student " + id);
        std::cout << "[sis] Student " << id << " updated\n";
        return 0;
    }

    // command == "delete"
    if (!repo.remove(student.id)) {
        Logger::error("delete: student " + id + " not found");
        std::cerr << "Error: student " << id << " not found\n";
        return 1;
    }
    Logger::info("delete: student " + id);
    std::cout << "[sis] Student " << id << " deleted\n";
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    const std::string command = argv[1];
    if (command == "help" || command == "--help" || command == "-h") {
        printUsage();
        return 0;
    }

    Logger::init();

    const std::set<std::string> known = {"add", "list", "update", "delete", "db-check"};
    if (known.count(command) == 0) {
        Logger::error("unknown command '" + command + "'");
        std::cerr << "Error: unknown command '" << command << "'\n";
        printUsage();
        return 1;
    }

    try {
        const Options options = parseOptions(argc, argv);
        return run(command, options);
    } catch (const pqxx::unique_violation&) {
        Logger::error(command + ": duplicate id or email");
        std::cerr << "Error: a student with the same id or email already exists\n";
    } catch (const pqxx::broken_connection& e) {
        Logger::error(command + ": database connection failed: " + e.what());
        std::cerr << "Error: cannot connect to the database: " << e.what() << "\n";
    } catch (const ValidationError& e) {
        Logger::error(command + ": invalid input: " + e.what());
        std::cerr << "Error: " << e.what() << "\nRun 'sis help' for usage.\n";
    } catch (const std::exception& e) {
        Logger::error(command + ": " + e.what());
        std::cerr << "Error: " << e.what() << "\n";
    }
    return 1;
}
