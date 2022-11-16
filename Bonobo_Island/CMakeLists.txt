# cmake -S. -Bbuild
# cmake --build build

cmake_minimum_required(VERSION 3.14)
project(bonobo_island)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(bonobo_island src/main.cpp src/fuggvenyek.h src/fuggvenyek_return.h)

file(COPY src/story.txt
     DESTINATION Debug)


include(GoogleTest)


enable_testing()

add_executable(test_bonobo_island test/unit_test.cpp)
target_link_libraries(test_bonobo_island gtest_main)
include(GoogleTest)
gtest_discover_tests(test_bonobo_island)
