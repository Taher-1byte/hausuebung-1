cmake_minimum_required(VERSION 3.26)
project(Hausuebung1)

set(CMAKE_CXX_STANDARD 14)

add_executable(Hausuebung1
        src/main.c
        src/matrix.c
        src/matrix.h
        src/allocledger.cpp
        src/allocledger.hpp
        src/allocledger_use.h
)

# Fetch GoogleTest
Include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_matrix_public
        src/matrix.c
        src/matrix.h
        src/matrix.test-pub.cpp
        src/testhelper.cpp
        src/testhelper.hpp
        src/allocledger.cpp
        src/allocledger.hpp
        src/allocledger_use.h
)
add_executable(test_matrix_private
        src/matrix.c
        src/matrix.h
        src/matrix.test-private.cpp
        src/testhelper.cpp
        src/testhelper.hpp
        src/allocledger.cpp
        src/allocledger.hpp
        src/allocledger_use.h
)

target_link_libraries(test_matrix_public PRIVATE GTest::gtest_main)
target_link_libraries(test_matrix_private PRIVATE GTest::gtest_main)
target_include_directories(test_matrix_public PRIVATE src/)
target_include_directories(test_matrix_private PRIVATE src/)
include(GoogleTest)
gtest_discover_tests(test_matrix_public)
gtest_discover_tests(test_matrix_private)
