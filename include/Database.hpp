#pragma once

#include <pqxx/pqxx>
#include <string>

// Database settings, read from environment variables (see .env.example)
struct DbConfig {
    std::string host;
    std::string port;
    std::string dbname;
    std::string user;
    std::string password;

    static DbConfig fromEnv();
    std::string connectionString() const;
};

// Owns the PostgreSQL connection (libpqxx)
class Database {
public:
    explicit Database(const DbConfig& config);

    // Creates the students table if it does not exist
    void ensureSchema();

    pqxx::connection& connection() { return conn_; }

private:
    pqxx::connection conn_;
};
