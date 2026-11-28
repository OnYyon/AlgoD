cmake_minimum_required(VERSION 3.20)
project(contest_2_CXX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(task1 src/task1.cpp)
# add_executable(task2 src/task2.cpp)
# add_executable(task2_1 src/task2_1.cpp)
# add_executable(task3 src/task3.cpp)
# add_executable(task4 src/task4.cpp)
# add_executable(task5 src/task5.cpp)
