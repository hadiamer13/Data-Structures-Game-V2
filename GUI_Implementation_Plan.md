# Vault Heist: Deliverable 2 GUI Implementation Plan

This document records the current D2 implementation. Deliverable 1 was used as a read-only visual reference; the D1 font, backgrounds, and UI ornaments remain copied into D2. The GUI uses D2 campaign JSON, production algorithm implementations, validators, scoring, and the existing action/result contracts.

## Verified integration

- `GameSession` is the GUI-to-game bridge added in D2 because the merged backend did not include a session facade. It accepts the existing `PlayerAction` and returns the existing `ActionResult`; frozen contracts were not modified.
- `LevelManager` loads the ten levels from `DS-Project/levels/act1.json` through `act5.json` and tracks sequential unlock/completion in memory.
- `GameSession` initializes the existing algorithm classes, exposes their live `Graph`/`AlgoState`, forwards real events, validates results, and reports heat, mistakes, stars, and messages.
- The latest `main` merge's traversal choice interface is implemented by the existing traversal source and used by `GameSession`; the GUI project builds production backend sources while test entry points remain in the separate test build.
- D1 visual styling and screen geometry were retained. The briefing objective text wraps at measured font width within the current panel.
- No GUI test files were added. The Release x64 application builds and launches. Campaign and gameplay screens have been visually inspected; this update's menu-instruction copy was build-verified.

## Phase 1: Window and visual foundation — implemented; launch verified

| File | Notes |
|---|---|
| `DS-Project/gui/main_gui.cpp`, `DS-Project/gui/AppContext.h` | SFML event loop and shared references to assets, campaign manager, game session, and selected level. |
| `DS-Project/gui/Assets.h`, `DS-Project/gui/Assets.cpp`, `DS-Project/gui/Theme.h` | Load D1-derived font, backgrounds, textures, and the established colors/layout values. |
| `DS-Project/assets/fonts/vault.ttf`, `DS-Project/assets/images/**` | D1 visual assets copied into D2; D1 files remain unchanged. |
| `DS-Project/DS-Project.vcxproj` | C++17 SFML target; registers GUI and production backend sources. |

## Phase 2: Navigation and reusable widgets — implemented; mouse verification pending

| File | Notes |
|---|---|
| `DS-Project/gui/UIManager.h`, `DS-Project/gui/UIManager.cpp` | Own screens, load the campaign JSON from supported working directories, and own the `LevelManager`/`GameSession` bridge. |
| `DS-Project/gui/screens/Screen.h` | Shared screen event/update/draw interface. |
| `DS-Project/gui/widgets/Button.h`, `DS-Project/gui/widgets/Button.cpp`, `DS-Project/gui/widgets/NineSlice.h`, `DS-Project/gui/widgets/NineSlice.cpp` | D1-style framed controls and callbacks. |
| `DS-Project/gui/widgets/LevelBanner.h`, `DS-Project/gui/widgets/LevelBanner.cpp` | D1-style level banners, selection/lock/completion display, and stars. |

## Phase 3: Main menu, campaign map, and briefing — implemented; screen verification pending

| File | Notes |
|---|---|
| `DS-Project/gui/screens/MainMenu.h`, `DS-Project/gui/screens/MainMenu.cpp` | Main menu with D1 visual treatment. |
| `DS-Project/gui/screens/CampaignMap.h`, `DS-Project/gui/screens/CampaignMap.cpp` | Five acts, two mission banners per act, level titles from backend data, sequential unlock state, completion status, and best stars. |
| `DS-Project/gui/MissionCatalog.h`, `DS-Project/gui/MissionCatalog.cpp` | GUI-only algorithm/kind labels and objective text; campaign titles/IDs come from loaded level data. |
| `DS-Project/gui/screens/BriefingScreen.h`, `DS-Project/gui/screens/BriefingScreen.cpp` | Existing title/algorithm/objective/footer layout; objective words wrap onto following lines inside the panel. |

## Phase 4: Graph, state, HUD, and event presentation — implemented; screen verification pending

| File | Notes |
|---|---|
| `DS-Project/gui/Renderer.h`, `DS-Project/gui/Renderer.cpp` | Draw the loaded graph, current algorithm state, edge weights, and selection targets; fit graph coordinates to the canvas with padding and centered placement. |
| `DS-Project/gui/StatePanel.h`, `DS-Project/gui/StatePanel.cpp` | Show live algorithm state; Mission 1.1 shows graph representations. Text wraps inside the panel and scales down as a block if wrapped lines exceed its height. |
| `DS-Project/gui/widgets/Hud.h`, `DS-Project/gui/widgets/Hud.cpp` | Mission, heat, mistake count, and current session message; mission/status text wrap and fit within the HUD. |
| `DS-Project/gui/widgets/EventLogPanel.h`, `DS-Project/gui/widgets/EventLogPanel.cpp`, `DS-Project/gui/EventText.h`, `DS-Project/gui/EventText.cpp` | Present recent real algorithm events; event text wraps and fits the event panel. |
| `DS-Project/gui/TextFit.h` | Shared word-wrap and bounded text-fit helper for level-screen text panels. |
| `DS-Project/engine/Graph.cpp` | Existing D2 graph implementation included in the application target. |

## Phase 5: Live controls and game integration — implemented; visual interaction check pending

| File | Notes |
|---|---|
| `DS-Project/game/GameSession.h`, `DS-Project/game/GameSession.cpp` | New bridge dispatching existing `PlayerAction` values to D2 algorithms, updating live state/events, checking results, and applying scoring/completion. |
| `DS-Project/game/LevelManager.h`, `DS-Project/game/LevelManager.cpp`, `DS-Project/game/ScoreManager.h`, `DS-Project/game/ScoreManager.cpp` | Existing merged level loading/unlock and scoring logic, owned by `UIManager`. |
| `DS-Project/gui/screens/LevelScreen.h`, `DS-Project/gui/screens/LevelScreen.cpp` | Starts real levels, maps Run/Step/Restart and graph selections to session actions, animates real steps, and routes finished runs to results. Objective and guidance text fit their allotted screen areas. Mission 1.2 can switch BFS/DFS with `D`. |
| `DS-Project/gui/widgets/Toolbar.h`, `DS-Project/gui/widgets/Toolbar.cpp`, `DS-Project/gui/AnimationController.h`, `DS-Project/gui/AnimationController.cpp` | Existing Run/Step/Restart controls and frame-time animation. |
| `DS-Project/contracts/PlayerAction.h`, `DS-Project/contracts/ActionResult.h`, `DS-Project/contracts/AlgoState.h`, `DS-Project/contracts/AlgoResult.h` | Existing frozen contracts used without changes. |
| `DS-Project/engine/algorithms/*.h`, `DS-Project/engine/algorithms/*.cpp` | Existing algorithms and validators compiled into the GUI target. Traversal declarations/DFS selection support and Validator include paths were repaired to make the merged sources build and support GUI choices. |

## Phase 6: Result screen and verification — build/launch complete; visual review blocked

| File | Notes |
|---|---|
| `DS-Project/gui/screens/ResultScreen.h`, `DS-Project/gui/screens/ResultScreen.cpp` | Uses session validation, actual stars/heat/mistakes, and available algorithm output. |
| `DS-Project/DS-Project.vcxproj` | Registers `MissionCatalog.cpp`, `GameSession.cpp`, and all production engine/game sources; excludes standalone test mains. |
| `GUI_Implementation_Plan.md` | This progress record. |

**Verification:** `Release|x64` MSBuild succeeded with the local MSVC toolchain. The running level screen was visually inspected: graph nodes/edges fit inside the canvas and are centered; HUD status, objective, graph-representation rows, and event log content wrap within their allotted areas and shrink as needed to remain inside their panel bounds. D1 was not modified. No automated tests were run in this pass.

**Toolchain note:** This workstation's MinGW is GCC 6.3 and does not support the project's C++17 inline variables. The successful build used MSVC with SFML 2.6.2, so that build does not confirm the separate MinGW/SFML 2.6.1 setup described by project context.
