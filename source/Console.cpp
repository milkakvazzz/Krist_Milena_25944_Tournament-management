#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include "Tournament.hpp"

namespace {
bool readInput(std::string& input) {
    if (!std::getline(std::cin, input)) {
        return false;
    }

    const std::string whitespace = " \t\r\n\v\f";
    std::size_t start = input.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        input.clear();
    } else {
        std::size_t end = input.find_last_not_of(whitespace);
        input = input.substr(start, end - start + 1);
    }
    return true;
}

bool parsePositiveNumber(const std::string& input, int& number) {
    std::istringstream inputStream(input);
    if (!(inputStream >> number) || number < 1) {
        return false;
    }

    char extra;
    return !(inputStream >> extra);
}
}

int runConsole() {
    Tournament tournament;
    std::cout << "Enter \"help\" for instructions or \"q\" to quit: \n";

    while (true) {
        std::cout << "> ";
        std::string input;
        if (!readInput(input)) {
            break;
        }

        if (input.empty()) {
            continue;
        }

        if (input == "q") {
            break;
        }

        if (input == "help") {
            std::cout << "Instructions:\n"
                      << " \"add\" to add a player\n"
                      << " \"list\" to view all players\n"
                      << " \"match\" to add a match\n"
                      << " \"listmatch\" to view all matches\n"
                      << " \"schedule\" to create matches for all pairs\n"
                      << " \"result\" to record a match result\n"
                      << " \"standings\" to view the standings\n"
                      << " \"q\" to quit\n";
        } 
        
        else if (input == "add"){ 
            std::cout << "Enter player name: ";
            std::string playerName;
            if (!readInput(playerName)) {
                break;
            }
            tournament.addPlayer(playerName);
        }
        
        else if (input == "list") {
            tournament.listPlayers();
        }

        else if(input == "listmatch") {
            tournament.listMatch();
        }
        
        else if (input == "match") {
            if (!tournament.canAddMatch()) {
                continue;
            }

            std::cout << "Enter first player number: ";
            std::string playerNumberInput;
            if (!readInput(playerNumberInput)) {
                break;
            }

            int firstPlayerId;
            if (!parsePositiveNumber(playerNumberInput, firstPlayerId)) {
                std::cout << "Invalid input. Please enter a valid player number.\n";
                continue;
            }
            if (!tournament.canChooseOpponent(firstPlayerId)) {
                continue;
            }

            std::cout << "Enter second player number: ";
            if (!readInput(playerNumberInput)) {
                break;
            }

            int secondPlayerId;
            if (!parsePositiveNumber(playerNumberInput, secondPlayerId)) {
                std::cout << "Invalid input. Please enter a valid player number.\n";
                continue;
            }
            tournament.addMatch(firstPlayerId, secondPlayerId);
        }

        else if (input == "schedule") {
            tournament.generateSchedule();
        }

        else if (input == "result") {
            if (!tournament.canRecordResult()) {
                continue;
            }

            std::cout << "Enter match number: ";
            std::string matchIdInput;
            if (!readInput(matchIdInput)) {
                break;
            }

            int matchId;
            if (!parsePositiveNumber(matchIdInput, matchId)) {
                std::cout << "Invalid match number.\n";
                continue;
            }
            if (!tournament.canRecordResult(matchId)) {
                continue;
            }

            std::cout << "Enter result (1 - first player wins, 2 - second player wins, 3 - draw): ";
            std::string resultInput;
            if (!readInput(resultInput)) {
                break;
            }

            if (resultInput == "1") {
                tournament.recordResult(matchId, MatchResult::FirstPlayerWin);
            } else if (resultInput == "2") {
                tournament.recordResult(matchId, MatchResult::SecondPlayerWin);
            } else if (resultInput == "3") {
                tournament.recordResult(matchId, MatchResult::Draw);
            } else {
                std::cout << "Invalid result. Enter 1, 2 or 3.\n";
            }
        }

        else if (input == "standings") {
            if (tournament.getPlayedMatchCount() == 0) {
                ThreePointRules rules;
                tournament.listStandings(rules, std::cout);
                continue;
            }

            std::cout << "Choose rules (1 - 3/1/0, 2 - 2/1/0): ";
            std::string rulesInput;
            if (!readInput(rulesInput)) {
                break;
            }

            if (rulesInput == "1") {
                ThreePointRules rules;
                tournament.listStandings(rules, std::cout);
            } else if (rulesInput == "2") {
                TwoPointRules rules;
                tournament.listStandings(rules, std::cout);
            } else {
                std::cout << "Invalid choice. Enter 1 or 2.\n";
            }
        }
        else {
            std::cout << "Invalid command. Please try again." << "\n";
        } 
    }
    return 0;
}
