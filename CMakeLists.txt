cmake_minimum_required(VERSION 3.16)
project(TournamentManager LANGUAGES CXX)

add_executable(tournament
    source/main.cpp
    source/Player.cpp
    source/Match.cpp
    source/Tournament.cpp
    source/ScoringRules.cpp
)
target_include_directories(tournament PRIVATE headers)
target_compile_features(tournament PRIVATE cxx_std_17)
