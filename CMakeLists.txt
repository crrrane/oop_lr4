cmake_minimum_required(VERSION 3.10)

project(oop4
    VERSION 1.0.0
    DESCRIPTION "Лабораторная работа 4"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIBRARY_SOURCES main.cpp)

add_library(lab_04_lib ${LIBRARY_SOURCES})

add_executable(lab_04 main.cpp)
target_link_libraries(lab_04 PRIVATE lab_04_lib)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(_test _test.cpp)
target_link_libraries(_test PRIVATE gtest_main lab_04_lib)
target_include_directories(_test PRIVATE ${INCLUDE_DIR})

include(GoogleTest)
gtest_discover_tests(_test)