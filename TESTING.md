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

**Результат на macOS:** 11 из 11 тестов прошли.

### Покрытие ядра

Покрытие измерено на macOS с помощью Clang и `llvm-cov` при запуске всех 11 тестов. В расчёт вошли: `Player.cpp`, `Match.cpp`, `Tournament.cpp` и `ScoringRules.cpp`.

| Показатель | Выполнено тестами | Покрытие |
| --- | ---: | ---: |
| Строки | 230 из 320 | 71,88% |
| Функции | 34 из 39 | 87,18% |
| Ветви | 85 из 130 | 65,38% |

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

**Результат на macOS:** 6 из 6 тестов прошли.

### Покрытие интерфейса

Покрытие измерено на macOS с помощью Clang и `llvm-cov` при запуске шести Qt-тестов. Таблица относится только к [QtApp.cpp](QtApp/QtApp.cpp); показатели ядра приведены отдельно выше.

| Показатель | Выполнено тестами | Покрытие |
| --- | ---: | ---: |
| Строки | 391 из 408 | 95,83% |
| Функции | 12 из 13 | 92,31% |
| Ветви | 43 из 54 | 79,63% |
