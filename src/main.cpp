#include <exception>
#include <iostream>
#include <map>
#include <string>

#include "Database.hpp"

static void printUsage() {
    std::cout << "Student Information System (sis)\n\n"
              << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ...] [--surname ...] [--dept ...] [--email ...]\n"
              << "  sis delete --id <id>\n"
              << "  sis db-check\n"
              << "  sis help\n";
}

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

    if (command == "db-check") {
        try {
            const DbConfig config = DbConfig::fromEnv();
            Database db(config);
            db.ensureSchema();
            std::cout << "[sis] Connected to database '" << config.dbname
                      << "' at " << config.host << ":" << config.port << "\n"
                      << "[sis] Table 'students' is ready\n";
            return 0;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    std::map<std::string, std::string> options;
    for (int i = 2; i < argc; ++i) {
        const std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            std::cerr << "Error: invalid argument '" << key << "'\n";
            return 1;
        }
        options[key.substr(2)] = argv[++i];
    }

    if (command == "add" || command == "list" || command == "update" || command == "delete") {
        std::cout << "[sis] command: " << command << "\n";
        for (const auto& [key, value] : options) {
            std::cout << "  " << key << " = " << value << "\n";
        }
        std::cout << "[sis] TODO: database operation not implemented yet\n";
        return 0;
    }

    std::cerr << "Error: unknown command '" << command
cat > src/main.cpp <<'EOF'
#include <exception>
#include <iostream>
#include <map>
#include <string>

#include "Database.hpp"

static void printUsage() {
    std::cout << "Student Information System (sis)\n\n"
              << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ...] [--surname ...] [--dept ...] [--email ...]\n"
              << "  sis delete --id <id>\n"
              << "  sis db-check\n"
              << "  sis help\n";
}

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

    if (command == "db-check") {
        try {
            const DbConfig config = DbConfig::fromEnv();
            Database db(config);
            db.ensureSchema();
            std::cout << "[sis] Connected to database '" << config.dbname
                      << "' at " << config.host << ":" << config.port << "\n"
                      << "[sis] Table 'students' is ready\n";
            return 0;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    std::map<std::string, std::string> options;
    for (int i = 2; i < argc; ++i) {
        const std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            std::cerr << "Error: invalid argument '" << key << "'\n";
            return 1;
        }
        options[key.substr(2)] = argv[++i];
    }

    if (command == "add" || command == "list" || command == "update" || command == "delete") {
        std::cout << "[sis] command: " << command << "\n";
        for (const auto& [key, value] : options) {
            std::cout << "  " << key << " = " << value << "\n";
        }
        std::cout << "[sis] TODO: database operation not implemented yet\n";
        return 0;
    }

    std::cerr << "Error: unknown command '" << command << "'\n";
    printUsage();
    return 1;
}
