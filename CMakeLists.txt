cmake_minimum_required(VERSION 3.11.3)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(calculator_lib
    src/calculator.cpp
)

target_include_directories(calculator_lib
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

add_executable(calculator
    src/main.cpp
)

target_link_libraries(calculator
    calculator_lib
)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(calculator_tests
    tests/calculator_test.cpp
)

target_link_libraries(
    calculator_tests
    calculator_lib
    GTest::gtest
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(calculator_tests)