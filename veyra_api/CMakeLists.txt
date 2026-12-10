cmake_minimum_required(VERSION 3.20)
project(Veyra LANGUAGES CXX)

# =========================================================
# C++ Configuration
# =========================================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================================================
# Dependencies
# =========================================================

find_package(Drogon CONFIG REQUIRED)

# =========================================================
# Application
# =========================================================

add_executable(
    veyra_api
    src/main.cpp
    src/core/database/database.cpp
    src/core/database/generated/Scores.cc
    src/modules/leaderboard/controller/leaderboard_controller.cpp
    src/modules/leaderboard/service/leaderboard_service.cpp
    src/modules/leaderboard/repository/leaderboard_repository.cpp
)

set_target_properties(
    veyra_api PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# =========================================================
# Include Directories
# =========================================================

target_include_directories(
    veyra_api PRIVATE
    src
)

# =========================================================
# Libraries
# =========================================================

target_link_libraries(
    veyra_api PRIVATE
    Drogon::Drogon
)

# =========================================================
# Testing
# =========================================================

option(BUILD_TESTING "Build automated tests" OFF)
include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)

    add_executable(
        veyra_unit_tests
        tests/unit/leaderboard/leaderboard_service_test.cpp
        src/modules/leaderboard/service/leaderboard_service.cpp
    )

    target_include_directories(
        veyra_unit_tests PRIVATE
        src
        tests
    )

    target_link_libraries(
        veyra_unit_tests PRIVATE
        GTest::gtest_main
        GTest::gmock
    )

    include(GoogleTest)

    gtest_discover_tests(veyra_unit_tests)
endif()