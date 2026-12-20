#include <cstddef>
#include <filesystem>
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
                      << " \"editresult\" to edit a recorded result\n"
                      << " \"standings\" to view the standings\n"
                      << " \"save\" to save a text report\n"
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
            tournament.listMatch(std::cout);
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

        else if (input == "result" || input == "editresult") {
            const bool editing = input == "editresult";
            if (editing && tournament.getPlayedMatchCount() == 0) {
                std::cout << "No recorded results to edit.\n";
                continue;
            }
            if (!editing && !tournament.canRecordResult()) {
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
            if (!editing && !tournament.canRecordResult(matchId)) {
                continue;
            }

            std::cout << "Enter result (1 - first player wins, 2 - second player wins, 3 - draw): ";
            std::string resultInput;
            if (!readInput(resultInput)) {
                break;
            }

            MatchResult result;
            if (resultInput == "1") {
                result = MatchResult::FirstPlayerWin;
            } else if (resultInput == "2") {
                result = MatchResult::SecondPlayerWin;
            } else if (resultInput == "3") {
                result = MatchResult::Draw;
            } else {
                std::cout << "Invalid result. Enter 1, 2 or 3.\n";
                continue;
            }

            if (editing) {
                if (tournament.editResult(matchId, result)) {
                    std::cout << "Result updated for match #" << matchId << ".\n";
                } else {
                    std::cout << "Only played matches can be edited. Check the match number.\n";
                }
            } else {
                tournament.recordResult(matchId, result);
            }
        }

        else if (input == "standings" || input == "save") {
            const bool saving = input == "save";
            if (saving && tournament.getPlayers().empty()) {
                std::cout << "No players registered yet.\n";
                continue;
            }
            if (!saving && tournament.getPlayedMatchCount() == 0) {
                ThreePointRules rules;
                tournament.listStandings(rules, std::cout);
                continue;
            }

            std::cout << "Choose rules (1 - 3/1/0, 2 - 2/1/0): ";
            std::string rulesInput;
            if (!readInput(rulesInput)) {
                break;
            }

            if (rulesInput != "1" && rulesInput != "2") {
                std::cout << "Invalid choice. Enter 1 or 2.\n";
                continue;
            }

            ThreePointRules threePointRules;
            TwoPointRules twoPointRules;
            const ScoringRules& rules = rulesInput == "1"
                ? static_cast<const ScoringRules&>(threePointRules) : twoPointRules;

            if (!saving) {
                tournament.listStandings(rules, std::cout);
                continue;
            }

            std::cout << "Enter filename (Enter for tournament_results.txt): ";
            std::string filename;
            if (!readInput(filename)) {
                break;
            }
            if (filename.empty()) {
                filename = "tournament_results.txt";
            } else if (std::filesystem::u8path(filename).extension().empty()) {
                filename += ".txt";
            }

            std::error_code error;
            if (std::filesystem::exists(std::filesystem::u8path(filename), error)) {
                std::cout << "File already exists. Overwrite? (y/n): ";
                std::string answer;
                if (!readInput(answer)) {
                    break;
                }
                if (answer != "y" && answer != "Y") {
                    continue;
                }
            }
            if (!error && tournament.saveResults(filename, rules)) {
                std::cout << "Results saved to " << filename << ".\n";
            } else {
                std::cout << "Could not save results. Check the file path.\n";
            }
        }
        else {
            std::cout << "Invalid command. Please try again." << "\n";
        } 
    }
    return 0;
}
