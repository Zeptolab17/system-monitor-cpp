cmake_minimum_required(VERSION 3.14)
project(SystemMonitorProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(GTest REQUIRED)

# Основная программа мониторинга
add_executable(monitor_app SystemMonitor.cpp)
target_link_libraries(monitor_app PRIVATE Threads::Threads)

# Исполняемый файл юнит-тестов
enable_testing()
add_executable(run_tests tests.cpp)
target_link_libraries(run_tests PRIVATE GTest::gtest_main Threads::Threads)

include(GoogleTest)
gtest_discover_tests(run_tests)
