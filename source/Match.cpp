#include "Match.hpp"

Match::Match(int id, int firstId, int secondId)
    : matchId(id), firstPlayerId(firstId), secondPlayerId(secondId), result(MatchResult::NotPlayed) {}

int Match::getMatchId() const {
    return matchId;
}

int Match::getFirstPlayerId() const {
    return firstPlayerId;
}

int Match::getSecondPlayerId() const {
    return secondPlayerId;
}

MatchResult Match::getResult() const {
    return result;
}

void Match::setResult(MatchResult newResult) {
    result = newResult;
}
