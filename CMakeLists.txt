cmake_minimum_required(VERSION 3.16)
project(TournamentManager LANGUAGES CXX)

option(TOURNAMENT_WITH_QT "Build the graphical mode" OFF)
option(BUILD_TESTING "Build the GoogleTest suite" OFF)

include(CTest)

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

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    add_executable(tournament_tests tests/TournamentTests.cpp)
    target_link_libraries(tournament_tests PRIVATE tournament_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(tournament_tests)

    if(TOURNAMENT_WITH_QT)
        add_executable(tournament_qt_tests tests/QtAppTests.cpp QtApp/QtApp.cpp)
        target_include_directories(tournament_qt_tests PRIVATE QtApp)
        target_link_libraries(tournament_qt_tests PRIVATE tournament_core Qt6::Widgets GTest::gtest)
        add_test(NAME QtAppTests COMMAND tournament_qt_tests)
        set_tests_properties(QtAppTests PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    endif()
endif()
