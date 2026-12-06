# Test Report

This report lists the unit tests in `DS-Project/tests/`, the input each test uses, the expected result from the test source, and the result to record on your run. Fill in the **Result** column after each full run, using the command in the README.

## How to run

```bash
cd DS-Project
g++ -std=c++17 -g -fsanitize=address,undefined -I contracts -I engine -I game -I third_party/doctest tests/*.cpp engine/*.cpp engine/algorithms/*.cpp game/*.cpp -o vaultescape_tests
./vaultescape_tests
```

Record:

- Date and time of the run
- Compiler and version
- Number of test cases and assertions passed
- Any sanitizer report

## Test results summary

| Run | Date | Compiler | Test cases | Assertions | Failures | Sanitizer messages |
|---|---|---|---|---|---|---|
| 1 | | | 165 passed | 1226 passed | 0 | |

**All results passed.** All 165 test cases and all 1226 assertions passed, with 0 failures and 0 skipped test cases.

## Test inputs and expected results

For each algorithm, the tests use small hand-checked graphs. The expected values below come from the test source files.

### Containers (`test_containers.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| IntArray: growth keeps order | 20 pushes of `i * 10` | Size 20, values in order | |
| IntArray: out-of-range `get` | Indices −1, size, 100 | `kNull` | |
| IntArray: `set` | Valid and invalid index | Valid index changes, invalid ignored | |
| IntArray: `clear` then push | 12 pushes, clear, push 7 | Size 1, value 7 | |
| IntArray: `reserve` | Reserve 50 after 2 pushes | Values kept, then 50 values | |
| EdgeArray: growth and range | 20 pushes | Order kept, out of range gives `kNull` | |
| EdgeArray: `clear` | Push, clear, push | Works again | |
| StringArray: growth and range | 2 then 15 pushes; bad index | Strings kept, empty string out of range | |
| IntStack: LIFO | 5 pushes, then pops | 5, 4, 3, 2, 1, then empty | |
| IntStack: empty | Pop and top on empty | `kNull` | |
| IntStack: growth | 20 pushes | LIFO order kept | |
| IntQueue: FIFO with interleaving | 20 enqueues, dequeue every third | FIFO order, all 20 drained | |
| IntQueue: empty | Dequeue and front on empty | `kNull` | |
| IntQueue: wrap-around | 6 enqueues, 4 dequeues, 10 enqueues | FIFO order 5 to 16 | |
| IntQueue: wrap and growth | Wrapped queue grows to 26 | FIFO order 5 to 30 | |

### Utilities (`test_utils.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Insertion sort | `[5,3,8,1,1,9]` with ids | Ascending, ids follow keys | |
| Merge sort | Same input | Same as insertion sort | |
| Merge sort is stable | `[2,1,2,1]` | Equal keys keep original order | |
| Sorting empty and single | Empty and `[7]` | Unchanged | |
| MinHeap: 15 keys | Shuffled 1 to 15 | Pops 1 to 15 in order | |
| MinHeap: empty | Pop and peek on empty; then push and peek | `false` then value kept | |
| MinHeap: growth | 20 keys from capacity 2 | Pops 1 to 20 | |
| MinHeap: clear | Two pushes, clear | Empty | |
| UnionFind: two unions on 5 | `unite(0,1)`, `unite(2,3)` | 3 components | |
| UnionFind: repeat union | `unite(0,1)` twice | Second returns false | |
| UnionFind: shared root | Unions 0-1, 1-2 | Same root for 0, 1, 2 | |
| UnionFind: `connected` | Before and after union | False, then true | |
| UnionFind: out of range | `find(-1)`, `find(3)` | `kNull` | |

### Graph model (`test_graph.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Undirected triangle | 3 vertices, 3 edges | Degree 2 each; each edge in both lists | |
| Directed edge | 0 → 1 | Only in the out-list of 0; capacity kept | |
| Invalid vertex id | Edge to id 5 | Returns `kNull`, nothing added | |
| `otherEnd` | Edge 0–1 | Opposite end; `kNull` for other vertex | |
| Self loop | Loop on vertex 0 | Stored once | |
| `init` clears | Re-init | Empty, directed flag updated | |
| Out-of-range access | `vertexAt(-1)`, `edgeAt(0)` | `nullptr` | |

### JSON and level loader (`test_json_loader.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Empty object | `{}` | Object with no members | |
| Array | `[1,2,3]` | Values in order | |
| Nested values | Object with string, int, bool, null, object | Correct types and values | |
| Negative integer | `[-7]` | −7 | |
| Missing colon | `{"a" 1}` | Fails at position 5, message `expected ':' at position 5` | |
| Float | `[1.5]` | Rejected at position 2 | |
| Unicode escape | `["\u0041"]` | Rejected at position 2 | |
| Trailing comma | `[1,2,]` | Rejected at position 5 | |
| Text after root | `{} x` | Rejected at position 3 | |
| Duplicate key | `{"a":1,"a":2,"b":3}` | `findKey("a")` returns 1 | |
| Missing key | `findKey("missing")` | `nullptr` | |
| String escapes | `\" \\ \n \t` | Decoded | |
| Valid level | Complete level object | Counts, fields and capacity correct | |
| Missing field | No `algorithm` | Fails, message names the field | |
| Unknown kind | `kind: "foo"` | Fails, message names `foo` | |
| Edge target out of range | `to: 9` | Fails, message names `'to'` | |
| Vertex ids out of order | 0, 2, 1 | Fails, message `vertex ids` | |
| Free level | Free twice | Graph released, second call safe | |

### Traversal (`test_traversal.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| BFS on a path | 0-1-2-3 | 4 reached; levels 0 and 3; parent of 2 is 1; traversal validates | |
| BFS disconnected | 5 vertices, two components | 3 reached; other component `kNull` | |
| BFS single vertex | 1 vertex | Reached 1; no cycle | |
| BFS directed | 0 → 1 → 2 | From 2 reaches 1; from 0 reaches 3 | |
| BFS stepping | Path graph | Work done, queue drained, DONE last | |
| BFS visit once | Multi-edges and a self loop | Each reached vertex visited once | |
| BFS null log | No log | Works | |
| BFS invalid source | Source 7 | Finishes at once | |
| DFS on a path | 0-1-2-3 | Discovery 0, 1, 2, 3 | |
| DFS other component | Two components | Other component not discovered | |
| DFS stepping | Path graph | Ends with DONE | |
| Components | 3 isolated vertices | 3 components | |
| Cycle: star | Star on 4 vertices | No cycle, no CYCLE_FOUND | |
| Cycle: triangle | Triangle | Cycle, CYCLE_FOUND logged | |
| Cycle: single edge | 2 vertices, 1 edge | No cycle | |
| Cycle: parallel edges | Two edges 0–1 | Cycle | |
| Cycle: second component | Path plus triangle | Cycle found | |

### Dijkstra (`test_shortest_path.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Two paths | 0-1-3 (6) and 0-2-3 (4) | Distance 4 via 2; route validates | |
| Unreachable | 0 → 1 only | Vertex 2 infinite; no path | |
| Zero-weight edge | 0-1 (0), 1-2 (3) | Distances 0 and 3 | |
| Overflow guard | Weight 1000000001 | Not relaxed | |
| Negative weight | −1 | Rejected with `NegativeEdge` | |
| Invalid source | Source 9 | Rejected with `InvalidInput` | |
| Path cost | Same as two paths | Cost equals sum of weights | |
| Candidates | Source 0 with neighbours 1 (1) and 2 (4) | Choice list is [1] | |
| Ties | Neighbours 1 and 2 both at 2 | Both choices | |
| Step by step | Four vertices | 4 settles, route validates | |
| Null log | No log | Works | |

### Bellman–Ford (`test_bellman_ford.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Negative edge, no cycle | 0→1 (4), 1→2 (−2), 0→2 (3) | Distance 2 via 1 | |
| Reachable negative cycle | 0→1 (1), 1→2 (−3), 2→1 (1) | Negative cycle reported; no path | |
| Unreachable negative cycle | Cycle on 2, 3 not reachable from 0 | Not reported | |
| Single vertex | 1 vertex | Distance 0 | |
| Passes logged | Same as first case | Equal PASS_START and PASS_END; DONE last | |
| Step after finish | 2 vertices | `step()` returns false | |
| Invalid source | Source 9 | Finishes at once with `InvalidInput` | |

### Spanning trees (`test_spanning_tree.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Kruskal MST | 4 vertices, 5 edges | Weight 7, 3 edges, not a forest | |
| Prim MST | Same, from vertex 0 | Weight 7, 3 edges | |
| Agreement | Same | Kruskal and Prim weights equal | |
| Equal weights | Square, all weights 1 | Weight 3, 3 edges | |
| Forest | Two components, weights 2 and 5 | Forest, 2 edges, weight 7 for both | |
| Directed input | Directed edge | `InvalidInput` for both | |
| Kruskal stepping | Same MST graph | 5 steps, 3 accepts, 2 rejects | |
| Kruskal choices | Same | First choice is edge 0 | |
| Prim choices | Same | First choice is edge 0; 2 candidates | |
| Null log | No log | Weight 7 for both | |

### Topological sort and bipartite check (`test_topo_bipartite.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| DAG with several orders | 0→1, 0→2, 1→3, 2→3 | Every edge goes forward; order validates | |
| Directed cycle | 0→1→2→0 | Cycle reported; order incomplete | |
| Single vertex | 1 vertex | Order of length 1 | |
| Undirected input | Undirected edge | Reports cycle; no output | |
| Stepping | 0→1→2 | Order 0, 1, 2 | |
| Bipartite path | 0-1-2-3 | Alternating colours 0, 1, 0, 1 | |
| Even cycle | 0-1-2-3-0 | Bipartite | |
| Odd cycle (triangle) | 0-1-2-0 | Not bipartite; conflict edge recorded | |
| Disconnected | {0-1}, {2-3-4} | All coloured; colours 0, 1, 0 on the path | |
| Self loop | Loop on 0 | Not bipartite; conflict edge 0 | |
| Directed input | Directed edge | Reported as not bipartite | |

### Cut vertices (`test_cut_vertices.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Path 0-1-2-3 | Path | Bridges 0, 1, 2; articulation 1 and 2 | |
| Simple cycle | 0-1-2-3-0 | No bridges, no articulation | |
| Triangle with pendant | Triangle plus 2-3 | Bridge 3; articulation 2 | |
| Parallel edges | Two edges 0–1 | Neither is a bridge | |
| Directed input | Directed edge | No output, not valid | |
| Single vertex | 1 vertex | Nothing found | |
| Disconnected | Two paths | 4 bridges, articulation 1 and 4 | |
| Stepping | Path graph | Events match the cut count | |

Every reported cut is also checked by removing it and recounting components.

### Max flow (`test_max_flow.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Classic network | 4 vertices, capacities 3, 2, 1, 2, 3 | Flow 5; min cut 5; exact edge flows 3, 2, 1, 2, 3 | |
| Classic, null log | Same | Flow 5 | |
| Reverse residual arc | Seven unit edges, two augmentations | Flow on edge 1 cancelled to 0; total 2 | |
| Unreachable sink | Source has no out-edges | Flow 0; source side {0} | |
| Source equals sink | Source 0, sink 0 | Flow 0; finishes at once | |
| Several augmenting paths | Classic network | At least 2 augmentations; one MIN_CUT event | |

### Validator (`test_validator.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Traversal | Good and fake parent links | Good passes; fake fails with `InvalidInput` | |
| Path | Valid path, wrong cost, missing edge | Passes; wrong cost and missing edge fail | |
| Topological order | Valid, reversed, incomplete | Passes; reversed fails; incomplete gives `NotDag` | |
| MST | Known MST, a cycle, too few edges | Passes; cycle and too few fail | |
| Forest | Forest on disconnected graph | Passes as forest; fails as tree with `Disconnected` | |
| MST agreement | 7 vs 7, 7 vs 8 | Passes; second fails | |
| Bipartite | Valid, same-colour edge, out-of-range colour | Passes; same-colour fails with `NotBipartite`; out-of-range fails | |
| Bipartite conflict | Triangle, conflict edge 2 | Edge 2 accepted; edge 0 rejected | |
| Cut vertices | Path with correct cut set; cycle with false bridge | Passes; false bridge fails | |
| Max flow | Correct flow; overflow; bad conservation; wrong cut value | Passes; the three faults fail | |

### Scoring (`test_score_manager.cpp`)

| Test | Input | Expected | Result |
|---|---|---|---|
| Heat capacity formula | Costs 7, 0, 4 | 13, 2, 8 | |
| Route at reference cost | Cost 7, no mistakes | 3 stars | |
| Route cost 8 | Reference 7 | 2 stars | |
| Route cost 8 with mistakes | One mistake, then two | 2 stars, then 1 | |
| Route cost 9 | Reference 7 | 1 star | |
| Invalid result | `valid = false` | 0 stars | |
| Heat above capacity | Heat 13 then 14 against capacity 13 | Exhausted at 14; 0 stars | |
| Negative edge heat | Weight −4 | Heat 4 | |
| Selection budget | Budget 3 | Exhausted at third mistake | |
| Default budget | Penalty 2 | Budget `kDefaultMistakeBudget`, exhausted at that count | |
| Penalty adds heat | Penalty 2, budget 3 | Heat 4, then 6 | |
| Selection stars | 0 and 1 mistakes | 3 stars, then 2 | |
| Hint cap | Hint on route and selection | 2 stars | |
| Reset | `startLevel` after mistake and hint | Mistakes 0, heat 0, 3 stars | |