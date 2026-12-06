# Architecture and GUI

This document describes how the project is divided into layers, what each module does, the path a player action takes through the code, and the screens the player sees.

## Layers

Code depends in one direction only:

```
gui/  →  game/  →  engine/  →  contracts/
```

- **contracts/** holds plain data types and int constants that every other layer uses. It has no logic and no SFML.
- **engine/** holds the graph, the level loader, the JSON parser, the algorithms, and the validator. It has no SFML and no knowledge of the GUI.
- **game/** holds the level campaign (`LevelManager`), scoring (`ScoreManager`), and the bridge between the GUI and the algorithms (`GameSession`). It has no SFML.
- **gui/** holds the window, screens, widgets, and drawing. It is the only layer that includes SFML headers.

Algorithms never draw, print, or sleep. They update their state and write events. The GUI decides how the events look.

The project uses SFML 2.6. Any SFML 2.6.x release can be used; the build commands in the README are written for SFML 2.6.1.

## Project structure

```
DS-Project/
├── contracts/     Types.h, Util.h, Containers.h, AlgoEvent.h, AlgoEventArray.h,
│                  AlgoState.h, AlgoResult.h, PlayerAction.h, ActionResult.h, LevelSchema.md
├── engine/        Graph, Json, LevelLoader, MinHeap, Sorting, UnionFind, Validator
│   └── algorithms/ Traversal, Bipartite, ShortestPath, BellmanFord, SpanningTree,
│                  TopoSort, CutVertices, MaxFlow
├── game/          LevelManager, ScoreManager, GameSession
├── gui/           main_gui.cpp, UIManager, AppContext, Assets, Theme, Renderer,
│   │              StatePanel, AnimationController, MissionCatalog, HowToPlay, EventText, TextFit
│   ├── widgets/   Button, NineSlice, Toolbar, Hud, EventLogPanel, LevelBanner,
│   │              HowToPlayOverlay, LegendPanel
│   └── screens/   MainMenu, CampaignMap, BriefingScreen, LevelScreen, ResultScreen
├── levels/        act1.json ... act5.json, GUIDE.md
├── tests/         doctest unit tests (one file per algorithm or module)
├── assets/        fonts and images
└── third_party/doctest/
```

## Contracts

These types are the interface between layers. They are plain structs and int constants, not classes with behaviour.

| Type | Purpose |
|---|---|
| `Point`, `IntPair` | Simple coordinate and pair structs (no `std::pair`) |
| `AlgoEvent` | One step record: type, vertex, edge, other, value, aux |
| `AlgoEventArray` | Growable log of `AlgoEvent`. An algorithm writes to it when given a non-null pointer |
| `AlgoState` | Read-only picture of progress for the GUI: queue, stack, visited, distance, parent, colour, frontier, accepted edges, flow, cut results |
| `AlgoResult` | Final output: cost, edges, order, colours, cut sets, flow value, validity and reason |
| `PlayerAction` | One player input: kind, vertex, edge, choice |
| `ActionResult` | What `GameSession::apply` returns: accepted flag, HUD status, heat, mistakes, stars, event log |

Event types, action kinds, mission kinds and algorithm names are `inline const int` values in namespaces. The project does not use `enum`.

## Engine

### Graph model

`Graph` stores `GraphVertex` and `GraphEdge` values in arrays, plus one `EdgeArray` of edge ids per vertex. Undirected edges appear in both endpoints' lists. Directed edges appear only in the `from` list. Edmonds–Karp builds its residual arcs inside its own class, so the stored graph is never changed.

### Algorithms as step machines

Every algorithm follows the same shape:

- `init(...)` sets up the state for a start vertex or edge set.
- `bool step()` performs one meaningful change and returns `false` when finished.
- `void run()` calls `step()` until it finishes.
- Selection missions add `bestChoices(...)` and `applyChoice(...)`, which the GUI uses for clicks.

No stepping code recurses. Progress lives in member variables, so the GUI can pause between steps.

### Route heat and path edges

Dijkstra and Bellman–Ford return the edges of the final route through `pathEdgesTo`. Only those edges add to route heat. Edges relaxed during the search add nothing. For a negative edge on the route, the absolute value of its weight is added (D2, D3). The algorithmic weights themselves are never changed.

### Spanning trees

On a disconnected graph, Kruskal and Prim both return a minimum spanning forest, one tree per component. `isForest` reports this, and `Validator::checkMst` accepts a forest only when the forest flag is set (D7).

### Validation

`Validator` checks each algorithm's output using only the graph and the result arrays. It never reads the algorithm's internal state. The checks are listed in `A_test_report.md` and in the specification section 7.1.

### Negative cycles

The campaign contains no reachable negative cycle. The Bellman–Ford negative-cycle branch is verified by the unit tests in `test_bellman_ford.cpp` (D8).

### Level loading

`LevelLoader` parses a level file with the project's own `JsonParser`. It builds the `Graph`, checks ids, and maps the kind and algorithm names to int constants. `LevelManager::loadAll` loads all five act files, checks that each act holds exactly two missions, and recomputes the reference cost of each route mission. A mismatch with `expectedCost` stops the game from starting, so a bad level file cannot reach the player.

## Game

### LevelManager

Owns the ten `LevelData` entries and their graphs. Tracks which levels are completed in memory. A level is unlocked when every earlier level is completed. Completion is not saved between runs; there is no save file, because the specification does not require one (D9).

### ScoreManager

Tracks heat and mistakes, and works out stars.

- **Route levels (2.1, 2.2):** heat is the sum of the absolute weights of the final route's edges. The budget is `ceil(1.5 × reference) + 2`.
- **All other levels:** each wrong choice adds the level's `mistakePenalty` (1 in every campaign level) to heat and one to the mistake count. The budget is `mistakeBudget` from the level file, default 7 (D6).

Star rules are as listed in the README. A hint caps stars at 2 (D10).

### GameSession

The single entry point for the GUI. It:

- starts a level and creates the algorithm for its `algorithm` field;
- turns each `PlayerAction` into an algorithm call (`step`, `run`, `applyChoice`, `Choose` for questions);
- counts a click as a mistake only when it is on the right kind of element and is not a legal move;
- for identification missions (5.1, 5.2), runs the algorithm silently once to produce the answer key, then accepts marks against it;
- caps stars at 1 when Step or Run is used on identification missions (D4);
- answers a Hint action with the legal choices for the current step and caps stars at 2 (D10);
- validates the finished result and reports stars and completion.

`apply` returns an `ActionResult` whose event pointer refers to the session's log. The GUI reads the log before the next call.

## GUI

### Screens

| Screen | Contents |
|---|---|
| Main menu | Start campaign, instructions, exit |
| Campaign map | Five acts, two missions per act, status, best stars, debug unlock |
| Briefing | Mission title, algorithm, objective, enter mission, how to play |
| Level | Graph canvas, state panel, event log, HUD, guidance line, toolbar (Run, Step, Restart, Hint), tutorial overlay |
| Result | Outcome, stars, heat, mistakes, reference answer, replay or campaign |

`UIManager` owns the screens. A screen asks for a change with `requestScreen`, and the change happens between frames, so a screen is never deleted while it is handling an event.

### Level screen flow

For one player action, the path is:

1. `LevelScreen::handleEvent` maps the mouse click to a vertex or edge. `handleCanvasClick` checks which kind of element the current mission accepts.
2. `GameSession::apply` calls the algorithm (`applyChoice`, `step`, `run`) and returns an `ActionResult`.
3. `afterAction` adds the new events to the event log and refreshes the HUD, the guidance line, the question panel, and the canvas.
4. `refreshState` draws the canvas from the session state. For 5.1 and 5.2 it draws a copy of the state with the player's correct marks added, so marks stay visible while the algorithm steps.
5. When the session reports the level finished, the result screen opens after a short pause.

Run, Step and Hint use the same path. Hint does not advance the algorithm; it returns the legal choices as a message. Run schedules `AnimationController::update`, which calls Step each interval.

### Drawing

`Renderer` draws the graph. Colours follow the specification:

| Colour | Meaning |
|---|---|
| Grey | Unused |
| Blue | A choice the player may click now |
| Teal | Visited or settled |
| Gold | Current vertex or edge |
| Green | Accepted, or part of the result |
| Red | Rejected (shown briefly as a mistake) |

Each colour also has a text label on the graph (UNUSED, FRONTIER, VISITED, CURRENT, ACCEPTED, EDGE, SELECTED), so colour is never the only cue.

`StatePanel` shows the live structure for the current mission: the queue or stack, the distance table, accepted edges, colour counts, the Kahn ready list, discovery numbers, or flow per street.

`EventText` turns each `AlgoEvent` into a sentence for the event log.

### Tutorial

`HowToPlay` holds the tutorial steps for each mission as static text. `HowToPlayOverlay` shows one step at a time, highlights the element the step describes, and freezes the level while it is open. The highlight is chosen from the step's `HighlightKind`: canvas, a district, the Run, Step or Restart button, the state panel, the event log, or the HUD.

The overlay opens the first time a mission is entered. The briefing's HOW TO PLAY button opens it on demand, and `H` reopens it during a level.

### Assets and layout

`Assets` loads the font and textures once at start-up. `Theme` holds every colour, size and asset path, so the look can be changed in one place. The layout uses the D1 visual language for the menus and banners.

Text that might overflow uses `TextFit`, which wraps the text and reduces its size, within limits, until it fits its box.

## Deviations from the specification

- The specification describes a full event-sourcing architecture. The project uses a simpler design: each algorithm writes a log that `GameSession` returns, which the specification allows.
- Edmonds–Karp residual arcs are built inside the algorithm class. The specification puts residual graphs in `MaxFlow`, which is what happens.
- `LegendPanel` is compiled but not shown by the current level screen.
- The Kruskal and Prim graph candidates are drawn in blue. Traversal, Dijkstra and Kahn draw blue districts. Kruskal and Prim also show their candidates in blue streets, so each mission has the same click cue.
- Step or Run on 5.1 and 5.2 caps the result at 1 star. This is an addition to the specification, agreed as D4.

## Known gaps

- Campaign completion is kept only for the current run (D9).
- The GUI has not been checked by a full playthrough of all ten missions.