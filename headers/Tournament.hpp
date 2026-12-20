#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>
#include "Player.hpp"
#include "Match.hpp"
#include "ScoringRules.hpp"

class Tournament{
private:
    std::vector<Player> players;
    int playerIdCounter;
    std::vector<Match> matches;
    int matchIdCounter;

    bool isMatchScheduled(int firstPlayerId, int secondPlayerId) const;
    std::size_t getPossibleMatchCount() const;
    std::size_t findMatchForResult(int matchId) const;
    void createMatch(int firstPlayerId, int secondPlayerId);
    std::string getPlayerLabel(int playerId) const;

public:
    Tournament();
    void addPlayer(const std::string& playerName);
    const std::vector<Player>& getPlayers() const;
    const std::vector<Match>& getMatches() const;
    void listPlayers() const;
    void listMatch(std::ostream& out) const;
    void addMatch(int firstPlayerId, int secondPlayerId);
    void generateSchedule();
    void recordResult(int matchId, MatchResult result);
    bool editResult(int matchId, MatchResult newResult);
    int calculatePoints(int playerId, const ScoringRules& rules) const;
    void listStandings(const ScoringRules& rules, std::ostream& out) const;
    bool saveResults(const std::string& filename, const ScoringRules& rules) const;
    bool isPlayerRegistered(int playerId) const;
    bool canAddMatch() const;
    bool canChooseOpponent(int playerId) const;
    bool canRecordResult() const;
    bool canRecordResult(int matchId) const;
    std::size_t getMatchCount() const;
    std::size_t getPlayedMatchCount() const;
};
