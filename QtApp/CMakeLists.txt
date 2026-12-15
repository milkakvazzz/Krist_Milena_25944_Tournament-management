cmake_minimum_required(VERSION 3.16)
project(TournamentQtDemo LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(tournament_qt_demo MACOSX_BUNDLE
    main.cpp
    QtApp.cpp
    ../source/Player.cpp
    ../source/Match.cpp
    ../source/Tournament.cpp
    ../source/ScoringRules.cpp
)
target_include_directories(tournament_qt_demo PRIVATE ../headers)
target_compile_features(tournament_qt_demo PRIVATE cxx_std_17)
target_link_libraries(tournament_qt_demo PRIVATE Qt6::Widgets)
