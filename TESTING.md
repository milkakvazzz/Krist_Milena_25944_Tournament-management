# Тестирование Tournament Management System

## Как запустить тесты

Нужны CMake 3.20 или новее, компилятор с поддержкой C++17 и установленный GoogleTest. На macOS с Homebrew GoogleTest можно установить командой `brew install googletest`.

Из корня репозитория выполните:

```sh
cmake -S . -B build-tests -DBUILD_TESTING=ON -DTOURNAMENT_WITH_QT=OFF
cmake --build build-tests --target tournament_tests
ctest --test-dir build-tests --output-on-failure
```

Если CMake не находит GoogleTest, установленный через Homebrew, добавьте к первой команде `-DCMAKE_PREFIX_PATH="$(brew --prefix googletest)"`.

## Что проверяют автоматические тесты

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

## Покрытие кода

Покрытие измерено на macOS с помощью Clang и `llvm-cov` при запуске всех 11 тестов. В расчёт вошли: `Player.cpp`, `Match.cpp`, `Tournament.cpp` и `ScoringRules.cpp`.

| Показатель | Выполнено тестами | Покрытие |
| --- | ---: | ---: |
| Строки | 230 из 320 | 71,88% |
| Функции | 34 из 39 | 87,18% |
| Ветви | 85 из 130 | 65,38% |

## Проверка интерфейса

Автоматический набор пока не проверяет ввод команд в консоли и действия в окне Qt.
