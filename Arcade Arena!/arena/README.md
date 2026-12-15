# Arcade Arena — Qt 6 / C++17

This source package contains the Qt Widgets arcade app and the supplied original game source tree under `original_games/`.

## Build

Requirements: Qt 6.2+ (Widgets), CMake 3.21+, and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"
cmake --build build --config Release
```

Open the folder in Qt Creator or Visual Studio's CMake support if preferred.

## Gameplay connected in the GUI

The Qt board adapter now dispatches by game ID and supports all 11 games in the supplied Arcade Arena catalog:

- Misère Tic-Tac-Toe
- Memory Board (the supplied `MemoryBoard` implementation is hidden-mark tic-tac-toe, not a matching-pairs game)
- Numerical Tic-Tac-Toe (odd/even number turns; target sum 15)
- SUS (S/U placement and score by completed SUS sequences)
- Word Tic-Tac-Toe (letter prompt and the supplied `dic.txt` word list)
- 5×5 Tic-Tac-Toe (24 moves, compare three-in-a-row sequence totals)
- Diamond Tic-Tac-Toe
- Four in a Row (gravity / lowest available cell)
- 4×4 Tic-Tac-Toe (move one token orthogonally to an adjacent empty cell)
- Pyramid Tic-Tac-Toe
- Infinity XO (oldest mark of a player's three-mark history disappears before their next placement)

Human, Random Player, and Smart AI are selectable for every catalog game. Random and Smart AI moves are driven by the same GUI manager; Smart AI uses tactical choices where implemented and legal randomized choices for game variants where a dedicated strategy is not present.

## Architecture note

`BoardWidget` is the Qt-side game adapter/manager. It owns event handling, rendering, turn progression, and game-specific move validation/win conditions. The original source files are preserved untouched in `original_games/` for reference and for the console implementations. The Qt adapter mirrors their board rules rather than compiling all console entry points and duplicated framework/UI classes into the GUI target.

The assignment PDF lists additional optional group-game choices (Obstacles Tic-Tac-Toe and Ultimate Tic-Tac-Toe); neither has an implementation in the supplied `Games.zip` nor a card in the supplied 11-game Qt catalog, so they are not added as phantom menu entries here.

The dictionary is copied to the application root as `dic.txt` so Word Tic-Tac-Toe can load it at runtime.


## Arcade polish update

- Board cells now use a square-cell layout and the grid is centered, preventing tall or stretched-looking cells on rectangular game boards.
- Arcade WAV effects are embedded in the application for game selection, placing a move, winning, losing to a computer opponent, and drawing.
- Build requirement: install the Qt 6 **Widgets** and **Multimedia** modules (CMake targets `Qt6::Widgets` and `Qt6::Multimedia`).

## Credits and menu preview

- The Pyramid Tic-Tac-Toe menu card now draws the 1 / 3 / 5-cell pyramid silhouette instead of a rectangular grid.
- The menu has a **CREDITS** button. Edit the placeholder strings beginning with `TEAM MEMBER 1` in `MainWindow.cpp` inside `buildBrowsePage()` to enter names and contributions.
- The sound resource file uses explicit aliases so the runtime URLs (`qrc:/sounds/select.wav`, etc.) match the embedded WAV paths. The first sound request is also held until the effect reports that it has loaded.
