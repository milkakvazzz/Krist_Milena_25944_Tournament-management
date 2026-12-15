#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include "Match.hpp"
#include "Tournament.hpp"

TEST(TournamentTests, RejectsWhitespaceOnlyName) {
    Tournament tournament;

    tournament.addPlayer("   ");

    EXPECT_TRUE(tournament.getPlayers().empty());
}

TEST(MatchTests, StartsNotPlayedAndStoresDraw) {
    Match match(1, 1, 2);
    EXPECT_EQ(match.getResult(), MatchResult::NotPlayed);

    match.setResult(MatchResult::Draw);
    EXPECT_EQ(match.getResult(), MatchResult::Draw);
}

TEST(TournamentTests, ScheduleAddsOnlyMissingPairs) {
    Tournament tournament;
    tournament.addPlayer("Max");
    tournament.addPlayer("Alex");
    tournament.addPlayer("Anna");
    tournament.addMatch(2, 1);
    ASSERT_EQ(tournament.getMatchCount(), 1);

    tournament.generateSchedule();
    EXPECT_EQ(tournament.getMatchCount(), 3);

    tournament.generateSchedule();
    EXPECT_EQ(tournament.getMatchCount(), 3);
}


TEST(TournamentTests, RecordedMatchCannotBeSelectedAgain) {
    Tournament tournament;
    tournament.addPlayer("Max");
    tournament.addPlayer("Alex");
    tournament.addPlayer("Anna");
    tournament.addMatch(1, 2);
    tournament.addMatch(1, 3);

    ASSERT_TRUE(tournament.canRecordResult(1));
    tournament.recordResult(1, MatchResult::Draw);

    EXPECT_EQ(tournament.getPlayedMatchCount(), 1);
    EXPECT_FALSE(tournament.canRecordResult(1));
    EXPECT_TRUE(tournament.canRecordResult(2));
}

TEST(TournamentTests, SameResultsScoreDifferentlyUnderBothRules) {
    Tournament tournament;
    tournament.addPlayer("Max");
    tournament.addPlayer("Alex");
    tournament.addPlayer("Anna");
    tournament.addMatch(1, 2);
    tournament.addMatch(1, 3);
    tournament.addMatch(3, 2);

    tournament.recordResult(1, MatchResult::Draw);
    tournament.recordResult(2, MatchResult::FirstPlayerWin);
    tournament.recordResult(3, MatchResult::SecondPlayerWin);
    ASSERT_EQ(tournament.getPlayedMatchCount(), 3);

    ThreePointRules threePointRules;
    TwoPointRules twoPointRules;

    EXPECT_EQ(tournament.calculatePoints(1, threePointRules), 4);
    EXPECT_EQ(tournament.calculatePoints(2, threePointRules), 4);
    EXPECT_EQ(tournament.calculatePoints(3, threePointRules), 0);

    EXPECT_EQ(tournament.calculatePoints(1, twoPointRules), 3);
    EXPECT_EQ(tournament.calculatePoints(2, twoPointRules), 3);
    EXPECT_EQ(tournament.calculatePoints(3, twoPointRules), 0);
}

TEST(TournamentTests, CannotScheduleWithOnlyOnePlayer) {
    Tournament tournament;
    tournament.addPlayer("Max");

    EXPECT_FALSE(tournament.canAddMatch());
    tournament.generateSchedule();
    EXPECT_EQ(tournament.getMatchCount(), 0);
}

TEST(TournamentTests, CannotAddMatchAgainstSamePlayer) {
    Tournament tournament;
    tournament.addPlayer("Anna");
    ASSERT_EQ(tournament.getPlayers().size(), 1);
    tournament.addMatch(1, 1);

    EXPECT_EQ(tournament.getMatchCount(), 0);
}

TEST(TournamentTests, CannotAddMatchWithUnregisteredPlayer) {
    Tournament tournament;
    tournament.addPlayer("Anna");
    ASSERT_TRUE(tournament.isPlayerRegistered(1));
    ASSERT_FALSE(tournament.isPlayerRegistered(-1));

    tournament.addMatch(1, -1);

    EXPECT_EQ(tournament.getMatchCount(), 0);
}

TEST(TournamentTests, CannotAddSamePairInReverseOrder) {
    Tournament tournament;
    tournament.addPlayer("Anna");
    tournament.addPlayer("Max");

    tournament.addMatch(1, 2);
    ASSERT_EQ(tournament.getMatchCount(), 1);

    tournament.addMatch(2, 1);

    EXPECT_EQ(tournament.getMatchCount(), 1);
}

TEST(TournamentTests, CannotRecordResultForUnknownMatch) {
    Tournament tournament;
    tournament.addPlayer("Anna");
    tournament.addPlayer("Max");
    tournament.addMatch(1, 2);
    ASSERT_EQ(tournament.getMatchCount(), 1);

    tournament.recordResult(-1, MatchResult::FirstPlayerWin);

    ASSERT_EQ(tournament.getMatchCount(), 1);
    EXPECT_EQ(tournament.getMatches().front().getResult(), MatchResult::NotPlayed);
}

TEST(TournamentTests, StandingsShowSharedFirstPlaceAfterAllMatches) {
    Tournament tournament;
    tournament.addPlayer("Anna");
    tournament.addPlayer("Max");
    tournament.addPlayer("Alex");
    ASSERT_EQ(tournament.getPlayers().size(), 3);

    tournament.addMatch(2, 3);
    tournament.addMatch(2, 1);
    tournament.addMatch(3, 1);
    ASSERT_EQ(tournament.getMatchCount(), 3);
    tournament.recordResult(1, MatchResult::Draw);
    tournament.recordResult(2, MatchResult::FirstPlayerWin);
    tournament.recordResult(3, MatchResult::FirstPlayerWin);

    const ThreePointRules rules;
    std::ostringstream printed;
    tournament.listStandings(rules, printed);

    const std::string standings = printed.str();
    EXPECT_NE(standings.find("player2 Max - 4 points\n"
                             "player3 Alex - 4 points\n"
                             "player1 Anna - 0 points"), std::string::npos);
    EXPECT_NE(standings.find("Shared first place: player2 Max, player3 Alex | Points: 4"),
              std::string::npos);
}
