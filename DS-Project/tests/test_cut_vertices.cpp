#include "../third_party/doctest/doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/CutVertices.h"
#include "../engine/algorithms/Traversal.h"
#include "../engine/Graph.h"
#include "../engine/Validator.h"

namespace
{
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

    // Maps an original vertex id to its id after vertex skipVertex is removed.
    int renumber(int v, int skipVertex)
    {
        if (skipVertex == kNull || v < skipVertex)
        {
            return v;
        }
        return v - 1;
    }

    // Builds an undirected graph from an edge list. skipEdge removes one edge id and skipVertex
    // removes one vertex (kNull removes nothing). Remaining vertices are renumbered to stay dense.
    void buildGraph(Graph* g, int vertexCount, const int (*edges)[2], int edgeCount,
        int skipEdge, int skipVertex)
    {
        int kept = vertexCount;
        if (skipVertex != kNull)
        {
            kept = vertexCount - 1;
        }
        g->init(kept, false);
        for (int v = 0; v < kept; ++v)
        {
            g->addVertex("v", v, 0);
        }
        for (int e = 0; e < edgeCount; ++e)
        {
            if (e == skipEdge)
            {
                continue;
            }
            int from = edges[e][0];
            int to = edges[e][1];
            if (from == skipVertex || to == skipVertex)
            {
                continue;
            }
            g->addEdge(renumber(from, skipVertex), renumber(to, skipVertex), 1, 0);
        }
    }

    // Returns the number of connected components after removing one edge or one vertex.
    int countAfterRemoval(int vertexCount, const int (*edges)[2], int edgeCount,
        int skipEdge, int skipVertex)
    {
        Graph g;
        buildGraph(&g, vertexCount, edges, edgeCount, skipEdge, skipVertex);
        return countComponents(&g);
    }

    // Copies the articulation points and bridges found by a finished CutFinder into the given arrays.
    void collectCuts(const CutFinder& finder, IntArray* articulation, IntArray* bridges)
    {
        articulation->clear();
        bridges->clear();
        for (int i = 0; i < finder.articulationCount(); ++i)
        {
            articulation->push(finder.articulationAt(i));
        }
        for (int i = 0; i < finder.bridgeCount(); ++i)
        {
            bridges->push(finder.bridgeAt(i));
        }
    }

    // Checks every reported bridge and articulation point by removal, and every other edge
    // by removal. baseComponents is the component count of the intact graph.
    void checkByRemoval(int vertexCount, const int (*edges)[2], int edgeCount,
        const CutFinder& finder, int baseComponents)
    {
        for (int i = 0; i < finder.bridgeCount(); ++i)
        {
            int e = finder.bridgeAt(i);
            CHECK(countAfterRemoval(vertexCount, edges, edgeCount, e, kNull) == baseComponents + 1);
        }
        for (int i = 0; i < finder.articulationCount(); ++i)
        {
            int v = finder.articulationAt(i);
            CHECK(countAfterRemoval(vertexCount, edges, edgeCount, kNull, v) > baseComponents);
        }
        for (int e = 0; e < edgeCount; ++e)
        {
            if (!finder.isBridge(e))
            {
                CHECK(countAfterRemoval(vertexCount, edges, edgeCount, e, kNull) == baseComponents);
            }
        }
    }
}

TEST_CASE("Cut: path 0-1-2-3 has three bridges and articulation vertices 1 and 2")
{
    const int edges[][2] = { { 0, 1 },{ 1, 2 },{ 2, 3 } };
    const int edgeCount = 3;
    Graph g;
    buildGraph(&g, 4, edges, edgeCount, kNull, kNull);

    AlgoState state;
    AlgoEventArray log;
    CutFinder finder;
    finder.init(&g, &state, &log);
    finder.run();

    CHECK(finder.isFinished() == true);
    CHECK(finder.isValid() == true);
    CHECK(finder.bridgeCount() == 3);
    CHECK(finder.isBridge(0) == true);
    CHECK(finder.isBridge(1) == true);
    CHECK(finder.isBridge(2) == true);
    CHECK(finder.articulationCount() == 2);
    CHECK(finder.isArticulation(0) == false);
    CHECK(finder.isArticulation(1) == true);
    CHECK(finder.isArticulation(2) == true);
    CHECK(finder.isArticulation(3) == false);
    CHECK(finder.discoveryOf(3) == 3);
    CHECK(finder.lowOf(3) == 3);
    CHECK(finder.lowOf(0) == 0);
    CHECK(countEvents(log, EventType::CUT_FOUND) == 5);
    checkByRemoval(4, edges, edgeCount, finder, countComponents(&g));

    IntArray articulation;
    IntArray bridges;
    collectCuts(finder, &articulation, &bridges);
    Validator validator;
    CHECK(validator.checkCutVertices(&g, &articulation, &bridges) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("Cut: simple cycle 0-1-2-3-0 has no bridges and no articulation points")
{
    const int edges[][2] = { { 0, 1 },{ 1, 2 },{ 2, 3 },{ 3, 0 } };
    const int edgeCount = 4;
    Graph g;
    buildGraph(&g, 4, edges, edgeCount, kNull, kNull);

    AlgoState state;
    CutFinder finder;
    finder.init(&g, &state, nullptr);
    finder.run();

    CHECK(finder.bridgeCount() == 0);
    CHECK(finder.articulationCount() == 0);
    CHECK(finder.lowOf(3) == 0);
    checkByRemoval(4, edges, edgeCount, finder, countComponents(&g));

    IntArray articulation;
    IntArray bridges;
    collectCuts(finder, &articulation, &bridges);
    Validator validator;
    CHECK(validator.checkCutVertices(&g, &articulation, &bridges) == true);
}

TEST_CASE("Cut: triangle with a pendant has bridge 2-3 and articulation vertex 2")
{
    const int edges[][2] = { { 0, 1 },{ 1, 2 },{ 2, 0 },{ 2, 3 } };
    const int edgeCount = 4;
    Graph g;
    buildGraph(&g, 4, edges, edgeCount, kNull, kNull);

    AlgoState state;
    CutFinder finder;
    finder.init(&g, &state, nullptr);
    finder.run();

    CHECK(finder.bridgeCount() == 1);
    CHECK(finder.bridgeAt(0) == 3);
    CHECK(finder.isBridge(0) == false);
    CHECK(finder.isBridge(1) == false);
    CHECK(finder.isBridge(2) == false);
    CHECK(finder.articulationCount() == 1);
    CHECK(finder.articulationAt(0) == 2);
    checkByRemoval(4, edges, edgeCount, finder, countComponents(&g));

    IntArray articulation;
    IntArray bridges;
    collectCuts(finder, &articulation, &bridges);
    Validator validator;
    CHECK(validator.checkCutVertices(&g, &articulation, &bridges) == true);
}

TEST_CASE("Cut: two parallel edges between 0 and 1 are not bridges")
{
    const int edges[][2] = { { 0, 1 },{ 0, 1 } };
    const int edgeCount = 2;
    Graph g;
    buildGraph(&g, 2, edges, edgeCount, kNull, kNull);

    AlgoState state;
    CutFinder finder;
    finder.init(&g, &state, nullptr);
    finder.run();

    CHECK(finder.isBridge(0) == false);
    CHECK(finder.isBridge(1) == false);
    CHECK(finder.bridgeCount() == 0);
    CHECK(finder.articulationCount() == 0);

    IntArray articulation;
    IntArray bridges;
    collectCuts(finder, &articulation, &bridges);
    Validator validator;
    CHECK(validator.checkCutVertices(&g, &articulation, &bridges) == true);
}

TEST_CASE("Cut: directed input is invalid and produces no cuts")
{
    Graph g;
    g.init(2, true);
    g.addVertex("A", 0, 0);
    g.addVertex("B", 1, 0);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    CutFinder finder;
    finder.init(&g, &state, &log);

    CHECK(finder.isFinished() == true);
    CHECK(finder.isValid() == false);
    CHECK(finder.step() == false);
    CHECK(finder.bridgeCount() == 0);
    CHECK(finder.articulationCount() == 0);
    CHECK(log.size() == 0);
}

TEST_CASE("Cut: single vertex has no bridges and no articulation points")
{
    Graph g;
    g.init(1, false);
    g.addVertex("A", 0, 0);

    AlgoState state;
    CutFinder finder;
    finder.init(&g, &state, nullptr);
    finder.run();

    CHECK(finder.isValid() == true);
    CHECK(finder.isFinished() == true);
    CHECK(finder.bridgeCount() == 0);
    CHECK(finder.articulationCount() == 0);
    CHECK(finder.discoveryOf(0) == 0);
}

TEST_CASE("Cut: disconnected graph finds cuts in both components")
{
    // Component A: path 0-1-2. Component B: path 3-4-5.
    const int edges[][2] = { { 0, 1 },{ 1, 2 },{ 3, 4 },{ 4, 5 } };
    const int edgeCount = 4;
    Graph g;
    buildGraph(&g, 6, edges, edgeCount, kNull, kNull);

    AlgoState state;
    CutFinder finder;
    finder.init(&g, &state, nullptr);
    finder.run();

    CHECK(finder.bridgeCount() == 4);
    CHECK(finder.articulationCount() == 2);
    CHECK(finder.isArticulation(1) == true);
    CHECK(finder.isArticulation(4) == true);
    checkByRemoval(6, edges, edgeCount, finder, countComponents(&g));

    IntArray articulation;
    IntArray bridges;
    collectCuts(finder, &articulation, &bridges);
    Validator validator;
    CHECK(validator.checkCutVertices(&g, &articulation, &bridges) == true);
}

TEST_CASE("Cut: step loop with no log finishes and the event log holds one event per cut")
{
    const int edges[][2] = { { 0, 1 },{ 1, 2 },{ 2, 3 } };
    const int edgeCount = 3;
    Graph g;
    buildGraph(&g, 4, edges, edgeCount, kNull, kNull);

    AlgoState state;
    AlgoEventArray log;
    CutFinder finder;
    finder.init(&g, &state, &log);

    int steps = 0;
    while (finder.step())
    {
        ++steps;
    }
    CHECK(steps > 0);
    CHECK(finder.isFinished() == true);
    CHECK(finder.step() == false);
    REQUIRE(log.size() > 0);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);
    CHECK(countEvents(log, EventType::CUT_FOUND) == finder.bridgeCount() + finder.articulationCount());

    CutFinder silent;
    AlgoState silentState;
    silent.init(&g, &silentState, nullptr);
    silent.run();
    CHECK(silent.bridgeCount() == 3);
}