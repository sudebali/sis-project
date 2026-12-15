cmake_minimum_required(VERSION 3.16)
project(sis VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Core library: everything except main(), shared by the app and the tests
add_library(sis_core STATIC
    src/Database.cpp
    src/StudentRepository.cpp
    src/Validator.cpp
    src/Logger.cpp)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

# CLI application
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

# Tests (run with: ctest --test-dir build --output-on-failure)
option(SIS_BUILD_TESTS "Build unit and integration tests" ON)
if(SIS_BUILD_TESTS)
    enable_testing()

    add_executable(unit_tests tests/test_validator.cpp)
    target_include_directories(unit_tests PRIVATE tests)
    target_link_libraries(unit_tests PRIVATE sis_core)
    add_test(NAME unit_tests COMMAND unit_tests)

    add_executable(integration_tests tests/test_repository.cpp)
    target_include_directories(integration_tests PRIVATE tests)
    target_link_libraries(integration_tests PRIVATE sis_core)
    add_test(NAME integration_tests COMMAND integration_tests)
endif()
