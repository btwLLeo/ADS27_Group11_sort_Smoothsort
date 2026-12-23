cmake_minimum_required(VERSION 3.14)
project(smoothsort)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # -std=c++20, not -std=gnu++20

include_directories(${CMAKE_SOURCE_DIR}/include)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# course flags; added after googletest so they apply to our targets only
add_compile_options(-O2 -Wall -Wextra -Werror)

enable_testing()
include(GoogleTest)

# main program: compares smoothsort against heapsort and std::sort
add_executable(smoothsort src/main.cpp src/smoothsort.cpp src/heapsort.cpp)

# benchmark: writes one CSV per algorithm into results/
add_executable(benchmark benchmark/benchmark.cpp src/smoothsort.cpp src/heapsort.cpp)
target_compile_definitions(benchmark PRIVATE RESULTS_DIR="${CMAKE_SOURCE_DIR}/results")

# one gtest executable per test file
foreach(name heapsort smoothsort)
  add_executable(test_${name} tests/test_${name}.cpp src/smoothsort.cpp src/heapsort.cpp)
  target_link_libraries(test_${name} GTest::gtest_main)
  target_compile_definitions(test_${name} PRIVATE UNIT_TESTING)
  gtest_discover_tests(test_${name})
endforeach()
