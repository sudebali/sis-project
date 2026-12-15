#include "Logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>

namespace {

std::ofstream& logFile() {
    static std::ofstream file;
    return file;
}

}  // namespace

void Logger::init() {
    const char* env = std::getenv("LOG_FILE");
    const std::string path = (env != nullptr && *env != '\0') ? env : "/var/log/sis/sis.log";
    logFile().open(path, std::ios::app);
}

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}

void Logger::write(const char* level, const std::string& message) {
    std::ofstream& file = logFile();
    if (!file.is_open()) {
        return;
    }
    const std::time_t now = std::time(nullptr);
    std::tm utc{};
    gmtime_r(&now, &utc);
    file << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ") << " [" << level << "] " << message << "\n";
    file.flush();
}
