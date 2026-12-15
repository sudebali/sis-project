#pragma once

#include <string>

// Appends timestamped lines to a log file:
//   2026-12-09T16:50:00Z [INFO] add: student 1001 (ali@school.edu)
// The file is $LOG_FILE, or /var/log/sis/sis.log by default.
// If the file cannot be opened, logging is skipped and the program keeps working.
class Logger {
public:
    static void init();
    static void info(const std::string& message);
    static void error(const std::string& message);

private:
    static void write(const char* level, const std::string& message);
};
