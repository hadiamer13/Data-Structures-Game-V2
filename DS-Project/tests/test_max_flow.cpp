#include "..\third_party\doctest\doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/MaxFlow.h"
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

    void collectFlows(const Graph& g, const EdmondsKarp& ek, IntArray* flows)
    {
        flows->clear();
        for (int e = 0; e < g.edgeCount(); ++e)
        {
            flows->push(ek.flowOnEdge(e));
        }
    }

    bool capacitiesHold(const Graph& g, const IntArray& flows)
    {
        for (int e = 0; e < g.edgeCount(); ++e)
        {
            int f = flows.get(e);
            if (f < 0 || f > g.edgeAt(e)->capacity)
            {
                return false;
            }
        }
        return true;
    }

    bool conservationHolds(const Graph& g, const IntArray& flows, int source, int sink)
    {
        for (int v = 0; v < g.vertexCount(); ++v)
        {
            if (v == source || v == sink)
            {
                continue;
            }
            int net = 0;
            for (int e = 0; e < g.edgeCount(); ++e)
            {
                const GraphEdge* edge = g.edgeAt(e);
                if (edge->to == v)
                {
                    net = net + flows.get(e);
                }
                if (edge->from == v)
                {
                    net = net - flows.get(e);
                }
            }
            if (net != 0)
            {
                return false;
            }
        }
        return true;
    }
}

TEST_CASE("MaxFlow: classic network has flow 5, exact edge flows, and min cut 5")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 0, 3);
    g.addEdge(0, 2, 0, 2);
    g.addEdge(1, 2, 0, 1);
    g.addEdge(1, 3, 0, 2);
    g.addEdge(2, 3, 0, 3);

    AlgoState state;
    AlgoEventArray log;
    EdmondsKarp ek;
    ek.init(&g, 0, 3, &state, &log);
    ek.run();

    CHECK(ek.isFinished() == true);
    CHECK(ek.flowValue() == 5);
    CHECK(ek.minCutCapacity() == 5);
    CHECK(countEvents(log, EventType::AUGMENT_PATH) >= 2);

    CHECK(ek.flowOnEdge(0) == 3);
    CHECK(ek.flowOnEdge(1) == 2);
    CHECK(ek.flowOnEdge(2) == 1);
    CHECK(ek.flowOnEdge(3) == 2);
    CHECK(ek.flowOnEdge(4) == 3);

    IntArray flows;
    collectFlows(g, ek, &flows);
    CHECK(capacitiesHold(g, flows) == true);
    CHECK(conservationHolds(g, flows, 0, 3) == true);

    IntArray side;
    REQUIRE(ek.minCutSourceSide(&side) == true);
    REQUIRE(side.size() == 1);
    CHECK(side.get(0) == 0);

    Validator validator;
    CHECK(validator.checkMaxFlow(&g, &flows, ek.flowValue(), ek.minCutCapacity(), 0, 3) == true);
}

TEST_CASE("MaxFlow: classic network with a null log gives the same flow")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 0, 3);
    g.addEdge(0, 2, 0, 2);
    g.addEdge(1, 2, 0, 1);
    g.addEdge(1, 3, 0, 2);
    g.addEdge(2, 3, 0, 3);

    AlgoState state;
    EdmondsKarp ek;
    ek.init(&g, 0, 3, &state, nullptr);
    ek.run();

    CHECK(ek.flowValue() == 5);
}

TEST_CASE("MaxFlow: reverse residual arc cancels flow on the middle edge 1->2")
{
    Graph g;
    g.init(6, true);
    addVertices(&g, 6);
    g.addEdge(0, 1, 0, 1);
    g.addEdge(1, 2, 0, 1);
    g.addEdge(2, 3, 0, 1);
    g.addEdge(0, 4, 0, 1);
    g.addEdge(4, 2, 0, 1);
    g.addEdge(1, 5, 0, 1);
    g.addEdge(5, 3, 0, 1);

    AlgoState state;
    AlgoEventArray log;
    EdmondsKarp ek;
    ek.init(&g, 0, 3, &state, &log);

    REQUIRE(ek.step() == true);
    CHECK(ek.flowOnEdge(1) == 1);

    REQUIRE(ek.step() == true);
    CHECK(ek.flowOnEdge(1) == 0);

    CHECK(ek.step() == false);
    CHECK(ek.isFinished() == true);
    CHECK(ek.flowValue() == 2);
    CHECK(ek.minCutCapacity() == 2);

    IntArray flows;
    collectFlows(g, ek, &flows);
    CHECK(capacitiesHold(g, flows) == true);
    CHECK(conservationHolds(g, flows, 0, 3) == true);

    Validator validator;
    CHECK(validator.checkMaxFlow(&g, &flows, ek.flowValue(), ek.minCutCapacity(), 0, 3) == true);
}

TEST_CASE("MaxFlow: unreachable sink gives flow 0 and source side {source}")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(1, 2, 0, 5);

    AlgoState state;
    EdmondsKarp ek;
    ek.init(&g, 0, 2, &state, nullptr);

    CHECK(ek.step() == false);
    CHECK(ek.isFinished() == true);
    CHECK(ek.flowValue() == 0);
    CHECK(ek.minCutCapacity() == 0);

    IntArray side;
    REQUIRE(ek.minCutSourceSide(&side) == true);
    REQUIRE(side.size() == 1);
    CHECK(side.get(0) == 0);

    IntArray flows;
    collectFlows(g, ek, &flows);
    Validator validator;
    CHECK(validator.checkMaxFlow(&g, &flows, 0, 0, 0, 2) == true);
}

TEST_CASE("MaxFlow: source equal to sink gives flow 0 and finishes at once")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 0, 4);

    AlgoState state;
    AlgoEventArray log;
    EdmondsKarp ek;
    ek.init(&g, 0, 0, &state, &log);

    CHECK(ek.isFinished() == true);
    CHECK(ek.step() == false);
    CHECK(ek.flowValue() == 0);
    CHECK(ek.minCutCapacity() == 0);

    IntArray side;
    REQUIRE(ek.minCutSourceSide(&side) == true);
    REQUIRE(side.size() == 1);
    CHECK(side.get(0) == 0);

    IntArray flows;
    collectFlows(g, ek, &flows);
    Validator validator;
    CHECK(validator.checkMaxFlow(&g, &flows, 0, 0, 0, 0) == true);
}

TEST_CASE("MaxFlow: classic network uses several augmenting paths, one step each")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 0, 3);
    g.addEdge(0, 2, 0, 2);
    g.addEdge(1, 2, 0, 1);
    g.addEdge(1, 3, 0, 2);
    g.addEdge(2, 3, 0, 3);

    AlgoState state;
    AlgoEventArray log;
    EdmondsKarp ek;
    ek.init(&g, 0, 3, &state, &log);

    int augmentingSteps = 0;
    while (ek.step())
    {
        ++augmentingSteps;
    }
    CHECK(augmentingSteps == countEvents(log, EventType::AUGMENT_PATH));
    CHECK(augmentingSteps >= 2);
    CHECK(countEvents(log, EventType::MIN_CUT) == 1);
    REQUIRE(log.size() > 0);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);
}