#pragma once

// Minimal test framework (no external dependencies).
//   TEST(name) { CHECK(...); CHECK_EQ(a, b); CHECK_THROWS(expr, ExceptionType); }
//   int main() { return runAllTests(); }

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& testRegistry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct TestRegistrar {
    TestRegistrar(const std::string& name, std::function<void()> body) {
        testRegistry().push_back({name, std::move(body)});
    }
};

struct TestFailure : std::runtime_error {
    using std::runtime_error::runtime_error;
};

#define TEST_LOCATION (std::string(__FILE__) + ":" + std::to_string(__LINE__) + ": ")

#define TEST(name)                                          \
    static void name();                                     \
    static const TestRegistrar registrar_##name(#name, name); \
    static void name()

#define CHECK(cond)                                                            \
    do {                                                                       \
        if (!(cond)) throw TestFailure(TEST_LOCATION + "CHECK failed: " #cond); \
    } while (0)

#define CHECK_EQ(actual, expected)                                                         \
    do {                                                                                   \
        if (!((actual) == (expected)))                                                     \
            throw TestFailure(TEST_LOCATION + "CHECK_EQ failed: " #actual " == " #expected); \
    } while (0)

#define CHECK_THROWS(expr, ExceptionType)                                                   \
    do {                                                                                    \
        bool thrown = false;                                                                \
        try {                                                                               \
            (void)(expr);                                                                   \
        } catch (const ExceptionType&) {                                                    \
            thrown = true;                                                                  \
        }                                                                                   \
        if (!thrown)                                                                        \
            throw TestFailure(TEST_LOCATION + "expected " #ExceptionType " from: " #expr);  \
    } while (0)

inline int runAllTests() {
    int failed = 0;
    for (const auto& test : testRegistry()) {
        try {
            test.body();
            std::cout << "[ PASS ] " << test.name << "\n";
        } catch (const std::exception& e) {
            ++failed;
            std::cout << "[ FAIL ] " << test.name << "\n         " << e.what() << "\n";
        }
    }
    const std::size_t total = testRegistry().size();
    std::cout << (total - failed) << "/" << total << " tests passed\n";
    return failed == 0 ? 0 : 1;
}
