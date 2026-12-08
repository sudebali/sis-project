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
#include "StudentRepository.hpp"

namespace {

using Options = std::map<std::string, std::string>;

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
    Options options;
    for (int i = 2; i < argc; ++i) {
        const std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            throw std::invalid_argument("invalid argument '" + key + "'");
        }
        options[key.substr(2)] = argv[++i];
    }
    return options;
}

std::string requireOption(const Options& options, const std::string& key) {
    const auto it = options.find(key);
    if (it == options.end() || it->second.empty()) {
        throw std::invalid_argument("missing required option --" + key);
    }
    return it->second;
}

int parseId(const std::string& text) {
    std::size_t pos = 0;
    int id = 0;
    try {
        id = std::stoi(text, &pos);
    } catch (const std::exception&) {
        throw std::invalid_argument("id must be a number: '" + text + "'");
    }
    if (pos != text.size() || id <= 0) {
        throw std::invalid_argument("id must be a positive number: '" + text + "'");
    }
    return id;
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
    const DbConfig config = DbConfig::fromEnv();
    Database db(config);
    db.ensureSchema();

    if (command == "db-check") {
        std::cout << "[sis] Connected to database '" << config.dbname << "' at " << config.host
                  << ":" << config.port << "\n"
                  << "[sis] Table 'students' is ready\n";
        return 0;
    }

    StudentRepository repo(db.connection());

    if (command == "add") {
        Student s;
        s.id = parseId(requireOption(options, "id"));
        s.name = requireOption(options, "name");
        s.surname = requireOption(options, "surname");
        s.department = requireOption(options, "dept");
        s.email = requireOption(options, "email");
        repo.add(s);
        std::cout << "[sis] Student " << s.id << " added\n";
        return 0;
    }

    if (command == "list") {
        printStudents(repo.list());
        return 0;
    }

    if (command == "update") {
        const int id = parseId(requireOption(options, "id"));
        StudentUpdate changes;
        const auto optionalValue = [&](const std::string& key) -> std::optional<std::string> {
            const auto it = options.find(key);
            if (it == options.end()) {
                return std::nullopt;
            }
            if (it->second.empty()) {
                throw std::invalid_argument("--" + key + " cannot be empty");
            }
            return it->second;
        };
        changes.name = optionalValue("name");
        changes.surname = optionalValue("surname");
        changes.department = optionalValue("dept");
        changes.email = optionalValue("email");
        if (changes.empty()) {
            throw std::invalid_argument("nothing to update: give at least one of --name, --surname, --dept, --email");
        }
        if (!repo.update(id, changes)) {
            std::cerr << "Error: student " << id << " not found\n";
            return 1;
        }
        std::cout << "[sis] Student " << id << " updated\n";
        return 0;
    }

    // command == "delete"
    const int id = parseId(requireOption(options, "id"));
    if (!repo.remove(id)) {
        std::cerr << "Error: student " << id << " not found\n";
        return 1;
    }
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

    const std::set<std::string> known = {"add", "list", "update", "delete", "db-check"};
    if (known.count(command) == 0) {
        std::cerr << "Error: unknown command '" << command << "'\n";
        printUsage();
        return 1;
    }

    try {
        const Options options = parseOptions(argc, argv);
        return run(command, options);
    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: a student with the same id or email already exists\n";
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "Error: cannot connect to the database: " << e.what() << "\n";
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\nRun 'sis help' for usage.\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
    return 1;
}
