# Algorithms and Complexity

This document describes each algorithm in `DS-Project/engine/algorithms/`, the correctness rule it relies on, and its time and space cost. V is the number of vertices and E is the number of edges.

## Assumptions used for every bound

- The graph is stored as adjacency lists (`Graph`, with one `EdgeArray` per vertex). Scanning the neighbours of all vertices costs O(V + E).
- Priority queues are the project's own binary min-heap (`MinHeap`), with lazy deletion. There is no decrease-key operation.
- Union-Find uses path compression and union by rank.
- Sorting for Kruskal is the project's own merge sort (`Sorting.cpp`).
- No recursion is used in any stepping code. Each algorithm keeps its progress in member variables, so the GUI can pause between steps.
- Costs quoted for interactive play are per click or per step. Costs quoted for `run()` are for the whole algorithm.

## Summary

| Algorithm | File | Problem solved | Time | Space | Notes |
|---|---|---|---|---|---|
| BFS | `Traversal.cpp` | Layered traversal, shortest path in edge count | O(V + E) | O(V) | Queue is `IntQueue` |
| DFS | `Traversal.cpp` | Depth-first traversal | O(V + E) | O(V) | Explicit `IntStack`, no recursion |
| Components | `Traversal.cpp` | Connected components | O(V + E) | O(V) | Uses BFS from each unseen vertex |
| Cycle detection | `Traversal.cpp` | Undirected cycle | O(V + E) | O(V) | Skips the parent edge by edge id |
| Dijkstra | `ShortestPath.cpp` | Single-source shortest paths, non-negative weights | O((V + E) log V) | O(V + E) | Lazy deletion on the heap |
| Bellman–Ford | `BellmanFord.cpp` | Single-source shortest paths, negative weights | O(V · E) | O(V + E) | Stops early when a pass changes nothing |
| Kruskal | `SpanningTree.cpp` | Minimum spanning forest | O(E log E) | O(V + E) | Merge sort, then Union-Find |
| Prim | `SpanningTree.cpp` | Minimum spanning forest | O(E log V) | O(V + E) | Lazy heap of crossing edges |
| Kahn | `TopoSort.cpp` | Topological order, detects directed cycles | O(V + E) | O(V + E) | Ready list is an `IntQueue` |
| Bipartite | `Bipartite.cpp` | Two-colouring, conflict witness | O(V + E) | O(V) | BFS from each uncoloured vertex |
| Cut vertices | `CutVertices.cpp` | Bridges and articulation points | O(V + E) | O(V + E) | Tarjan low-link, iterative DFS |
| Edmonds–Karp | `MaxFlow.cpp` | Maximum flow, min cut | O(V · E²) | O(V + E) | Residual arcs stored explicitly |

## Traversal: BFS, DFS, components, cycle detection

**Correctness.** BFS visits vertices in order of edge distance from the source, so the distance recorded for each vertex is the minimum number of edges. This holds only when all edges count the same, so BFS is used only in unweighted missions (1.2). DFS visits every vertex reachable from the source, and records discovery order and parent links.

**Interaction.** In BFS, a legal click dequeues the front of the queue and expands all of its neighbours at once. In DFS, a legal click discovers one unvisited neighbour of the top of the stack. Dead ends are popped automatically, so the player always has a legal move until the search finishes.

**Cycle detection.** A DFS over an undirected graph finds a cycle when it reaches a visited vertex through an edge that is not the parent edge. Matching by edge id, not by parent vertex, makes parallel edges count as a cycle.

## Dijkstra

**Correctness.** With non-negative weights, the vertex with the smallest tentative distance is final when it is settled. Relaxing its outgoing edges keeps the invariant. Negative weights break this, so `init` rejects them with `Reason::NegativeEdge`.

**Cost.** Each edge pushes at most one heap entry, so the heap holds at most E + 1 items and each operation costs O(log E) = O(log V). The total is O((V + E) log V).

**Interaction.** `bestChoices` scans all V vertices to find the smallest tentative distance. A click therefore costs O(V) in addition to the heap work.

## Bellman–Ford

**Correctness.** A shortest path has at most V − 1 edges, so V − 1 passes over every arc are enough to settle all distances when there is no negative cycle. A further pass that still relaxes an arc proves a negative cycle reachable from the source. Only vertices reached from the source are relaxed, so an unreachable negative cycle is not reported.

**Early exit.** A pass that changes no distance ends the algorithm, which makes the typical case much faster than O(V · E).

**Heat.** The algorithmic weights are never changed. Gameplay heat uses the absolute value of each relaxed weight, which is tracked separately from the algorithm.

## Kruskal

**Correctness.** Taking the cheapest edge that joins two different components is safe, and Union-Find detects the edges that would close a cycle.

**Cost.** Sorting the E edges costs O(E log E). Each union-find operation is effectively constant time, so the whole run costs O(E log E).

**Interaction.** Each click moves the chosen edge to the cursor position, which costs O(E) in the worst case. `bestChoices` scans forward to the first edge that joins two components, which costs O(E) too. The interactive path is therefore O(E) per click.

**Disconnected graphs.** The result is a minimum spanning forest. `isForest` reports this when more than one component remains.

## Prim

**Correctness.** The cheapest edge that leaves the current tree is safe to add.

**Cost.** Each vertex, when it joins the tree, pushes its incident edges that lead outside it. Every edge is pushed at most twice, so the heap holds at most 2E entries and the total is O(E log E) = O(E log V). Stale entries, whose target has already joined, are skipped when popped.

**Disconnected graphs.** When the current tree has no crossing edges left, Prim starts a new tree at the next unvisited vertex, which gives a minimum spanning forest.

## Kahn topological sort

**Correctness.** A vertex with in-degree zero can be placed next, because no unplaced vertex must come before it. Each placement reduces the in-degree of its successors. If some vertices are never placed, they lie on a directed cycle, so no topological order exists.

**Interaction.** Any ready vertex may be placed, so the player can choose among them. The order is valid for any choice.

## Bipartite check

**Correctness.** A graph is bipartite if and only if BFS two-colouring never finds an edge whose ends share a colour. When it finds one, that edge is a witness that the graph has an odd cycle.

**Self loops.** A self loop joins a vertex to itself, so its ends always share a colour and the check reports it.

## Cut vertices: bridges and articulation points

**Correctness.** Tarjan's low-link method. For a DFS tree with discovery times `disc` and low-link values `low`, a tree edge (p, u) is a bridge when `low[u] > disc[p]`. A non-root vertex p is an articulation point when some child u has `low[u] >= disc[p]`. A DFS root is an articulation point when it has at least two children.

**Implementation.** The DFS is iterative: `IntStack` holds the path and `m_nextEdge` is a per-vertex cursor. Parent edges are skipped by edge id, so parallel edges are not mistaken for bridges.

**Validation cost.** `Validator::checkCutVertices` checks each reported cut by deleting it and recounting components, which costs O((V + E)) per cut. Its total is O((V + E) · (A + B)), where A and B are the numbers of articulation points and bridges. That is acceptable for the small campaign graphs, and the check is not run during play.

## Edmonds–Karp

**Correctness.** Augmenting along a shortest residual path in edge count ensures termination. The residual graph contains a reverse arc for every edge, so flow can be cancelled. When no augmenting path remains, the set of vertices reachable from the source in the residual graph gives a minimum cut, and the max-flow value equals its capacity.

**Cost.** Each augmentation is a BFS costing O(V + E). Edmonds–Karp performs O(V · E) augmentations, so the total is O(V · E²).

**Layout.** Each original edge e becomes two arcs: the forward arc at index 2e and the reverse arc at 2e + 1. The reverse arc starts at capacity 0 and stores the flow on e.

**Identification.** For mission 5.2, the player marks the streets of the minimum cut. The answer key is produced by a silent run of the same solver, and the marks are checked with `Validator::checkMaxFlow`.

## Stepping and memory

- Every algorithm writes its progress to `AlgoState` and appends `AlgoEvent` records to a log. The log is cleared at the start of each `GameSession::apply`, so memory per action is bounded by the work done in that action.
- A full `run()` on the campaign graphs (at most 7 vertices) produces only a few hundred events, which is well within the memory budget.