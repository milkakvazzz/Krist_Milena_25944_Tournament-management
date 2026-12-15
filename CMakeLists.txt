cmake_minimum_required(VERSION 3.16)
project(TournamentManager LANGUAGES CXX)

option(TOURNAMENT_WITH_QT "Build the graphical mode" OFF)

add_library(tournament_core STATIC
    source/Player.cpp
    source/Match.cpp
    source/Tournament.cpp
    source/ScoringRules.cpp
)
target_include_directories(tournament_core PUBLIC headers)
target_compile_features(tournament_core PUBLIC cxx_std_17)

add_executable(tournament source/main.cpp source/Console.cpp)
target_link_libraries(tournament PRIVATE tournament_core)

if(TOURNAMENT_WITH_QT)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    target_sources(tournament PRIVATE QtApp/QtApp.cpp)
    target_compile_definitions(tournament PRIVATE TOURNAMENT_WITH_QT)
    target_link_libraries(tournament PRIVATE Qt6::Widgets)
endif()
