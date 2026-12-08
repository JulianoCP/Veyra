cmake_minimum_required(VERSION 3.20)
project(KuberLeader LANGUAGES CXX)

add_executable(leaderboard_api src/main.cpp src/leaderboard/leaderboard.cpp)
target_compile_features(leaderboard_api PRIVATE cxx_std_17)
target_include_directories(leaderboard_api PRIVATE third_party)