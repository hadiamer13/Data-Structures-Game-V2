#include "..\third_party\doctest\doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/SpanningTree.h"
#include "../engine/Graph.h"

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

    // Builds the connected graph used by several tests:
    // 0-1 (1), 1-2 (2), 0-2 (3), 2-3 (4), 1-3 (5). MST weight is 7 with 3 edges.
    void buildMstGraph(Graph* g)
    {
        g->init(4, false);
        addVertices(g, 4);
        g->addEdge(0, 1, 1, 0);
        g->addEdge(1, 2, 2, 0);
        g->addEdge(0, 2, 3, 0);
        g->addEdge(2, 3, 4, 0);
        g->addEdge(1, 3, 5, 0);
    }
}

TEST_CASE("Kruskal: known MST has weight 7 and three accepted edges")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState state;
    AlgoEventArray log;
    KruskalMst kruskal;
    kruskal.init(&g, &state, &log);
    kruskal.run();

    CHECK(kruskal.isFinished() == true);
    CHECK(kruskal.totalWeight() == 7);
    CHECK(kruskal.acceptedCount() == 3);
    CHECK(kruskal.isForest() == false);
    // Validator check added in Phase 14.
}

TEST_CASE("Prim: known MST from vertex 0 has the same weight 7 and three edges")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState state;
    AlgoEventArray log;
    PrimMst prim;
    prim.init(&g, 0, &state, &log);
    prim.run();

    CHECK(prim.isFinished() == true);
    CHECK(prim.totalWeight() == 7);
    CHECK(prim.acceptedCount() == 3);
    CHECK(prim.isForest() == false);
    // Validator check added in Phase 14.
}

TEST_CASE("Spanning tree: Kruskal and Prim agree on total weight")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState kState;
    KruskalMst kruskal;
    kruskal.init(&g, &kState, nullptr);
    kruskal.run();

    AlgoState pState;
    PrimMst prim;
    prim.init(&g, 0, &pState, nullptr);
    prim.run();

    CHECK(kruskal.totalWeight() == prim.totalWeight());
}

TEST_CASE("Spanning tree: equal-weight square gives total 3 with three edges")
{
    // Square 0-1, 1-2, 2-3, 3-0, every weight 1.
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);
    g.addEdge(3, 0, 1, 0);

    AlgoState kState;
    KruskalMst kruskal;
    kruskal.init(&g, &kState, nullptr);
    kruskal.run();
    CHECK(kruskal.totalWeight() == 3);
    CHECK(kruskal.acceptedCount() == 3);

    AlgoState pState;
    PrimMst prim;
    prim.init(&g, 0, &pState, nullptr);
    prim.run();
    CHECK(prim.totalWeight() == 3);
    CHECK(prim.acceptedCount() == 3);
    // Validator check added in Phase 14.
}

TEST_CASE("Spanning forest: disconnected graph gives two trees with total 7")
{
    // Components: {0-1 (2)} and {2-3 (5)}.
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 2, 0);
    g.addEdge(2, 3, 5, 0);

    AlgoState kState;
    KruskalMst kruskal;
    kruskal.init(&g, &kState, nullptr);
    kruskal.run();
    CHECK(kruskal.isForest() == true);
    CHECK(kruskal.acceptedCount() == 2);
    CHECK(kruskal.totalWeight() == 7);

    AlgoState pState;
    PrimMst prim;
    prim.init(&g, 0, &pState, nullptr);
    prim.run();
    CHECK(prim.isForest() == true);
    CHECK(prim.acceptedCount() == 2);
    CHECK(prim.totalWeight() == 7);
    // Validator check added in Phase 14.
}

TEST_CASE("Spanning tree: directed input is rejected with InvalidInput for both algorithms")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);

    AlgoState kState;
    KruskalMst kruskal;
    kruskal.init(&g, &kState, nullptr);
    CHECK(kruskal.lastReason() == Reason::InvalidInput);
    CHECK(kruskal.isFinished() == true);
    CHECK(kruskal.step() == false);

    AlgoState pState;
    PrimMst prim;
    prim.init(&g, 0, &pState, nullptr);
    CHECK(prim.lastReason() == Reason::InvalidInput);
    CHECK(prim.isFinished() == true);
    CHECK(prim.step() == false);
}

TEST_CASE("Kruskal: each edge is considered exactly once")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState state;
    AlgoEventArray log;
    KruskalMst kruskal;
    kruskal.init(&g, &state, &log);

    int steps = 0;
    while (kruskal.step())
    {
        ++steps;
    }

    CHECK(steps == g.edgeCount());
    CHECK(countEvents(log, EventType::ACCEPT_EDGE) + countEvents(log, EventType::REJECT_EDGE) == g.edgeCount());
    CHECK(countEvents(log, EventType::ACCEPT_EDGE) == 3);
    CHECK(countEvents(log, EventType::REJECT_EDGE) == 2);
    CHECK(kruskal.step() == false);
}

TEST_CASE("Kruskal: bestChoices returns the cheapest unconsidered edge joining two components")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState state;
    KruskalMst kruskal;
    kruskal.init(&g, &state, nullptr);

    IntArray choices;
    REQUIRE(kruskal.bestChoices(&choices) == true);
    REQUIRE(choices.size() == 1);
    CHECK(choices.get(0) == 0);
    CHECK(kruskal.candidateCount() == 5);
}

TEST_CASE("Prim: bestChoices returns the cheapest crossing edge from the start tree")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState state;
    PrimMst prim;
    prim.init(&g, 0, &state, nullptr);

    IntArray choices;
    REQUIRE(prim.bestChoices(&choices) == true);
    REQUIRE(choices.size() == 1);
    CHECK(choices.get(0) == 0);
    CHECK(prim.candidateCount() == 2);
}

TEST_CASE("Spanning tree: nullptr log does not crash")
{
    Graph g;
    buildMstGraph(&g);

    AlgoState kState;
    KruskalMst kruskal;
    kruskal.init(&g, &kState, nullptr);
    kruskal.run();
    CHECK(kruskal.totalWeight() == 7);

    AlgoState pState;
    PrimMst prim;
    prim.init(&g, 0, &pState, nullptr);
    prim.run();
    CHECK(prim.totalWeight() == 7);
}