# Level guide

Level files are `levels/act1.json` to `levels/act5.json`. Each file is a JSON array with exactly two level objects, in mission order. The format is the schema in `contracts/LevelSchema.md`, with these limits from `engine/Json`: no floats, no unicode escapes, no comments, no trailing commas.

## How to add a level

1. Pick the act file. Missions 1 and 2 of an act are the only two slots, so a new level means changing the campaign layout in `game/LevelManager.cpp` (`kLevelCount`, `kMissionsPerAct`). Keep the id order `act.mission`, for example `"2.2"`.
2. Add an object with these fields: `id`, `title`, `kind` (`representation`, `selection`, `route`, `order`, `assign`, `flow`), `algorithm` (`traversal`, `dijkstra`, `bellman_ford`, `kruskal`, `prim`, `kahn`, `bipartite`, `cut_vertices`, `edmonds_karp`), `directed`, `source`, `target`, `mistakePenalty`, `expectedCost`, `vertices`, `edges`.
3. Vertex ids and edge ids are dense integers from 0 in array order. Every vertex needs `label`, `x`, `y`. Every edge needs `from`, `to`, `weight`, and `capacity` (use 0 unless the level is a flow level).
4. For a `route` level, `expectedCost` must equal the reference cost. `LevelManager::loadAll` runs the reference algorithm and rejects a mismatch.
5. Run the test binary (see below).

## Hand-checked reference values

| Level | Mission | Reference | Route used | Other route | Heat (sum of relaxed weights) | Budget |
|---|---|---|---|---|---|---|
| 1.1 Map the City | representation | degree of vertex 1 = 3 | n/a | n/a | n/a | selection budget 3 |
| 2.1 Fastest Escape | Dijkstra, route | 9 | 0 to 1 (3), 1 to 2 (3), 2 to 5 (3) | 0 to 1 to 3 to 5 = 13 | 3 + 3 + 4 + 3 = 13 | ceil(1.5 * 9) + 2 = 16 |
| 2.2 Toll Trap | Bellman-Ford, route | 10 | 0 to 1 (6), 1 to 2 (-2), 2 to 3 (6) | none | 6 + 2 + 6 = 14 | ceil(1.5 * 10) + 2 = 17 |

Notes on the hand checks:
- In 2.1, vertex 4 has no incoming edge, so it is never reached. Edges 3 to 1, 2 to 1, 5 to 2 never improve a distance, so they add no heat.
- In 2.2, vertex 4 is unreachable, so edge 4 to 3 never relaxes. Pass 2 changes nothing, which ends the search.
- Heat uses the absolute value of each relaxed weight. For 2.2 the negative edge adds 2.

Non-route levels have `expectedCost` 0 and are not compared at load.

## Mission modes

- Choice levels (`traversal`, `kruskal`, `prim`): the player sends `Choose` for the next decision. A wrong choice adds a mistake and is not applied.
- Representation (1.1): one `Choose` with the answer.
- Route, order, assign, flow, and cut levels: `Run` or `Step`. The result is checked by the validator.

## Verify with the test binary

Build and run from the project root, so `levels/` resolves:

```
g++ -std=c++17 -g -fsanitize=address,undefined -I contracts -I engine -I game -I third_party/doctest tests/*.cpp engine/*.cpp engine/algorithms/*.cpp game/*.cpp -o vaultescape_tests
./vaultescape_tests
```

`test_game_session.cpp` loads the whole campaign and plays all ten missions. A wrong `expectedCost` makes `loadAll` fail, so the test binary catches it.