cmake_minimum_required(VERSION 3.16)
project(mini_5g_phy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Core PHY Library
add_library(phy_core STATIC src/phy_sim.cpp)
target_include_directories(phy_core PUBLIC include)

if(MSVC)
    target_compile_options(phy_core PRIVATE /W4)
else()
    target_compile_options(phy_core PRIVATE -Wall -Wextra -O2)
endif()

# 2. Simulator CLI Binary
add_executable(phy_sim src/main.cpp)
target_link_libraries(phy_sim PRIVATE phy_core)

# 3. GoogleTest Setup (auto-fetched)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# Prevents CRT mismatch linker errors on Windows/MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(phy_tests tests/test_phy_sim.cpp)
target_link_libraries(phy_tests PRIVATE phy_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(phy_tests)