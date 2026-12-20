#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <utility>
#include "Tournament.hpp"

static std::string formatPlayerLabel(int playerId, const std::string& playerName) {
    return "player" + std::to_string(playerId) + " " + playerName;
}


Tournament::Tournament() : players(), playerIdCounter(1), matches(), matchIdCounter(1) {}

void Tournament::addPlayer(const std::string& playerName) {
    if (playerName.find_first_not_of(" \t") == std::string::npos) {
        std::cout << "Name cannot be empty.\n";
        return;
    }
    Player player(playerName, playerIdCounter);
    players.push_back(player);
    ++playerIdCounter;
    std::cout << formatPlayerLabel(player.getId(), player.getName()) << " added.\n";
}
const std::vector<Player>& Tournament::getPlayers() const {
    return players;
}

const std::vector<Match>& Tournament::getMatches() const {
    return matches;
}

void Tournament::listPlayers() const {
    if (players.empty()) {
        std::cout << "No players registered yet.\n";
    } else {
        std::cout << "Player list: \n";
        for (const Player& p : players) {
            std::cout << formatPlayerLabel(p.getId(), p.getName()) << "\n";
        }
    }
}

void Tournament::listMatch(std::ostream& out) const {
    if (matches.empty()) {
        out << "No matches yet.\n";
        return;
    } 
    else {
        out << "Match list: \n";
        for (const Match& m : matches) {
            std::string firstPlayer = getPlayerLabel(m.getFirstPlayerId());
            std::string secondPlayer = getPlayerLabel(m.getSecondPlayerId());

            out << "Match #" << m.getMatchId()
                      << ": " << firstPlayer << " VS " << secondPlayer << " - ";

            if (m.getResult() == MatchResult::FirstPlayerWin) {
                out << firstPlayer << " won\n";
            } else if (m.getResult() == MatchResult::SecondPlayerWin) {
                out << secondPlayer << " won\n";
            } else if (m.getResult() == MatchResult::Draw) {
                out << "draw\n";
            } else {
                out << "not played\n";
            }
        }
    }
}

std::string Tournament::getPlayerLabel(int playerId) const {
    for (const Player& p : players) {
        if (p.getId() == playerId) {
            return formatPlayerLabel(p.getId(), p.getName());
        }
    }
    return "Unknown player";
}

void Tournament::addMatch(int firstPlayerId, int secondPlayerId) {
    if (firstPlayerId == secondPlayerId) {
        std::cout << "A player cannot play against themselves.\n";
        return;
    }
    if (!isPlayerRegistered(firstPlayerId) || !isPlayerRegistered(secondPlayerId)) {
        std::cout << "One or both players are not registered.\n";
        return;
    }
    if (isMatchScheduled(firstPlayerId, secondPlayerId)) {
        std::cout << "These players already have a match.\n";
        return;
    }

    createMatch(firstPlayerId, secondPlayerId);
    std::cout << "Match #" << matches.back().getMatchId() << " added.\n";
}

bool Tournament::isMatchScheduled(int firstPlayerId, int secondPlayerId) const {
    for (const Match& m : matches) {
        if ((m.getFirstPlayerId() == firstPlayerId && m.getSecondPlayerId() == secondPlayerId) ||
            (m.getFirstPlayerId() == secondPlayerId && m.getSecondPlayerId() == firstPlayerId)) {
            return true;
        }
    }
    return false;
}

std::size_t Tournament::getPossibleMatchCount() const {
    std::size_t playerCount = players.size();
    if (playerCount < 2) {
        return 0;
    }

    // Each pair of players must play one match.
    return playerCount * (playerCount - 1) / 2;
}

bool Tournament::canAddMatch() const {
    if (players.size() < 2) {
        std::cout << "At least two players are needed to add a match.\n";
        return false;
    }
    if (matches.size() == getPossibleMatchCount()) {
        std::cout << "All pairs already have matches.\n";
        return false;
    }
    return true;
}

bool Tournament::canChooseOpponent(int playerId) const {
    if (!isPlayerRegistered(playerId)) {
        std::cout << "Player is not registered.\n";
        return false;
    }

    for (const Player& p : players) {
        if (p.getId() != playerId && !isMatchScheduled(playerId, p.getId())) {
            return true;
        }
    }
    std::cout << "This player already has a match against every opponent.\n";
    return false;
}

void Tournament::createMatch(int firstPlayerId, int secondPlayerId) {
    Match match(matchIdCounter, firstPlayerId, secondPlayerId);
    matches.push_back(match);
    ++matchIdCounter;
}

void Tournament::generateSchedule() {
    if (players.size() < 2) {
        std::cout << "At least two players are needed to create a schedule.\n";
        return;
    }

    std::size_t previousMatchCount = matches.size();

    for (std::size_t i = 0; i < players.size(); ++i) {
        for (std::size_t j = i + 1; j < players.size(); ++j) {
            int firstPlayerId = players[i].getId();
            int secondPlayerId = players[j].getId();

            if (!isMatchScheduled(firstPlayerId, secondPlayerId)) {
                createMatch(firstPlayerId, secondPlayerId);
            }
        }
    }

    if (matches.size() == previousMatchCount) {
        std::cout << "All pairs already have matches.\n";
    } else {
        std::cout << "Matches added: " << matches.size() - previousMatchCount << "\n";
    }
}

std::size_t Tournament::getMatchCount() const {
    return matches.size();
}

std::size_t Tournament::getPlayedMatchCount() const {
    std::size_t playedMatches = 0;
    for (const Match& m : matches) {
        if (m.getResult() != MatchResult::NotPlayed) {
            ++playedMatches;
        }
    }
    return playedMatches;
}

bool Tournament::canRecordResult() const {
    if (matches.empty()) {
        std::cout << "No matches yet. Use match or schedule first.\n";
        return false;
    }
    if (getPlayedMatchCount() == matches.size()) {
        std::cout << "All scheduled matches already have results.\n";
        return false;
    }
    return true;
}

std::size_t Tournament::findMatchForResult(int matchId) const {
    for (std::size_t i = 0; i < matches.size(); ++i) {
        if (matches[i].getMatchId() == matchId) {
            if (matches[i].getResult() != MatchResult::NotPlayed) {
                std::cout << "This match already has a result.\n";
                return matches.size();
            }
            return i;
        }
    }
    std::cout << "Match not found.\n";
    return matches.size();
}

bool Tournament::canRecordResult(int matchId) const {
    return findMatchForResult(matchId) != matches.size();
}

void Tournament::recordResult(int matchId, MatchResult result) {
    if (result == MatchResult::NotPlayed) {
        std::cout << "Choose a win or a draw to record a result.\n";
        return;
    }

    std::size_t matchIndex = findMatchForResult(matchId);
    if (matchIndex == matches.size()) {
        return;
    }

    matches[matchIndex].setResult(result);
    std::cout << "Result saved for match #" << matchId << ".\n";
}

bool Tournament::editResult(int matchId, MatchResult newResult) {
    if (newResult != MatchResult::FirstPlayerWin &&
        newResult != MatchResult::SecondPlayerWin &&
        newResult != MatchResult::Draw) {
        return false;
    }

    for (Match& m : matches) {
        if (m.getMatchId() == matchId && m.getResult() != MatchResult::NotPlayed) {
            m.setResult(newResult);
            return true;
        }
    }
    return false;
}

int Tournament::calculatePoints(int playerId, const ScoringRules& rules) const {
    int points = 0;

    for (const Match& m : matches) {
        MatchResult result = m.getResult();
        bool isFirstPlayer = m.getFirstPlayerId() == playerId;
        bool isSecondPlayer = m.getSecondPlayerId() == playerId;

        if (result == MatchResult::NotPlayed || (!isFirstPlayer && !isSecondPlayer)) {
            continue;
        }

        if (result == MatchResult::Draw) {
            points += rules.pointsForDraw();
        } else if ((isFirstPlayer && result == MatchResult::FirstPlayerWin) ||
                   (isSecondPlayer && result == MatchResult::SecondPlayerWin)) {
            points += rules.pointsForWin();
        } else {
            points += rules.pointsForLoss();
        }
    }
    return points;
}

void Tournament::listStandings(const ScoringRules& rules, std::ostream& out) const {
    if (players.empty()) {
        out << "No players registered yet.\n";
        return;
    }

    struct Standing {
        std::string name;
        int playerId;
        int points;
    };

    std::vector<Standing> standings;
    for (const Player& p : players) {
        standings.push_back({p.getName(), p.getId(), calculatePoints(p.getId(), rules)});
    }

    // Swap neighboring entries only if they are out of order.
    for (std::size_t i = standings.size(); i > 1; --i) {
        for (std::size_t j = 1; j < i; ++j) {
            if (standings[j - 1].points < standings[j].points) {
                std::swap(standings[j - 1], standings[j]);
            }
        }
    }

    out << "Standings:\n";
    for (const Standing& s : standings) {
        out << formatPlayerLabel(s.playerId, s.name) << " - " << s.points << " points\n";
    }

    std::size_t playedMatches = getPlayedMatchCount();
    if (playedMatches == 0) {
        out << "The tournament has not started yet.\n";
        return;
    }

    std::size_t totalMatches = getPossibleMatchCount();
    int topPoints = standings.front().points;
    std::size_t leaderCount = 0;

    while (leaderCount < standings.size() && standings[leaderCount].points == topPoints) {
        ++leaderCount;
    }

    if (playedMatches < totalMatches) {
        out << "Tournament in progress. ";
        if (leaderCount == 1) {
            out << "Current leader: ";
        } else {
            out << "Current leaders: ";
        }
    } else if (leaderCount == 1) {
        out << "Tournament winner: ";
    } else {
        out << "Shared first place: ";
    }

    for (std::size_t i = 0; i < leaderCount; ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << formatPlayerLabel(standings[i].playerId, standings[i].name);
    }
    out << " | Points: " << topPoints << "\n";
}

bool Tournament::saveResults(const std::string& filename, const ScoringRules& rules) const {
    if (players.empty()) {
        return false;
    }

    std::ofstream file(std::filesystem::u8path(filename));
    if (!file.is_open()) {
        return false;
    }

    file << "TOURNAMENT RESULTS\n\n";
    file << "Scoring rules:\n"
         << "Win: " << rules.pointsForWin()
         << " | Draw: " << rules.pointsForDraw()
         << " | Loss: " << rules.pointsForLoss() << "\n\n";
    file << "Played matches: " << getPlayedMatchCount()
         << "/" << getPossibleMatchCount() << "\n\n";

    listMatch(file);
    file << "\n";
    listStandings(rules, file);

    file.close();
    return static_cast<bool>(file);
}

bool Tournament::isPlayerRegistered(int playerId) const {
    for (const Player& p : players) {
        if (p.getId() == playerId) {
            return true;
        }
    }
    return false;
}
