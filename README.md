# Vault Heist: The Escape Network (Deliverable 2)

A C++17 / SFML game that teaches graph algorithms through ten missions across five acts. Each mission loads a fixed graph from `DS-Project/levels/`, runs the real algorithm through `GameSession`, and shows the live algorithm state, an event log, validation, heat, mistakes, and stars.

## Requirements

| Item | Version | Notes |
|---|---|---|
| C++ compiler | C++17 | MinGW-w64 `g++` (prescribed) or Visual Studio 2022 |
| SFML | Any 2.6.x release | Graphics, Window and System modules. The build commands below use SFML 2.6.1 |
| doctest | 2.5.3 | Vendored in `DS-Project/third_party/doctest/`. Nothing to install |

Install SFML once. The examples below assume `C:\SFML-2.6.1`. If you install it elsewhere, or use another 2.6.x release, change the `-I` and `-L` paths and the DLL names in the commands.

## Folder layout

```
DS-Project-V2/                  repository root (holds the .sln, README.md, docs/)
├── README.md
├── docs/                       algorithm, test and architecture documents
└── DS-Project/                 all build commands run from here
    ├── contracts/              frozen shared types (headers only)
    ├── engine/                 algorithms, validator, JSON, graph (no SFML)
    ├── game/                   GameSession, LevelManager, ScoreManager (no SFML)
    ├── gui/                    SFML front end (the only code that uses SFML)
    ├── levels/                 act1.json ... act5.json
    ├── assets/                 font and images
    ├── tests/                  doctest unit tests
    └── third_party/doctest/
```

## Building

Run every command from inside `DS-Project/`. The include paths, and the `assets/` and `levels/` lookups, are relative to that folder.

### Windows, MinGW (prescribed toolchain)

```powershell
cd DS-Project
g++ -std=c++17 -I contracts -I engine -I game -I gui -I C:/SFML-2.6.1/include gui/*.cpp gui/widgets/*.cpp gui/screens/*.cpp game/*.cpp engine/*.cpp engine/algorithms/*.cpp -o vaultescape.exe -L C:/SFML-2.6.1/lib -lsfml-graphics -lsfml-window -lsfml-system
```

Use an SFML package built for your MinGW version.

### Linux or macOS

```bash
cd DS-Project
g++ -std=c++17 -I contracts -I engine -I game -I gui gui/*.cpp gui/widgets/*.cpp gui/screens/*.cpp game/*.cpp engine/*.cpp engine/algorithms/*.cpp -o vaultescape -lsfml-graphics -lsfml-window -lsfml-system
```

### Windows, Visual Studio 2022

Open `DS-Project-V2.sln`, select `Release | x64`, and build. The executable is written to `DS-Project/bin/x64/Release/vaultescape.exe`. This is the build verified on the development workstation with SFML 2.6.2. Any SFML 2.6.x MSVC package works.

## Running the game

The game loads its assets and levels from the current working directory, so start it from `DS-Project/`:

```powershell
cd DS-Project
.\vaultescape.exe
```

For the Visual Studio build, run `.\bin\x64\Release\vaultescape.exe` from `DS-Project/`.

### Making the SFML DLLs available

Windows looks for DLLs in the folder that contains the `.exe` first, then in the folders listed in `PATH`. Choose one option and use it on every machine.

**Option A: copy the DLLs next to the executable (recommended).** Nothing in system settings changes, and the folder still works after it is zipped and moved.

```powershell
cd DS-Project
copy C:\SFML-2.6.1\bin\sfml-graphics-2.dll .
copy C:\SFML-2.6.1\bin\sfml-window-2.dll .
copy C:\SFML-2.6.1\bin\sfml-system-2.dll .
```

For a MinGW build, also copy the MinGW runtime DLLs from the MinGW `bin` folder: `libstdc++-6.dll`, `libgcc_s_seh-1.dll` and `libwinpthread-1.dll`. Alternatively, add `-static-libgcc -static-libstdc++` to the `g++` command so the runtime is built into the `.exe`.

The Visual Studio build needs the SFML DLLs, not the MinGW ones, so copy only the three `sfml-*-2.dll` files, which must come from the MSVC package of an SFML 2.6.x release.

**Option B: add SFML's `bin` folder to `PATH`.** No copies are needed. Add `C:\SFML-2.6.1\bin` to the user `PATH` (plus the MinGW `bin` folder for a MinGW build) and open a new terminal. Each machine must be set up this way.

Do not commit DLLs or executables to the repository (see [Repository hygiene](#repository-hygiene)).

## Running the tests

The tests use no SFML and no window.

```bash
cd DS-Project
g++ -std=c++17 -g -fsanitize=address,undefined -I contracts -I engine -I game -I third_party/doctest tests/*.cpp engine/*.cpp engine/algorithms/*.cpp game/*.cpp -o vaultescape_tests
./vaultescape_tests
```

On Windows, run `vaultescape_tests.exe`. The `-fsanitize` flags need GCC or Clang. MSVC users can remove them.

Record the results in [`docs/A_test_report.md`](docs/A_test_report.md).

## Controls

### General

| Input | Effect |
|---|---|
| Mouse click | Chooses a district or street, when the mission asks for it |
| **Run** | Plays the whole algorithm, one state at a time, until it finishes |
| **Step** | Advances one algorithm state or one decision. Use it as a backup if clicking gets stuck |
| **Restart** | Resets the mission to its starting state |
| **Hint** | Names the choices the algorithm will accept next. Using a hint caps the mission at 2 stars |
| `D` | Mission 1.2 only: switches between BFS and DFS |
| `H` | Reopens the tutorial for the current mission |
| `Esc` | Closes the tutorial if it is open. Otherwise goes back one screen |

The tutorial opens the first time you enter a mission. The line above the buttons always says where to click, and where not to click, for the current step.

The result screen opens by itself about 1.2 seconds after a mission ends. **VIEW RESULT** skips the pause.

Campaign: missions unlock in order. **DEBUG UNLOCKS** opens every mission for testing.

### Where to click

| Mission | Algorithm | Click |
|---|---|---|
| 1.1 Map the City | Graph representations | The answer buttons under the question |
| 1.2 Scout the Districts | BFS / DFS | The blue district to visit next |
| 2.1 Fastest Escape | Dijkstra | The blue district with the smallest distance |
| 2.2 Toll Trap | Bellman–Ford | Step or Run only |
| 3.1 Build the Tunnel | Kruskal | A blue street that joins two different areas |
| 3.2 Power the District | Prim | The cheapest blue street that leaves the grown area |
| 4.1 Schedule the Heist | Kahn topological sort | A blue district whose incoming streets are all done |
| 4.2 Crew Assignment | Bipartite check | Step or Run only |
| 5.1 Find the Weak Point | Articulation points and bridges | Each district or street whose removal would split the city |
| 5.2 Escape Capacity | Edmonds–Karp | Each street on the minimum cut |

A click on the wrong kind of element, or on empty canvas, does nothing. A click on the right kind of element that is not a legal move counts as a mistake.

### Heat and mistakes

- **Route missions (2.1, 2.2):** heat is the total absolute weight of the edges on the final route. The budget is `ceil(1.5 × reference) + 2`.
- **All other missions:** each wrong choice adds the level's mistake penalty (1 in every campaign level) to heat and one to the mistake count. The budget is `mistakeBudget` from the level file, which defaults to 7.

### Stars

- **Route missions (2.1, 2.2):** 3 stars for the optimal cost with no mistakes. 2 stars for a cost up to 1.25 times the optimum with at most one mistake. 1 star for any valid finish within the heat budget.
- **Choice missions (1.2, 3.x, 4.x):** 3 stars for no mistakes, 2 for one mistake, 1 for a correct finish with two or more mistakes. A Run that completes the mission with no mistakes earns 3 stars.
- **Identification missions (5.1, 5.2):** the same star rules apply, but Step or Run caps the result at 1 star.
- **Hints:** press **Hint** to see the choices that are legal now. Using a hint caps the result at 2 stars.
- **Failed levels:** 0 stars.

## Repository hygiene

Add these lines to `.gitignore` in the repository root. Then remove any build output that is already tracked, using `git rm --cached`.

```
# Build output
*.exe
*.o
*.obj
*.pdb
*.ilk
*.idb
*.tlog
x64/
bin/
obj/
.vs/

# Runtime libraries: copy locally, do not commit
*.dll

# Test binaries
vaultescape_tests
```

## Verification status

| Area | Status |
|---|---|
| Visual Studio 2022 build, SFML 2.6.2 | Builds and launches on the development workstation |
| Unit tests (`tests/`) | Written. Results are recorded in `docs/A_test_report.md` |
| MinGW build | To be verified on the second machine |
| Full playthrough of all ten missions | Pending |

## Known limitations

- Marks for 5.1 and 5.2 use the existing state labels: streets show as green "ACCEPTED" and districts as teal "VISITED". They are not labelled "MARKED".
- Campaign progress is kept in memory for one session only. There is no save file, because the specification does not require one (D9).
- No campaign level contains a reachable negative cycle. That branch of Bellman–Ford is verified by the unit tests in `tests/test_bellman_ford.cpp` (D8).
- `tests/test_game_session.cpp` is required by the specification but is not yet in the repository. Mission-level tests are pending.
- Several test files use Windows backslashes in `#include` paths, for example `"..\third_party\doctest\doctest.h"`. They build on Windows but fail on Linux and macOS. Change them to forward slashes before a non-Windows build.
- The Main Menu instructions panel is a fixed size. If the text is clipped, reduce the font size in `gui/screens/MainMenu.cpp`.

## Design decisions

The decisions behind the rules, with their status, are in [`docs/Decision.md`](docs/Decision.md). All ten are decided.

## Documentation

- Algorithms and complexity: [`docs/A_algorithms_complexity.md`](docs/A_algorithms_complexity.md)
- Test report: [`docs/A_test_report.md`](docs/A_test_report.md)
- Architecture and GUI: [`docs/B_architecture_gui.md`](docs/B_architecture_gui.md)
- Design decisions: [`docs/Decision.md`](docs/Decision.md)
- Level file format: `DS-Project/contracts/LevelSchema.md`
- Adding a level: `DS-Project/levels/GUIDE.md`