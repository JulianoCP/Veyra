cmake_minimum_required(VERSION 3.20)
project(Veyra LANGUAGES CXX)

add_executable(veyra_api src/main.cpp src/modules/leaderboard/leaderboard.cpp)
target_compile_features(veyra_api PRIVATE cxx_std_17)
target_include_directories(veyra_api PRIVATE third_party)