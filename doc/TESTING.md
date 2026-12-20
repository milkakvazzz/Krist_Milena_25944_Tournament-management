# Тестирование Tournament Management System

## Тесты ядра

### Как запустить тесты

Нужны CMake 3.20 или новее, компилятор с поддержкой C++17 и установленный GoogleTest. На macOS с Homebrew GoogleTest можно установить командой `brew install googletest`.

Из корня репозитория выполните:

```sh
cmake -S . -B build-tests -DBUILD_TESTING=ON -DTOURNAMENT_WITH_QT=OFF
cmake --build build-tests --target tournament_tests
ctest --test-dir build-tests --output-on-failure
```

Если CMake не находит GoogleTest, установленный через Homebrew, добавьте к первой команде `-DCMAKE_PREFIX_PATH="$(brew --prefix googletest)"`.

### Что проверяют тесты ядра

Все проверки находятся в [tests/TournamentTests.cpp](tests/TournamentTests.cpp) и работают с ядром, общим для консоли и Qt.

| Тест | Что проверяет |
| --- | --- |
| `RejectsWhitespaceOnlyName` | Игрок с именем из одних пробелов не добавляется. |
| `StartsNotPlayedAndStoresDraw` | Новый матч ещё не сыгран; после записи результата хранится ничья. |
| `ScheduleAddsOnlyMissingPairs` | Расписание добавляет только недостающие пары, а повторный запуск не создаёт дубли. |
| `RecordedMatchCannotBeSelectedAgain` | Матч с записанным результатом нельзя снова выбрать для записи; другой несыгранный матч остаётся доступен. |
| `SameResultsScoreDifferentlyUnderBothRules` | Одни и те же результаты дают ожидаемые очки по правилам 3–1–0 и 2–1–0. |
| `CannotScheduleWithOnlyOnePlayer` | С одним игроком создание расписания не добавляет матчей. |
| `CannotAddMatchAgainstSamePlayer` | Матч игрока с самим собой не создаётся. |
| `CannotAddMatchWithUnregisteredPlayer` | Матч с незарегистрированным игроком не создаётся. |
| `CannotAddSamePairInReverseOrder` | После добавления Анна–Макс пара Макс–Анна не создаёт второй матч. |
| `CannotRecordResultForUnknownMatch` | Попытка записать результат для несуществующего матча не меняет ни число матчей, ни результат существующего матча. |
| `StandingsShowSharedFirstPlaceAfterAllMatches` | Макс и Алекс с равными очками идут выше Анны и делят первое место. |
| `EditResultUpdatesPointsAndWinner` | После исправления результата очки и победитель пересчитываются. |
| `RejectsInvalidResultEdits` | Нельзя исправить несыгранный или несуществующий матч и сбросить результат в `NotPlayed`. |
| `SavesResultsToTextFile` | Отчёт содержит исправленный результат, правила, очки и разделение первого места; недопустимый путь отклоняется. |

**Результат:** 14 из 14 тестов прошли.

### Покрытие ядра

Покрытие измерено на macOS с помощью Clang и `llvm-cov` при запуске всех 14 тестов ядра. В расчёт вошли: `Player.cpp`, `Match.cpp`, `Tournament.cpp` и `ScoringRules.cpp`.

| Показатель | Выполнено тестами | Покрытие |
| --- | ---: | ---: |
| Строки | 288 из 355 | 81,13% |
| Функции | 38 из 41 | 92,68% |
| Ветви | 110 из 146 | 75,34% |

## Тесты интерфейса Qt

### Как запустить тесты

Нужны CMake, компилятор с поддержкой C++17, GoogleTest и Qt 6 Widgets. Если обе библиотеки установлены через Homebrew, из корня проекта на macOS выполните:

```sh
cmake -S . -B build-qt-tests -DBUILD_TESTING=ON -DTOURNAMENT_WITH_QT=ON "-DCMAKE_PREFIX_PATH=$(brew --prefix qtbase);$(brew --prefix googletest)"
cmake --build build-qt-tests --target tournament_qt_tests
ctest --test-dir build-qt-tests -R '^QtAppTests$' --output-on-failure
```

CTest запускает все Qt-проверки одним набором `QtAppTests`. Тесты используют GoogleTest и создают настоящее окно Qt, но не выводят его на экран.

### Что проверяют тесты Qt

Код проверок находится в [tests/QtAppTests.cpp](tests/QtAppTests.cpp).

| Тест | Что проверяет |
| --- | --- |
| `RecordResultIsDisabledWithOnePlayer` | При одном игроке кнопка записи результата видна, но недоступна. |
| `EnterAddsTrimmedNameAndIgnoresBlankInput` | Enter не добавляет пустое имя, обрезает пробелы по краям имени и очищает поле. Игрок остаётся в списке после перехода туда и обратно. |
| `ManualMatchRejectsSamePlayerAndReversedDuplicate` | Через окно можно создать матч двух игроков, но нельзя выбрать одного игрока дважды или добавить ту же пару в обратном порядке. |
| `AutoScheduleShowsThreePairsWithoutDuplicates` | Для трёх игроков в списке появляются три матча. Повторное нажатие не добавляет дубли. |
| `RecordResultAsksForSelectionAndHandlesCancelAndSave` | Без выбранного матча появляется подсказка. Отмена не меняет результат, подтверждение сохраняет его, а повторная попытка записи показывает предупреждение. |
| `StandingsDisplaysPointsForBothScoringRules` | Для одного и того же матча таблица показывает верные очки по правилам 3–1–0 и 2–1–0. |
| `EditResultChangesPlayedMatchOnly` | Нельзя исправить несыгранный матч; отмена сохраняет прежний результат, подтверждение обновляет его в списке. |
| `SaveResultsCreatesTextReport` | Выбор правил и файла в Qt создаёт отчёт с верным победителем и количеством очков. |

**Результат:** 8 из 8 тестов прошли.

### Покрытие интерфейса

Покрытие измерено на macOS с помощью Clang и `llvm-cov` при запуске всех 8 Qt-тестов. Таблица относится только к [QtApp.cpp](QtApp/QtApp.cpp); показатели ядра приведены отдельно выше.

| Показатель | Выполнено тестами | Покрытие |
| --- | ---: | ---: |
| Строки | 466 из 490 | 95,10% |
| Функции | 15 из 16 | 93,75% |
| Ветви | 63 из 76 | 82,89% |
