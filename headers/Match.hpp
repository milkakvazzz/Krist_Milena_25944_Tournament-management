#pragma once

enum class MatchResult {
    NotPlayed,
    FirstPlayerWin,
    SecondPlayerWin,
    Draw
};

class Match{
private:
    int matchId;
    int firstPlayerId;
    int secondPlayerId;
    MatchResult result;

public:
    Match(int id, int firstId, int secondId);
    int getMatchId() const;
    int getFirstPlayerId() const;
    int getSecondPlayerId() const;
    MatchResult getResult() const;
    void setResult(MatchResult newResult);
};
