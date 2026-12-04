# Vault Heist: Deliverable 2 GUI Implementation Plan

This is the existing phase plan updated to match the implementation in Deliverable 2. Deliverable 1 remains read-only. Its font, backgrounds, and UI textures are copied unchanged into D2 so the app does not depend on the reference repository at runtime.

## Verified integration facts

- D2 contracts provide `Graph`, `AlgoState`, `AlgoEvent`, `AlgoEventArray`, and `PlayerAction`.
- D2 does not currently provide `GameSession`, an action-application method, a campaign/level manager, algorithm implementations, result explanation text, or level JSON data. The GUI therefore uses the clearly labeled `DemoFixture`; it does not calculate or validate algorithm answers.
- The GUI stores the last selection/control as the existing `PlayerAction` shape but cannot send it to a game session yet. `ActionResult` is not fabricated as a live result.
- The checked-in SFML headers and available reference import libraries are SFML 2.6.2. Project context specifies SFML 2.6.1 and MinGW. The local MSVC build below verifies this workstation setup, not the required cross-machine toolchain.
- No GUI test files were added. Existing doctest files cover backend code and do not provide an SFML window harness. Manual mouse/keyboard flow verification is still required; desktop automation did not expose the SFML window in its window inventory.
- Deliverable 2 is not yet fully fulfilled: the current app has demo fixtures, not connected algorithm runs, validation, real score/results, or persisted campaign completion. See the final audit below.

## Phase 1: Window and visual foundation

| File | Notes |
|---|---|
| `DS-Project/gui/main_gui.cpp` | SFML 2 event loop, 60 FPS, capped frame delta, app startup and close handling. |
| `DS-Project/gui/AppContext.h` | Shared window/assets, navigation callback, selected mission, and demo-only campaign progress. |
| `DS-Project/gui/Assets.h`, `DS-Project/gui/Assets.cpp` | Load the font and textures once; resolve paths from the repository root, `DS-Project`, or the executable output folder. |
| `DS-Project/gui/Theme.h` | D1 dark red palette and font/background paths plus D2 graph-state colors. |
| `DS-Project/assets/fonts/vault.ttf` | Unchanged D1 font copied into D2. |
| `DS-Project/assets/images/menu_bg.png`, `DS-Project/assets/images/campaign_bg.png` | Unchanged D1 screen backgrounds copied into D2. |
| `DS-Project/assets/images/ui/banner.png`, `DS-Project/assets/images/ui/ui_skull_01.png`, `DS-Project/assets/images/ui/ui_ring_01.png`, `DS-Project/assets/images/ui/ui_title_06.png` | Unchanged D1 UI textures copied into D2; `ui_title_06.png` frames buttons. |
| `DS-Project/assets/images/ui/ui_divider_04.png`, `ui_divider_08.png`, `ui_corner_03.png`, `ui_corner_07.png`, `ui_small_08.png` | Additional unchanged D1 ornament textures copied into D2 for screen framing and campaign details. |
| `include/SFML/**`, `lib/sfml-graphics.lib`, `lib/sfml-window.lib`, `lib/sfml-system.lib`, `lib/bin/sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll` | Existing headers plus locally available SFML 2.6.2 link/runtime files. Version/toolchain mismatch with the context is unresolved. |
| `DS-Project/DS-Project.vcxproj` | D2 GUI target, C++17, SFML linking, output and DLL copy step. |

**Progress:** Window/assets and the D1 palette/font/background foundation are in place. Release x64 build and launch/process responsiveness verified. Screenshot-level rendering check remains unavailable because Computer Use denied access to the SFML window.

## Phase 2: Navigation and reusable widgets

| File | Notes |
|---|---|
| `DS-Project/gui/UIManager.h`, `DS-Project/gui/UIManager.cpp` | Own current screen, defer screen replacement until event dispatch finishes, route menu/campaign/briefing/level/result IDs. |
| `DS-Project/gui/screens/Screen.h` | Common `handleEvent`, `update`, and `draw` screen interface. |
| `DS-Project/gui/widgets/Button.h`, `DS-Project/gui/widgets/Button.cpp` | Callback/context button with hover, disabled, and click behavior. |
| `DS-Project/gui/widgets/NineSlice.h`, `DS-Project/gui/widgets/NineSlice.cpp` | D1-style button frame renderer, adapted to D2 and `sf::RenderTarget`. |
| `DS-Project/gui/widgets/LevelBanner.h`, `DS-Project/gui/widgets/LevelBanner.cpp` | D1 banner-card display copied into D2 and adapted to the D2 button callback type; shows mission number, selection, open/cleared status, and stars. |

**Progress:** Widgets compile. The button hover/frame styling was adjusted to follow D1's dark red framed buttons. Interactive click/Esc verification remains pending.

## Phase 3: Main menu, campaign map, and briefing

| File | Notes |
|---|---|
| `DS-Project/gui/screens/MainMenu.h`, `DS-Project/gui/screens/MainMenu.cpp` | Start Campaign, Instructions, Exit; retains D1 background/font/button style. |
| `DS-Project/gui/screens/CampaignMap.h`, `DS-Project/gui/screens/CampaignMap.cpp` | D1-style act tabs/arrows, selected-act two-banner level carousel, mission detail panel, status/stars, Start and Back navigation for the ten official D2 missions. |
| `DS-Project/gui/screens/BriefingScreen.h`, `DS-Project/gui/screens/BriefingScreen.cpp` | Mission title, algorithm, objective, and demo-mode notice. |
| `DS-Project/gui/DemoContent.h`, `DS-Project/gui/DemoContent.cpp` | Official mission metadata used until the missing D2 campaign/level manager exists; also owns the isolated demo fixture used later. |

**Backend dependency:** Real campaign metadata/progress is not exposed in D2 yet. Current metadata is visibly demo-only.

**Progress:** Campaign map now follows D1's top act selector with arrows, two selected-act level banners, D1 background/corner/divider ornaments, selected-level detail panel, status/stars, and framed Start/Back buttons. D2's five acts each show their two official missions. Build succeeds; navigation and screenshot verification remain pending.

## Phase 4: Graph canvas, state panel, HUD, and event log

| File | Notes |
|---|---|
| `DS-Project/gui/Renderer.h`, `DS-Project/gui/Renderer.cpp` | Draw `Graph` vertices/weighted edges at their fixed coordinates, directed arrows, state labels, and vertex/edge hit targets. |
| `DS-Project/gui/StatePanel.h`, `DS-Project/gui/StatePanel.cpp` | Show `AlgoState` structures; representation mission shows adjacency list, matrix, and edge list. |
| `DS-Project/gui/widgets/Hud.h`, `DS-Project/gui/widgets/Hud.cpp` | Mission title, heat, mistakes, and current demo/backend status. |
| `DS-Project/gui/widgets/EventLogPanel.h`, `DS-Project/gui/widgets/EventLogPanel.cpp` | Display recent event descriptions. |
| `DS-Project/gui/EventText.h`, `DS-Project/gui/EventText.cpp` | Format the existing D2 `AlgoEvent` constants/fields against the graph. |
| `DS-Project/engine/Graph.cpp` | Existing graph implementation compiled into the GUI target; the GUI only reads graph data. |

**Backend dependency:** `Graph`, `AlgoState`, and `AlgoEvent` contracts exist. Actual algorithm-generated states/events do not.

**Progress:** Implemented; compiled in the current build. Visual correctness and click selection still need manual verification.

## Phase 5: Controls, input, and demo playback

| File | Notes |
|---|---|
| `DS-Project/gui/widgets/Toolbar.h`, `DS-Project/gui/widgets/Toolbar.cpp` | Run, Step, Restart controls; no undo/replay feature is added. |
| `DS-Project/gui/AnimationController.h`, `DS-Project/gui/AnimationController.cpp` | Timer-based progression using frame delta; no threads or sleeping. |
| `DS-Project/gui/screens/LevelScreen.h`, `DS-Project/gui/screens/LevelScreen.cpp` | Objective, graph, state panel, heat/mistakes HUD, event log, controls, vertex/edge selection, and Esc navigation. |
| `DS-Project/gui/DemoContent.h`, `DS-Project/gui/DemoContent.cpp` | `DemoFixture` owns fixed mock graph/state/event data and applies only canned presentation events; it contains no graph algorithm or validation logic. |
| `DS-Project/gui/Renderer.h`, `DS-Project/gui/Renderer.cpp` | Selection highlight and non-color state labels used by the level screen. |
| `DS-Project/contracts/PlayerAction.h` | Existing contract used to record the GUI's most recent control/selection shape; no session API exists to consume it. |

**Backend dependency:** No `GameSession::apply` or live state accessor exists. Replace the demo fixture only after the partner supplies the real D2 game interface.

**Progress:** Implemented and compiled. The UI displays demo data and demo input; live algorithm progression is not implemented by the GUI.

## Phase 6: Result screen, application integration, and run instructions

| File | Notes |
|---|---|
| `DS-Project/gui/screens/ResultScreen.h`, `DS-Project/gui/screens/ResultScreen.cpp` | Result layout with sample success/stars explicitly marked illustrative; reference answer/explanation remain placeholders pending backend results. |
| `DS-Project/gui/UIManager.h`, `DS-Project/gui/UIManager.cpp` | Connect result/retry/campaign routing and Esc back-navigation. |
| `DS-Project/gui/main_gui.cpp` | Connect the GUI screens to the SFML frame loop. |
| `DS-Project/README.md` | Build/run notes, controls, demo-data limitation, and local SFML/toolchain discrepancy. |
| `DS-Project/DS-Project.vcxproj` | Registers GUI and existing `Graph.cpp`, links SFML, copies runtime DLLs. |

**Backend dependency:** Validated success/failure, stars, campaign completion, reference outputs and explanation require game/session/validator result data not currently present.

**Progress:** Build and launch verified. The running window responds, but mouse-driven end-to-end and screenshot review remain unverified because Computer Use denied access to the SFML window.

## Additional implementation work required beyond the earlier phase listing

- `gui/StatePanel.*` also renders the three graph representations required by Mission 1.1.
- `gui/DemoContent.*` was extended to supply catalog metadata and a replaceable fixture because the game/session and algorithm outputs are not present.
- `gui/EventText.*` adapts the existing D2 event contract to readable event-log text; D1's formatter accepts an incompatible event type.
- `gui/Renderer.*` handles directed-edge arrows, graph-coordinate drawing, and hit testing because D1's tree/heap renderer and layout engine cannot render D2 graphs.
- `gui/NineSlice.*` adapts D1 button framing to retain the visual design identity.
- `gui/Theme.h`, `gui/widgets/Button.cpp`, and the menu/campaign/briefing/result screen implementations were updated to use D1 palette, outlined title treatment, framed red buttons, banner texture, and divider motif. Added D1 ornament textures in D2 only.
- `gui/widgets/LevelBanner.h/.cpp` was copied from the D1 GUI into D2 and adapted only for the D2 callback signature and D2 theme constants; it supplies the D1-style animated selectable campaign banners without importing D1's campaign/game backend.
- `DS-Project/DS-Project.vcxproj` registers the D2 LevelBanner source/header for compilation.
- `gui/Assets.h/.cpp` now load D1 divider/ornament textures once for the campaign-map act separators.
- The D2 project file now builds the GUI target and copies local SFML runtime DLLs. The exact SFML 2.6.1/MinGW dependency still needs to be made available for the prescribed portable build.

## Verification record

- `Release|x64` MSBuild succeeded using the local MSVC toolchain and available SFML 2.6.2 import libraries/DLLs.
- The executable launched from the repository root and reported a responsive window titled `Vault Heist: The Escape Network`; asset lookup succeeds from that working directory.
- The rebuilt executable launched from the repository root with no asset-load errors and reported a responsive window titled `Vault Heist: The Escape Network`.
- The updated D2 campaign-display implementation builds successfully in Release x64. Launch from the D2 project directory succeeds with no asset-load errors.
- CUA lists the window but denies access to it; mouse/keyboard route testing and screenshot inspection are therefore not marked complete.
- D1 files were read/copied only; no D1 file was modified.

## Deliverable 2 compliance audit (current repository)

**The game does not yet fulfill all Deliverable 2 requirements.** The current screens and graph/state visualization are GUI scaffolding, and `DemoFixture` advances canned events. This does not satisfy the requirement to execute the algorithms, show genuine intermediate states, validate outputs, and demonstrate complete executions.

Still dependent on the backend/game layer and later integration are: the ten required algorithm runs and their intermediate states; predefined level graphs/parameters; independent validator outcomes; actual heat/mistake/star results; reference answers and explanations; campaign completion status; and real Run/Step/Restart/selection behavior through a verified game-session interface. Demo result values and demo-played campaign marks are explicitly illustrative and do not count as completed game requirements. No game-session action API is currently present to connect to.

The campaign-map work in this pass changes `CampaignMap.h/.cpp`, adds the D1-derived `LevelBanner.h/.cpp` to D2, adds its project entries and D1 theme aliases, and updates this plan. D1 source files remain unchanged. The Release x64 build and launch succeeded, but the campaign screen could not be opened or visually inspected because the available desktop automation denies access to the SFML window.
