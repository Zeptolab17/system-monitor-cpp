cmake_minimum_required(VERSION 3.14)
project(SystemMonitorProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Основная программа мониторинга
add_executable(monitor_app SystemMonitor.cpp)
target_link_libraries(monitor_app PRIVATE Threads::Threads)

# Скачиваем и подключаем GoogleTest через Git (самый надёжный способ)
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com
  GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Исполняемый файл юнит-тестов
add_executable(run_tests tests.cpp)
target_link_libraries(run_tests PRIVATE GTest::gtest_main Threads::Threads)

include(GoogleTest)
gtest_discover_tests(run_tests)
