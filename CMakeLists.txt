cmake_minimum_required(VERSION 3.14)

project(ExpensesApp)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Your application
add_executable(ExpensesApp
    main.cpp
    expense.cpp
    expensesManager.cpp
    expensesFileReader.cpp
    expensesFileWriter.cpp
)

# Enable testing
enable_testing()

# Download GoogleTest
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

# Force Google Test to use shared C++ runtime library to match the test project
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Tests
add_executable(ExpensesTests
    tests/ExpensesTest.cpp
    expense.cpp
)

target_link_libraries(ExpensesTests
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(ExpensesTests)