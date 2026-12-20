#include <gtest/gtest.h>

#include "QtApp.hpp"
#include "Tournament.hpp"
#include <QApplication>
#include <QComboBox>
#include <QFile>
#include <QFileDialog>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTimer>
#include <QWidget>

// Тестовый стенд перед каждым тестом создает новый турнир и настраиваетокно
// Чтобы перед каждым тестом можно было нажимать кнопки в окне.
class TournamentWindowTest : public ::testing::Test {
protected:
    Tournament tournament;
    QWidget window;
    QLineEdit* nameInput = nullptr;
    QListWidget* playerList = nullptr;
    QListWidget* matchesList = nullptr;
    QLabel* status = nullptr;

    QPushButton* button(const char* name) {
        auto* result = window.findChild<QPushButton*>(QString::fromLatin1(name));
        EXPECT_NE(result, nullptr);
        return result;
    }

    void SetUp() override {
        setupTournamentWindow(window, tournament);
        window.show();
        nameInput = window.findChild<QLineEdit*>("playerNameInput");
        playerList = window.findChild<QListWidget*>("playerList");
        matchesList = window.findChild<QListWidget*>("matchesList");
        status = window.findChild<QLabel*>("matchStatus");
        ASSERT_NE(nameInput, nullptr);
        ASSERT_NE(playerList, nullptr);
        ASSERT_NE(matchesList, nullptr);
        ASSERT_NE(status, nullptr);
    }

    void addPlayer(const QString& name) {
        auto* add = button("addPlayerButton");
        ASSERT_NE(add, nullptr);
        nameInput->setText(name);
        add->click();
    }

    void openMatches() {
        auto* setup = button("setupMatchesButton");
        ASSERT_NE(setup, nullptr);
        setup->click();
        ASSERT_TRUE(matchesList->isVisible());
    }

    void chooseResult(QPushButton& record, bool accept, int resultIndex = -1) {
        QTimer timer;
        timer.setSingleShot(true);
        bool dialogOpened = false;
        QObject::connect(&timer, &QTimer::timeout, &window, [&] {
            auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if (!dialog) {
                ADD_FAILURE() << "Expected the result dialog";
                if (auto* other = qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                    other->reject();
                }
                return;
            }
            dialogOpened = true;
            if (accept) {
                if (resultIndex >= 0) {
                    dialog->setTextValue(dialog->comboBoxItems().value(resultIndex));
                }
                dialog->accept();
            } else {
                dialog->reject();
            }
        });
        timer.start(0);
        record.click();
        EXPECT_TRUE(dialogOpened);
    }

    QString openStandings(QPushButton& standings, int ruleIndex) {
        QTimer selectRule;
        QTimer closeStandings;
        selectRule.setSingleShot(true);
        closeStandings.setSingleShot(true);
        QString result;
        QObject::connect(&closeStandings, &QTimer::timeout, &window, [&] {
            auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if (dialog) {
                result = dialog->text();
                dialog->accept();
            } else if (auto* other = qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                other->reject();
            }
        });
        QObject::connect(&selectRule, &QTimer::timeout, &window, [&] {
            auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if (!dialog) {
                ADD_FAILURE() << "Expected the scoring rule dialog";
                if (auto* other = qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                    other->reject();
                }
                return;
            }
            dialog->setTextValue(dialog->comboBoxItems().value(ruleIndex));
            closeStandings.start(0);
            dialog->accept();
        });
        selectRule.start(0);
        standings.click();
        EXPECT_FALSE(result.isEmpty());
        return result;
    }
};

TEST_F(TournamentWindowTest, RecordResultIsDisabledWithOnePlayer) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_EQ(tournament.getPlayers().size(), 1);
    ASSERT_NO_FATAL_FAILURE(openMatches());

    const auto* recordResult = button("recordResultButton");
    ASSERT_NE(recordResult, nullptr);
    ASSERT_TRUE(recordResult->isVisible());
    EXPECT_FALSE(recordResult->isEnabled());
}

TEST_F(TournamentWindowTest, EnterAddsTrimmedNameAndIgnoresBlankInput) {
    auto pressEnter = [&] {
        QKeyEvent event(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
        QApplication::sendEvent(nameInput, &event);
    };

    nameInput->setText(QStringLiteral("   "));
    pressEnter();
    EXPECT_EQ(playerList->count(), 0);

    nameInput->setText(QStringLiteral("  Anna  "));
    pressEnter();
    ASSERT_EQ(playerList->count(), 1);
    EXPECT_EQ(playerList->item(0)->text(), QStringLiteral("1 Anna"));
    EXPECT_TRUE(nameInput->text().isEmpty());

    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* back = button("backToPlayersButton");
    ASSERT_NE(back, nullptr);
    back->click();
    EXPECT_TRUE(playerList->isVisible());
    EXPECT_EQ(playerList->count(), 1);
}

TEST_F(TournamentWindowTest, ManualMatchRejectsSamePlayerAndReversedDuplicate) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* first = window.findChild<QComboBox*>("firstPlayerBox");
    auto* second = window.findChild<QComboBox*>("secondPlayerBox");
    auto* add = button("addMatchButton");
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(add, nullptr);
    ASSERT_EQ(first->count(), 2);
    ASSERT_EQ(second->count(), 2);

    second->setCurrentIndex(0);
    add->click();
    EXPECT_EQ(matchesList->count(), 0);
    EXPECT_EQ(status->text(), QStringLiteral("Choose two different players."));

    second->setCurrentIndex(1);
    add->click();
    ASSERT_EQ(matchesList->count(), 1);
    EXPECT_TRUE(matchesList->item(0)->text().contains(QStringLiteral("1 Anna vs 2 Max")));

    first->setCurrentIndex(1);
    second->setCurrentIndex(0);
    add->click();
    EXPECT_EQ(matchesList->count(), 1);
    EXPECT_EQ(status->text(), QStringLiteral("These players already have a match."));
}

TEST_F(TournamentWindowTest, AutoScheduleShowsThreePairsWithoutDuplicates) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Alex")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* schedule = button("autoScheduleButton");
    ASSERT_NE(schedule, nullptr);

    schedule->click();
    EXPECT_EQ(matchesList->count(), 3);
    schedule->click();
    EXPECT_EQ(matchesList->count(), 3);
    EXPECT_EQ(status->text(), QStringLiteral("All pairs already have matches."));
}

TEST_F(TournamentWindowTest, RecordResultAsksForSelectionAndHandlesCancelAndSave) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* record = button("recordResultButton");
    auto* schedule = button("autoScheduleButton");
    ASSERT_NE(record, nullptr);
    ASSERT_NE(schedule, nullptr);
    ASSERT_TRUE(record->isEnabled());

    record->click();
    EXPECT_EQ(status->text(), QStringLiteral("Select a match first."));
    schedule->click();
    ASSERT_EQ(matchesList->count(), 1);
    matchesList->setCurrentRow(0);

    chooseResult(*record, false);
    ASSERT_EQ(matchesList->count(), 1);
    EXPECT_TRUE(matchesList->item(0)->text().contains(QStringLiteral("Not played")));

    chooseResult(*record, true);
    ASSERT_EQ(matchesList->count(), 1);
    EXPECT_TRUE(matchesList->item(0)->text().contains(QStringLiteral("1 Anna won")));

    matchesList->setCurrentRow(0);
    record->click();
    EXPECT_EQ(status->text(), QStringLiteral("This match already has a result."));
}

TEST_F(TournamentWindowTest, StandingsDisplaysPointsForBothScoringRules) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* schedule = button("autoScheduleButton");
    auto* standings = button("standingsButton");
    ASSERT_NE(schedule, nullptr);
    ASSERT_NE(standings, nullptr);

    const QString initialTable = openStandings(*standings, 0);
    EXPECT_TRUE(initialTable.contains(QStringLiteral("The tournament has not started yet.")));

    schedule->click();
    ASSERT_EQ(tournament.getMatchCount(), 1);
    tournament.recordResult(1, MatchResult::FirstPlayerWin);

    const QString threePointTable = openStandings(*standings, 0);
    const QString twoPointTable = openStandings(*standings, 1);
    EXPECT_TRUE(threePointTable.contains(QStringLiteral("player1 Anna - 3 points\nplayer2 Max - 0 points")));
    EXPECT_TRUE(threePointTable.contains(QStringLiteral("Tournament winner: player1 Anna | Points: 3")));
    EXPECT_TRUE(twoPointTable.contains(QStringLiteral("player1 Anna - 2 points\nplayer2 Max - 0 points")));
    EXPECT_TRUE(twoPointTable.contains(QStringLiteral("Tournament winner: player1 Anna | Points: 2")));
}

TEST_F(TournamentWindowTest, EditResultChangesPlayedMatchOnly) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* schedule = button("autoScheduleButton");
    auto* record = button("recordResultButton");
    auto* edit = button("editResultButton");
    ASSERT_NE(schedule, nullptr);
    ASSERT_NE(record, nullptr);
    ASSERT_NE(edit, nullptr);

    schedule->click();
    matchesList->setCurrentRow(0);
    edit->click();
    EXPECT_EQ(status->text(), QStringLiteral("This match has not been played yet."));

    chooseResult(*record, true);
    matchesList->setCurrentRow(0);
    chooseResult(*edit, false);
    EXPECT_EQ(tournament.getMatches().front().getResult(), MatchResult::FirstPlayerWin);

    chooseResult(*edit, true, 1);
    EXPECT_EQ(tournament.getMatches().front().getResult(), MatchResult::SecondPlayerWin);
    EXPECT_TRUE(matchesList->item(0)->text().contains(QStringLiteral("2 Max won")));
    EXPECT_EQ(status->text(), QStringLiteral("Result updated."));
}

TEST_F(TournamentWindowTest, SaveResultsCreatesTextReport) {
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Anna")));
    ASSERT_NO_FATAL_FAILURE(addPlayer(QStringLiteral("Max")));
    ASSERT_NO_FATAL_FAILURE(openMatches());
    auto* schedule = button("autoScheduleButton");
    auto* save = button("saveResultsButton");
    ASSERT_NE(schedule, nullptr);
    ASSERT_NE(save, nullptr);
    schedule->click();
    tournament.recordResult(1, MatchResult::FirstPlayerWin);

    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    const QString filename = directory.filePath(QStringLiteral("results.txt"));
    QTimer selectRules;
    QTimer selectFile;
    selectRules.setSingleShot(true);
    selectFile.setSingleShot(true);
    QObject::connect(&selectFile, &QTimer::timeout, &window, [&] {
        auto* dialog = qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
        if (dialog) {
            dialog->setDirectory(directory.path());
            dialog->selectFile(filename);
            static_cast<QDialog*>(dialog)->accept();
        } else {
            ADD_FAILURE() << "Expected the file dialog";
            if (auto* other = qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                other->reject();
            }
        }
    });
    QObject::connect(&selectRules, &QTimer::timeout, &window, [&] {
        auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if (dialog) {
            dialog->setTextValue(dialog->comboBoxItems().value(1));
            selectFile.start(0);
            dialog->accept();
        } else {
            ADD_FAILURE() << "Expected the scoring rule dialog";
            if (auto* other = qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                other->reject();
            }
        }
    });
    selectRules.start(0);
    save->click();

    QFile report(filename);
    ASSERT_TRUE(report.open(QIODevice::ReadOnly));
    const QByteArray text = report.readAll();
    EXPECT_TRUE(text.contains("Win: 2 | Draw: 1 | Loss: 0"));
    EXPECT_TRUE(text.contains("Tournament winner: player1 Anna | Points: 2"));
    EXPECT_EQ(status->text(), QStringLiteral("Results saved."));
}

int main(int argc, char* argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);
    return RUN_ALL_TESTS();
}
