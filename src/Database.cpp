#include "Database.hpp"

#include <cstdlib>
#include <stdexcept>

namespace {

std::string requireEnv(const char* name) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        throw std::runtime_error(std::string("Missing environment variable: ") + name);
    }
    return value;
}

}  // namespace

DbConfig DbConfig::fromEnv() {
    DbConfig config;
    config.host = requireEnv("DB_HOST");
    config.port = requireEnv("DB_PORT");
    config.dbname = requireEnv("POSTGRES_DB");
    config.user = requireEnv("POSTGRES_USER");
    config.password = requireEnv("POSTGRES_PASSWORD");
    return config;
}

std::string DbConfig::connectionString() const {
    return "host=" + host + " port=" + port + " dbname=" + dbname +
           " user=" + user + " password=" + password;
}

Database::Database(const DbConfig& config) : conn_(config.connectionString()) {}

void Database::ensureSchema() {
    pqxx::work tx(conn_);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        " id INTEGER PRIMARY KEY,"
        " name VARCHAR(100) NOT NULL,"
        " surname VARCHAR(100) NOT NULL,"
        " department VARCHAR(50) NOT NULL,"
        " email VARCHAR(255) NOT NULL UNIQUE,"
        " created_at TIMESTAMP NOT NULL DEFAULT NOW())");
    tx.commit();
}
