#include "../third_party/doctest/doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/Bipartite.h"
#include "../engine/algorithms/TopoSort.h"
#include "../engine/Graph.h"
#include "../engine/algorithms/Validator.h"

namespace
{
    void addVertices(Graph* g, int count)
    {
        for (int i = 0; i < count; ++i)
        {
            g->addVertex("v", i, 0);
        }
    }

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

    int positionOf(const KahnTopoSort& topo, int vertex)
    {
        for (int i = 0; i < topo.orderCount(); ++i)
        {
            if (topo.orderAt(i) == vertex)
            {
                return i;
            }
        }
        return kNull;
    }

    void collectOrder(const KahnTopoSort& topo, IntArray* out)
    {
        out->clear();
        for (int i = 0; i < topo.orderCount(); ++i)
        {
            out->push(topo.orderAt(i));
        }
    }

    void collectColors(const BipartiteChecker& checker, int vertexCount, IntArray* out)
    {
        out->clear();
        for (int v = 0; v < vertexCount; ++v)
        {
            out->push(checker.colorOf(v));
        }
    }
}

TEST_CASE("TopoSort: DAG with multiple valid orders respects every edge")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 2, 1, 0);
    g.addEdge(1, 3, 1, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    KahnTopoSort topo;
    topo.init(&g, &state, &log);
    topo.run();

    CHECK(topo.isFinished() == true);
    CHECK(topo.hasCycle() == false);
    CHECK(topo.orderCount() == 4);
    for (int e = 0; e < g.edgeCount(); ++e)
    {
        const GraphEdge* edge = g.edgeAt(e);
        REQUIRE(edge != nullptr);
        CHECK(positionOf(topo, edge->from) < positionOf(topo, edge->to));
    }
    CHECK(countEvents(log, EventType::ORDER_EMIT) == 4);
    CHECK(countEvents(log, EventType::CYCLE_FOUND) == 0);

    IntArray order;
    collectOrder(topo, &order);
    Validator validator;
    CHECK(validator.checkTopoOrder(&g, &order) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("TopoSort: directed cycle 0->1->2->0 is reported and not fully ordered")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 0, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    KahnTopoSort topo;
    topo.init(&g, &state, &log);
    topo.run();

    CHECK(topo.hasCycle() == true);
    CHECK(topo.orderCount() < 3);
    CHECK(countEvents(log, EventType::CYCLE_FOUND) == 1);

    IntArray order;
    collectOrder(topo, &order);
    Validator validator;
    CHECK(validator.checkTopoOrder(&g, &order) == false);
    CHECK(validator.lastReason() == Reason::NotDag);
}

TEST_CASE("TopoSort: single vertex with no edges gives an order of length 1")
{
    Graph g;
    g.init(1, true);
    addVertices(&g, 1);

    AlgoState state;
    KahnTopoSort topo;
    topo.init(&g, &state, nullptr);
    topo.run();

    CHECK(topo.orderCount() == 1);
    CHECK(topo.orderAt(0) == 0);
    CHECK(topo.orderAt(1) == kNull);
    CHECK(topo.hasCycle() == false);

    IntArray order;
    collectOrder(topo, &order);
    Validator validator;
    CHECK(validator.checkTopoOrder(&g, &order) == true);
}

TEST_CASE("TopoSort: undirected input is invalid, reports a cycle, and does not crash")
{
    Graph g;
    g.init(2, false);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    KahnTopoSort topo;
    topo.init(&g, &state, &log);

    CHECK(topo.isFinished() == true);
    CHECK(topo.hasCycle() == true);
    CHECK(topo.orderCount() == 0);
    CHECK(topo.step() == false);
    CHECK(log.size() == 0);
}

TEST_CASE("TopoSort: step by step processes one vertex per call until finished")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);

    AlgoState state;
    KahnTopoSort topo;
    topo.init(&g, &state, nullptr);

    int steps = 0;
    while (topo.step())
    {
        ++steps;
    }
    CHECK(steps == 3);
    CHECK(topo.orderCount() == 3);
    CHECK(topo.orderAt(0) == 0);
    CHECK(topo.orderAt(1) == 1);
    CHECK(topo.orderAt(2) == 2);

    IntArray order;
    collectOrder(topo, &order);
    Validator validator;
    CHECK(validator.checkTopoOrder(&g, &order) == true);
}

TEST_CASE("Bipartite: path 0-1-2-3 is bipartite with alternating colours")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, &log);
    checker.run();

    CHECK(checker.isFinished() == true);
    CHECK(checker.isBipartite() == true);
    CHECK(checker.colorOf(0) == 0);
    CHECK(checker.colorOf(1) == 1);
    CHECK(checker.colorOf(2) == 0);
    CHECK(checker.colorOf(3) == 1);
    CHECK(checker.conflictEdge() == kNull);
    CHECK(countEvents(log, EventType::COLOR) == 4);

    IntArray colors;
    collectColors(checker, g.vertexCount(), &colors);
    Validator validator;
    CHECK(validator.checkBipartite(&g, &colors) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("Bipartite: even cycle 0-1-2-3-0 is bipartite")
{
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);
    g.addEdge(3, 0, 1, 0);

    AlgoState state;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, nullptr);
    checker.run();

    CHECK(checker.isBipartite() == true);
    CHECK(checker.colorOf(0) != checker.colorOf(1));
    CHECK(checker.colorOf(1) != checker.colorOf(2));
    CHECK(checker.colorOf(2) != checker.colorOf(3));
    CHECK(checker.colorOf(3) != checker.colorOf(0));

    IntArray colors;
    collectColors(checker, g.vertexCount(), &colors);
    Validator validator;
    CHECK(validator.checkBipartite(&g, &colors) == true);
}

TEST_CASE("Bipartite: odd cycle (triangle) is not bipartite and reports a conflict edge")
{
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 0, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, &log);
    checker.run();

    CHECK(checker.isFinished() == true);
    CHECK(checker.isBipartite() == false);
    CHECK(checker.conflictEdge() != kNull);
    REQUIRE(g.edgeAt(checker.conflictEdge()) != nullptr);
    CHECK(countEvents(log, EventType::CONFLICT) == 1);

    IntArray colors;
    collectColors(checker, g.vertexCount(), &colors);
    Validator validator;
    CHECK(validator.checkBipartite(&g, &colors) == false);
    CHECK(validator.lastReason() == Reason::NotBipartite);
    CHECK(validator.checkBipartiteConflict(&g, &colors, checker.conflictEdge()) == true);
}

TEST_CASE("Bipartite: disconnected graph colours every vertex")
{
    Graph g;
    g.init(5, false);
    addVertices(&g, 5);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(2, 3, 1, 0);
    g.addEdge(3, 4, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, &log);
    checker.run();

    CHECK(checker.isBipartite() == true);
    for (int v = 0; v < 5; ++v)
    {
        CHECK(checker.colorOf(v) != kNull);
    }
    CHECK(countEvents(log, EventType::COLOR) == 5);
    CHECK(checker.colorOf(2) == 0);
    CHECK(checker.colorOf(3) == 1);
    CHECK(checker.colorOf(4) == 0);

    IntArray colors;
    collectColors(checker, g.vertexCount(), &colors);
    Validator validator;
    CHECK(validator.checkBipartite(&g, &colors) == true);
}

TEST_CASE("Bipartite: self loop makes the graph not bipartite")
{
    Graph g;
    g.init(1, false);
    addVertices(&g, 1);
    g.addEdge(0, 0, 1, 0);

    AlgoState state;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, nullptr);
    checker.run();

    CHECK(checker.isBipartite() == false);
    CHECK(checker.conflictEdge() == 0);

    IntArray colors;
    collectColors(checker, g.vertexCount(), &colors);
    Validator validator;
    CHECK(validator.checkBipartite(&g, &colors) == false);
    CHECK(validator.checkBipartiteConflict(&g, &colors, checker.conflictEdge()) == true);
}

TEST_CASE("Bipartite: directed input is invalid and reported as not bipartite")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    BipartiteChecker checker;
    checker.init(&g, 0, &state, nullptr);

    CHECK(checker.isFinished() == true);
    CHECK(checker.isBipartite() == false);
    CHECK(checker.step() == false);
}