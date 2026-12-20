#include "QtApp.hpp"
#include "Tournament.hpp"

#include <QApplication> // для создания приложения
#include <QLabel> // для заголовка списка
#include <QLineEdit> // для ввода имени игрока
#include <QPushButton> //для создания кнопки
#include <QString> // для работы со строками
#include <QVBoxLayout> // для вертикального расположения виджетов
#include <QHBoxLayout> // для горизонтального расположения виджетов
#include <QWidget> // для создания окна приложения
#include <QListWidget> // для создания списка
#include <QFont> // для работы со шрифтами
#include <QStackedWidget> // для создания переключаемых страниц
#include <QComboBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <sstream>

void setupTournamentWindow(QWidget& window, Tournament& tournament) {
    window.setWindowTitle(QStringLiteral("Tournament Manager"));
    window.resize(600, 400);

    auto* windowLayout = new QVBoxLayout(&window);
    auto* pages = new QStackedWidget;
    windowLayout->addWidget(pages);

    auto* playersPage = new QWidget;
    auto* addPlayerLayout = new QVBoxLayout(playersPage);
    pages->addWidget(playersPage);

    auto* playerList = new QListWidget;
    playerList->setObjectName(QStringLiteral("playerList"));
    QFont font = playerList->font();
    font.setPointSize(16);
    playerList->setFont(font);
    auto* playerListTitle = new QLabel(QStringLiteral("Player List"));
    QFont titleFont = playerListTitle->font();
    titleFont.setPointSize(20);
    playerListTitle->setFont(titleFont);
    addPlayerLayout->addWidget(playerListTitle);
    addPlayerLayout->addWidget(playerList);

    auto* playerNameInput = new QLineEdit;
    playerNameInput->setObjectName(QStringLiteral("playerNameInput"));
    playerNameInput->setPlaceholderText(QStringLiteral("Enter name"));
    auto* addPlayerButton = new QPushButton(QStringLiteral("Add Player"));
    addPlayerButton->setObjectName(QStringLiteral("addPlayerButton"));

    auto* playerInputRow = new QHBoxLayout;
    playerInputRow->addWidget(playerNameInput, 1);
    playerInputRow->addWidget(addPlayerButton);
    addPlayerLayout->addLayout(playerInputRow);

    auto* setupMatchesButton = new QPushButton(QStringLiteral("Setup Matches"));
    setupMatchesButton->setObjectName(QStringLiteral("setupMatchesButton"));
    addPlayerLayout->addWidget(setupMatchesButton, 0, Qt::AlignLeft);

    QObject::connect(addPlayerButton, &QPushButton::clicked, &window,
                     [&tournament, playerNameInput, playerList] {
        const QString playerName = playerNameInput->text().trimmed();
        if (playerName.isEmpty()) {
            playerNameInput->setFocus();
            return;
        }

        const auto previousPlayerCount = tournament.getPlayers().size();
        tournament.addPlayer(playerName.toStdString());
        const auto& players = tournament.getPlayers();
        if (players.size() == previousPlayerCount) {
            return;
        }

        const Player& newPlayer = players.back();
        playerList->addItem(QStringLiteral("%1 %2")
                                .arg(newPlayer.getId())
                                .arg(QString::fromStdString(newPlayer.getName())));
        playerNameInput->clear();
        playerNameInput->setFocus();
    });

    QObject::connect(playerNameInput, &QLineEdit::returnPressed,
                     addPlayerButton, &QPushButton::click);


    // Matches Page -----------------------------------------------------------------------
    auto* matchesWindow = new QWidget;
    auto* matchesLayout = new QVBoxLayout(matchesWindow);
    auto* backToPlayersButton = new QPushButton(QStringLiteral("Back to Add Players"));
    backToPlayersButton->setObjectName(QStringLiteral("backToPlayersButton"));

    auto* matchesListTitle = new QLabel(QStringLiteral("Matches List"));
    QFont matchesTitleFont = matchesListTitle->font();
    matchesTitleFont.setPointSize(20);
    matchesListTitle->setFont(matchesTitleFont);
    matchesLayout->addWidget(matchesListTitle);

    auto* matchesList = new QListWidget;
    matchesList->setObjectName(QStringLiteral("matchesList"));
    QFont matchesFont = matchesList->font();
    matchesFont.setPointSize(16);
    matchesList->setFont(matchesFont);
    matchesLayout->addWidget(matchesList);

    auto* matchStatus = new QLabel;
    matchStatus->setObjectName(QStringLiteral("matchStatus"));
    matchesLayout->addWidget(matchStatus);

    auto* firstPlayerBox = new QComboBox;
    firstPlayerBox->setObjectName(QStringLiteral("firstPlayerBox"));
    auto* secondPlayerBox = new QComboBox;
    secondPlayerBox->setObjectName(QStringLiteral("secondPlayerBox"));
    auto* addMatchButton = new QPushButton(QStringLiteral("Add Match"));
    addMatchButton->setObjectName(QStringLiteral("addMatchButton"));
    auto* matchInputRow = new QHBoxLayout;
    matchInputRow->addWidget(firstPlayerBox, 1);
    matchInputRow->addWidget(secondPlayerBox, 1);
    matchInputRow->addWidget(addMatchButton);
    matchesLayout->addLayout(matchInputRow);

    auto* autoScheduleButton = new QPushButton(QStringLiteral("Auto Schedule Matches"));
    autoScheduleButton->setObjectName(QStringLiteral("autoScheduleButton"));
    auto* recordResultButton = new QPushButton(QStringLiteral("Record Result"));
    recordResultButton->setObjectName(QStringLiteral("recordResultButton"));
    recordResultButton->setEnabled(false);
    auto* editResultButton = new QPushButton(QStringLiteral("Edit Result"));
    editResultButton->setObjectName(QStringLiteral("editResultButton"));
    editResultButton->setEnabled(false);
    auto* standingsButton = new QPushButton(QStringLiteral("Standings"));
    standingsButton->setObjectName(QStringLiteral("standingsButton"));
    auto* saveResultsButton = new QPushButton(QStringLiteral("Save Results"));
    saveResultsButton->setObjectName(QStringLiteral("saveResultsButton"));
    auto* matchActions = new QHBoxLayout;
    matchActions->addWidget(autoScheduleButton);
    matchActions->addWidget(recordResultButton);
    matchActions->addWidget(editResultButton);
    matchActions->addStretch();
    matchesLayout->addLayout(matchActions);
    auto* resultsActions = new QHBoxLayout;
    resultsActions->addWidget(standingsButton);
    resultsActions->addWidget(saveResultsButton);
    resultsActions->addStretch();
    matchesLayout->addLayout(resultsActions);

    matchesLayout->addWidget(backToPlayersButton, 0, Qt::AlignLeft);
    pages->addWidget(matchesWindow);

    const auto playerLabel = [](const Player& player) {
        return QStringLiteral("%1 %2").arg(player.getId())
            .arg(QString::fromStdString(player.getName()));
    };
    const auto labelForId = [&tournament, playerLabel](int id) {
        for (const Player& player : tournament.getPlayers()) {
            if (player.getId() == id) {
                return playerLabel(player);
            }
        }
        return QString::number(id);
    };
    const auto refreshMatches = [&tournament, matchesList, labelForId] {
        matchesList->clear();
        for (const Match& match : tournament.getMatches()) {
            const QString first = labelForId(match.getFirstPlayerId());
            const QString second = labelForId(match.getSecondPlayerId());
            QString result = QStringLiteral("Not played");
            switch (match.getResult()) {
                case MatchResult::FirstPlayerWin: result = first + QStringLiteral(" won"); break;
                case MatchResult::SecondPlayerWin: result = second + QStringLiteral(" won"); break;
                case MatchResult::Draw: result = QStringLiteral("Draw"); break;
                case MatchResult::NotPlayed: break;
            }
            auto* item = new QListWidgetItem(
                QStringLiteral("#%1: %2 vs %3 — %4").arg(match.getMatchId()).arg(first, second, result),
                matchesList);
            item->setData(Qt::UserRole, match.getMatchId());
        }
    };

    QObject::connect(setupMatchesButton, &QPushButton::clicked, pages, [=, &tournament] {
        firstPlayerBox->clear();
        secondPlayerBox->clear();
        for (const Player& player : tournament.getPlayers()) {
            const QString label = playerLabel(player);
            firstPlayerBox->addItem(label, player.getId());
            secondPlayerBox->addItem(label, player.getId());
        }
        const bool enoughPlayers = secondPlayerBox->count() >= 2;
        if (enoughPlayers) {
            secondPlayerBox->setCurrentIndex(1);
        }
        addMatchButton->setEnabled(enoughPlayers);
        autoScheduleButton->setEnabled(enoughPlayers);
        recordResultButton->setEnabled(enoughPlayers);
        editResultButton->setEnabled(enoughPlayers);
        standingsButton->setEnabled(!tournament.getPlayers().empty());
        saveResultsButton->setEnabled(!tournament.getPlayers().empty());
        matchStatus->setText(enoughPlayers ? QString() : QStringLiteral("Add at least two players to schedule matches."));
        refreshMatches();
        pages->setCurrentWidget(matchesWindow);
    });

    QObject::connect(addMatchButton, &QPushButton::clicked, matchesWindow, [=, &tournament] {
        const int first = firstPlayerBox->currentData().toInt();
        const int second = secondPlayerBox->currentData().toInt();
        if (first == second) {
            matchStatus->setText(QStringLiteral("Choose two different players."));
            return;
        }
        const auto before = tournament.getMatchCount();
        tournament.addMatch(first, second);
        if (tournament.getMatchCount() == before) {
            matchStatus->setText(QStringLiteral("These players already have a match."));
            return;
        }
        refreshMatches();
        matchStatus->setText(QStringLiteral("Match added."));
    });

    QObject::connect(autoScheduleButton, &QPushButton::clicked, matchesWindow, [=, &tournament] {
        const auto before = tournament.getMatchCount();
        tournament.generateSchedule();
        const auto added = tournament.getMatchCount() - before;
        refreshMatches();
        matchStatus->setText(added ? QStringLiteral("Matches added: %1").arg(added)
                                  : QStringLiteral("All pairs already have matches."));
    });

    const auto changeResult = [=, &tournament](bool editing) {
        const auto* item = matchesList->currentItem();
        if (!item) {
            matchStatus->setText(QStringLiteral("Select a match first."));
            return;
        }
        const int matchId = item->data(Qt::UserRole).toInt();
        if (!editing && !tournament.canRecordResult(matchId)) {
            matchStatus->setText(QStringLiteral("This match already has a result."));
            return;
        }
        for (const Match& match : tournament.getMatches()) {
            if (match.getMatchId() != matchId) {
                continue;
            }
            if (editing && match.getResult() == MatchResult::NotPlayed) {
                matchStatus->setText(QStringLiteral("This match has not been played yet."));
                return;
            }
            const QStringList choices{
                labelForId(match.getFirstPlayerId()) + QStringLiteral(" wins"),
                labelForId(match.getSecondPlayerId()) + QStringLiteral(" wins"),
                QStringLiteral("Draw"),
            };
            int currentChoice = 0;
            if (match.getResult() == MatchResult::SecondPlayerWin) {
                currentChoice = 1;
            } else if (match.getResult() == MatchResult::Draw) {
                currentChoice = 2;
            }
            bool accepted = false;
            const QString choice = QInputDialog::getItem(matchesWindow,
                editing ? QStringLiteral("Edit Result") : QStringLiteral("Record Result"),
                QStringLiteral("Result:"), choices, currentChoice, false, &accepted);
            if (!accepted) {
                return;
            }
            const MatchResult result = choice == choices[0] ? MatchResult::FirstPlayerWin
                : choice == choices[1] ? MatchResult::SecondPlayerWin : MatchResult::Draw;
            if (editing) {
                if (!tournament.editResult(matchId, result)) {
                    matchStatus->setText(QStringLiteral("Could not edit result."));
                    return;
                }
            } else {
                tournament.recordResult(matchId, result);
            }
            refreshMatches();
            matchStatus->setText(editing ? QStringLiteral("Result updated.") : QStringLiteral("Result saved."));
            return;
        }
    };
    QObject::connect(recordResultButton, &QPushButton::clicked, matchesWindow, [changeResult] {
        changeResult(false);
    });
    QObject::connect(editResultButton, &QPushButton::clicked, matchesWindow, [changeResult] {
        changeResult(true);
    });

    const auto showOrSaveStandings = [=, &tournament](bool saving) {
        const QStringList choices{QStringLiteral("3–1–0"), QStringLiteral("2–1–0")};
        bool accepted = false;
        const QString choice = QInputDialog::getItem(matchesWindow,
            saving ? QStringLiteral("Save Results") : QStringLiteral("Standings"),
            QStringLiteral("Scoring rule (win–draw–loss):"), choices, 0, false, &accepted);
        if (!accepted) {
            return;
        }
        const ThreePointRules threePointRules;
        const TwoPointRules twoPointRules;
        const ScoringRules& rules = choice == choices[0]
            ? static_cast<const ScoringRules&>(threePointRules) : twoPointRules;
        if (saving) {
            QFileDialog fileDialog(matchesWindow, QStringLiteral("Save Results"));
            fileDialog.setAcceptMode(QFileDialog::AcceptSave);
            fileDialog.setNameFilter(QStringLiteral("Text files (*.txt)"));
            fileDialog.setDefaultSuffix(QStringLiteral("txt"));
            fileDialog.selectFile(QStringLiteral("tournament_results.txt"));
            if (fileDialog.exec() == QDialog::Accepted) {
                const QString filename = fileDialog.selectedFiles().first();
                if (tournament.saveResults(filename.toStdString(), rules)) {
                    matchStatus->setText(QStringLiteral("Results saved."));
                } else {
                    matchStatus->setText(QStringLiteral("Could not save results. Check the file path."));
                }
            }
            return;
        }
        std::ostringstream out;
        tournament.listStandings(rules, out);
        const QString standings = QString::fromStdString(out.str());
        QMessageBox dialog(QMessageBox::Information, QStringLiteral("Standings"), standings,
                           QMessageBox::Ok, matchesWindow);
        dialog.setTextFormat(Qt::PlainText);
        dialog.exec();
    };
    QObject::connect(standingsButton, &QPushButton::clicked, matchesWindow, [showOrSaveStandings] {
        showOrSaveStandings(false);
    });
    QObject::connect(saveResultsButton, &QPushButton::clicked, matchesWindow, [showOrSaveStandings] {
        showOrSaveStandings(true);
    });

    QObject::connect(backToPlayersButton, &QPushButton::clicked, pages, [pages, playersPage] {
        pages->setCurrentWidget(playersPage);
    });

}

int runGui(int argc, char* argv[]) {
    QApplication app(argc, argv);
    Tournament tournament;
    QWidget window;
    setupTournamentWindow(window, tournament);
    window.show();
    return app.exec();
}
