#include "..\third_party\doctest\doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/Traversal.h"
#include "../engine/Graph.h"
#include "../engine/Validator.h"

namespace
{
    // Adds count vertices with the label "v" and zero coordinates.
    void addVertices(Graph* g, int count)
    {
        for (int i = 0; i < count; ++i)
        {
            g->addVertex("v", i, 0);
        }
    }

    // Counts events of one type in a log.
    int countEvents(const AlgoEventArray& log, int type)
    {
        int count = 0;
        for (int i = 0; i < log.size(); ++i)
        {
            if (log.get(i).type == type)
            {
                ++count;
            }
        }
        return count;
    }
}

// ---------------------------------------------------------------- BFS

TEST_CASE("BFS: path 0-1-2-3 reaches all vertices with correct level and parent")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, &log);
    bfs.run();

    CHECK(bfs.isFinished() == true);
    CHECK(bfs.reachableCount() == 4);
    CHECK(bfs.levelOf(0) == 0);
    CHECK(bfs.levelOf(3) == 3);
    CHECK(bfs.parentOf(2) == 1);
    CHECK(bfs.parentOf(0) == kNull);

    Validator validator;
    CHECK(validator.checkTraversal(&g, &state.visited, &state.parent, 0) == true); // Phase 14 check
}

TEST_CASE("BFS: disconnected graph reaches only the source's component")
{
    Graph g;
    g.init(5, false);
    addVertices(&g, 5);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(3, 4, 1, 0);

    AlgoState state;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, nullptr);
    bfs.run();

    CHECK(bfs.reachableCount() == 3);
    CHECK(bfs.levelOf(3) == kNull);
    CHECK(bfs.levelOf(4) == kNull);
    CHECK(countComponents(&g) == 2);

    Validator validator;
    CHECK(validator.checkTraversal(&g, &state.visited, &state.parent, 0) == true); // Phase 14 check
}

TEST_CASE("BFS: single vertex with no edges reaches only itself")
{
    Graph g;
    g.init(1, false);
    addVertices(&g, 1);

    AlgoState state;
    AlgoEventArray log;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, &log);
    bfs.run();

    CHECK(bfs.reachableCount() == 1);
    CHECK(bfs.levelOf(0) == 0);
    CHECK(log.size() > 0);
    CHECK(countComponents(&g) == 1);
    CHECK(hasUndirectedCycle(&g) == false);

    Validator validator;
    CHECK(validator.checkTraversal(&g, &state.visited, &state.parent, 0) == true); // Phase 14 check
}

TEST_CASE("BFS: directed edges are followed only in their direction")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);

    AlgoState fromTwo;
    BfsTraversal fromTwoBfs;
    fromTwoBfs.init(&g, 2, &fromTwo, nullptr);
    fromTwoBfs.run();
    CHECK(fromTwoBfs.reachableCount() == 1);
    CHECK(fromTwoBfs.levelOf(0) == kNull);
    CHECK(fromTwoBfs.levelOf(1) == kNull);

    AlgoState fromZero;
    BfsTraversal fromZeroBfs;
    fromZeroBfs.init(&g, 0, &fromZero, nullptr);
    fromZeroBfs.run();
    CHECK(fromZeroBfs.reachableCount() == 3);
    CHECK(fromZeroBfs.levelOf(2) == 2);

    Validator validator;
    CHECK(validator.checkTraversal(&g, &fromTwo.visited, &fromTwo.parent, 2) == true); // Phase 14 check
    CHECK(validator.checkTraversal(&g, &fromZero.visited, &fromZero.parent, 0) == true); // Phase 14 check
}

TEST_CASE("BFS: step by step performs work, then returns false with the queue fully dequeued")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, &log);

    int steps = 0;
    while (bfs.step())
    {
        ++steps;
    }

    CHECK(steps > 0);
    CHECK(bfs.isFinished() == true);
    CHECK(bfs.queueHead() == state.queue.size());
    CHECK(bfs.step() == false);
    CHECK(countEvents(log, EventType::POP) == 4);
    REQUIRE(log.size() > 0);
    CHECK(log.get(0).type == EventType::PUSH);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);
}

TEST_CASE("BFS: each reachable vertex is visited exactly once")
{
    // Edges: 0-1, 0-2, 1-2, 2-3, a self loop on 3, and a parallel copy of 0-1.
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 2, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);
    g.addEdge(3, 3, 1, 0);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, &log);
    bfs.run();

    // The source is announced by PUSH, every other reached vertex by one VISIT.
    CHECK(bfs.reachableCount() == 4);
    CHECK(countEvents(log, EventType::VISIT) + 1 == bfs.reachableCount());

    int counts[4];
    for (int v = 0; v < 4; ++v)
    {
        counts[v] = 0;
    }
    for (int i = 0; i < log.size(); ++i)
    {
        AlgoEvent ev = log.get(i);
        if (ev.type == EventType::VISIT)
        {
            counts[ev.vertex] = counts[ev.vertex] + 1;
        }
    }
    CHECK(counts[0] == 0);
    for (int v = 1; v < 4; ++v)
    {
        CHECK(counts[v] == 1);
    }

    Validator validator;
    CHECK(validator.checkTraversal(&g, &state.visited, &state.parent, 0) == true); // Phase 14 check
}

TEST_CASE("BFS: nullptr log does not crash")
{
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);

    AlgoState state;
    BfsTraversal bfs;
    bfs.init(&g, 0, &state, nullptr);
    bfs.run();

    CHECK(bfs.reachableCount() == 3);
}

TEST_CASE("BFS: invalid source finishes immediately")
{
    Graph g;
    g.init(2, false);
    addVertices(&g, 2);

    AlgoState state;
    BfsTraversal bfs;
    bfs.init(&g, 7, &state, nullptr);

    CHECK(bfs.isFinished() == true);
    CHECK(bfs.reachableCount() == 0);
    CHECK(bfs.step() == false);
}

// ---------------------------------------------------------------- DFS

TEST_CASE("DFS: path 0-1-2-3 discovers vertices in order")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    DfsTraversal dfs;
    dfs.init(&g, 0, &state, &log);
    dfs.run();

    CHECK(dfs.isFinished() == true);
    CHECK(dfs.discoveryOf(0) == 0);
    CHECK(dfs.discoveryOf(1) == 1);
    CHECK(dfs.discoveryOf(2) == 2);
    CHECK(dfs.discoveryOf(3) == 3);
    CHECK(dfs.parentOf(3) == 2);
    CHECK(dfs.parentOf(0) == kNull);
    CHECK(countEvents(log, EventType::VISIT) == 4);
    CHECK(countEvents(log, EventType::POP) == 4);
}

TEST_CASE("DFS: vertices in another component are not discovered")
{
    Graph g;
    g.init(5, false);
    addVertices(&g, 5);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(3, 4, 1, 0);

    AlgoState state;
    DfsTraversal dfs;
    dfs.init(&g, 0, &state, nullptr);
    dfs.run();

    CHECK(dfs.discoveryOf(2) == 2);
    CHECK(dfs.discoveryOf(3) == kNull);
    CHECK(dfs.discoveryOf(4) == kNull);
}

TEST_CASE("DFS: step by step ends with an empty stack and a DONE event")
{
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    DfsTraversal dfs;
    dfs.init(&g, 0, &state, &log);

    int steps = 0;
    while (dfs.step())
    {
        ++steps;
    }

    CHECK(steps > 0);
    CHECK(dfs.isFinished() == true);
    CHECK(dfs.step() == false);
    REQUIRE(log.size() > 0);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);
}

// ---------------------------------------------------------------- Components

TEST_CASE("Components: isolated vertices each count as their own component")
{
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);

    CHECK(countComponents(&g) == 3);
}

// ---------------------------------------------------------------- Cycle detection

TEST_CASE("Cycle: star tree has no undirected cycle and emits no CYCLE_FOUND")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 2, 1, 0);
    g.addEdge(0, 3, 1, 0);

    AlgoEventArray log;
    CHECK(hasUndirectedCycle(&g, &log) == false);
    CHECK(countEvents(log, EventType::CYCLE_FOUND) == 0);
}

TEST_CASE("Cycle: triangle has an undirected cycle and emits CYCLE_FOUND")
{
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 0, 1, 0);

    AlgoEventArray log;
    CHECK(hasUndirectedCycle(&g, &log) == true);
    REQUIRE(countEvents(log, EventType::CYCLE_FOUND) == 1);

    int foundEdge = kNull;
    for (int i = 0; i < log.size(); ++i)
    {
        AlgoEvent ev = log.get(i);
        if (ev.type == EventType::CYCLE_FOUND)
        {
            foundEdge = ev.edge;
        }
    }
    CHECK(g.edgeAt(foundEdge) != nullptr);
}

TEST_CASE("Cycle: a single edge is not a cycle (parent edge is skipped)")
{
    Graph g;
    g.init(2, false);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);

    CHECK(hasUndirectedCycle(&g) == false);
}

TEST_CASE("Cycle: two parallel edges between the same vertices form a cycle")
{
    Graph g;
    g.init(2, false);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 1, 2, 0);

    CHECK(hasUndirectedCycle(&g) == true);
}

TEST_CASE("Cycle: detection covers every component, not only the first")
{
    // Component one is the path 0-1. Component two is the triangle 2-3-4.
    Graph g;
    g.init(5, false);
    addVertices(&g, 5);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(2, 3, 1, 0);
    g.addEdge(3, 4, 1, 0);
    g.addEdge(4, 2, 1, 0);

    CHECK(hasUndirectedCycle(&g) == true);
}