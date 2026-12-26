cmake_minimum_required(VERSION 3.16)
project(lab2 LANGUAGES CXX)

add_executable(lab2 suffixTree.cpp)
target_compile_features(lab2 PRIVATE cxx_std_20)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_statistics tests/test_statistics.cpp)
    target_compile_features(test_statistics PRIVATE cxx_std_20)
    add_test(NAME matching_statistics COMMAND test_statistics)
endif()
