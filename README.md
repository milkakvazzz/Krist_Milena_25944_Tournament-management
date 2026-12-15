# Tournament Management System

Учебный проект на C++ для управления турнирами по круговой системе: каждый игрок встречается с каждым соперником один раз.

## Что умеет программа

- Регистрировать игроков и выводить их список.
- Создавать матчи вручную или составлять расписание для всех пар без дублей.
- Записывать победу одного из игроков или ничью.
- Показывать турнирную таблицу.

## Как устроен код

- `Player` хранит имя и ID игрока.
- `Match` хранит номер матча, ID участников и результат.
- `Tournament` управляет игроками, матчами, расписанием и подсчётом очков.
- `ScoringRules` задаёт общий интерфейс для правил начисления очков.
- `source/main.cpp` выбирает режим запуска; `source/Console.cpp` обрабатывает команды консоли, а `QtApp/QtApp.cpp` запускает интерфейс Qt.

### Паттерн «Стратегия»

`ScoringRules` задаёт общий интерфейс для правил подсчёта очков. `ThreePointRules` начисляет 3 очка за победу, 1 за ничью и 0 за поражение, а `TwoPointRules` — 2, 1 и 0 соответственно. Турнир может пересчитать таблицу по любой из двух схем, не меняя записанные результаты матчей.

## Сборка и запуск

Нужны CMake и компилятор с поддержкой C++17. Все команды выполняются из корня репозитория.

### Сборка на macOS

Для окна нужна заранее установленная **Qt 6 с модулем Widgets**.

На macOS с [Homebrew](https://brew.sh/) установите Qt командой:

```sh
brew install qtbase
```

Затем настройте и соберите проект (из корня репозитория):

```sh
cmake -S . -B build -DTOURNAMENT_WITH_QT=ON -DCMAKE_PREFIX_PATH="$(brew --prefix qtbase)"
cmake --build build
```

> **Если нет Homebrew.** Скачайте [официальный установщик Qt](https://doc.qt.io/qt-6/qt-online-installation.html) и выберите Qt 6 для настольной разработки. В команде CMake замените `"$(brew --prefix qtbase)"` на путь к установленной Qt, например `"$HOME/Qt/6.x.x/macos"`. Вместо `6.x.x` укажите свою версию Qt.

После сборки один и тот же файл запускает оба режима:

```sh
./build/tournament --cli   # консоль
./build/tournament --gui   # окно Qt
./build/tournament --help  # справка по запуску
```

Без аргументов программа запускает консоль. Внутри неё команда `help` показывает команды турнира, а `q` завершает программу.

Для сборки **консольной версии** устанавливать Qt и указывать путь к ней не нужно:

```sh
cmake -S . -B build -DTOURNAMENT_WITH_QT=OFF
cmake --build build
./build/tournament --cli
```

### Сборка на Windows

Установите CMake 3.21 или новее и Visual Studio 2022 (или Build Tools 2022) с компонентом «Разработка классических приложений на C++». Для оконного режима установите [Qt 6 через официальный установщик](https://doc.qt.io/qt-6/qt-online-installation.html) и выберите комплект **MSVC 2022 64-bit**, чтобы он совпадал с компилятором.

В PowerShell из корня репозитория выполните команды ниже. Замените `6.x.x` на установленную версию Qt и при необходимости поправьте путь:

```powershell
$qtPath = "C:/Qt/6.x.x/msvc2022_64"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DTOURNAMENT_WITH_QT=ON "-DCMAKE_PREFIX_PATH=$qtPath"
cmake --build build --config Release
```

В том же PowerShell добавьте папку `bin` из установки Qt в `Path` и выберите режим запуска:

```powershell
$env:Path = "$qtPath/bin;$env:Path"
.\build\Release\tournament.exe --cli
.\build\Release\tournament.exe --gui
```

Для сборки **консольной версии** выполните в PowerShell:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DTOURNAMENT_WITH_QT=OFF
cmake --build build --config Release
.\build\Release\tournament.exe --cli
```

> Сборка проверена на macOS. Команды для Windows не запускались.
