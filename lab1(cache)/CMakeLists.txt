cmake_minimum_required(VERSION 4.1)
project(lab1)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab1 src/main.cpp
        include/ICache.h
        src/LRUCache.cpp
        include/LRUCache.h
        src/LFUCache.cpp
        include/LFUCache.h
        src/CachedFibonacci.cpp
        include/CachedFibonacci.h)
target_include_directories(lab1 PRIVATE include)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(cache_tests
        src/cache_tests.cpp
        src/LRUCache.cpp
        src/LFUCache.cpp
        src/CachedFibonacci.cpp)

target_include_directories(cache_tests PRIVATE include)
target_link_libraries(cache_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(cache_tests)

add_executable(cache_benchmarks
        src/cache_benchmarks.cpp
        src/LRUCache.cpp
        src/LFUCache.cpp
        src/CachedFibonacci.cpp)
target_include_directories(cache_benchmarks PRIVATE include)
