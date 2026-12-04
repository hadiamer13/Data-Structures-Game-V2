#include "../third_party/doctest/doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/BellmanFord.h"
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

TEST_CASE("BellmanFord: negative edge without a negative cycle gives the shorter route")
{
    // 0->1 (4), 1->2 (-2), 0->2 (3). Route 0-1-2 costs 2, direct route costs 3.
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 4, 0);
    g.addEdge(1, 2, -2, 0);
    g.addEdge(0, 2, 3, 0);

    AlgoState state;
    BellmanFord bf;
    bf.init(&g, 0, &state, nullptr);
    bf.run();

    CHECK(bf.isFinished() == true);
    CHECK(bf.hasNegativeCycle() == false);
    CHECK(bf.distanceTo(2) == 2);
    CHECK(bf.parentOf(2) == 1);

    IntArray path;
    int cost = kNull;
    REQUIRE(bf.pathTo(2, &path, &cost) == true);
    REQUIRE(path.size() == 3);
    CHECK(path.get(0) == 0);
    CHECK(path.get(1) == 1);
    CHECK(path.get(2) == 2);
    CHECK(cost == 2);

    Validator validator;
    CHECK(validator.checkPath(&g, &path, cost, 0, 2) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("BellmanFord: negative cycle reachable from the source is reported")
{
    // 0->1 (1), 1->2 (-3), 2->1 (1). Cycle 1-2-1 has total weight -2.
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, -3, 0);
    g.addEdge(2, 1, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    BellmanFord bf;
    bf.init(&g, 0, &state, &log);
    bf.run();

    CHECK(bf.isFinished() == true);
    CHECK(bf.hasNegativeCycle() == true);
    CHECK(bf.lastReason() == Reason::NegativeCycle);
    CHECK(countEvents(log, EventType::NEG_CYCLE) == 1);

    IntArray path;
    int cost = kNull;
    CHECK(bf.pathTo(2, &path, &cost) == false);
}

TEST_CASE("BellmanFord: negative cycle unreachable from the source is not reported")
{
    // 0->1 (5). Separate cycle 2->3 (-1), 3->2 (-1) is not reachable from 0.
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 5, 0);
    g.addEdge(2, 3, -1, 0);
    g.addEdge(3, 2, -1, 0);

    AlgoState state;
    BellmanFord bf;
    bf.init(&g, 0, &state, nullptr);
    bf.run();

    CHECK(bf.hasNegativeCycle() == false);
    CHECK(bf.lastReason() == Reason::Ok);
    CHECK(bf.distanceTo(1) == 5);
    CHECK(bf.distanceTo(2) == kInfDist);
    CHECK(bf.distanceTo(3) == kInfDist);

    IntArray path;
    int cost = kNull;
    REQUIRE(bf.pathTo(1, &path, &cost) == true);
    Validator validator;
    CHECK(validator.checkPath(&g, &path, 5, 0, 1) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("BellmanFord: single vertex with no edges finishes with distance 0")
{
    Graph g;
    g.init(1, true);
    addVertices(&g, 1);

    AlgoState state;
    BellmanFord bf;
    bf.init(&g, 0, &state, nullptr);
    bf.run();

    CHECK(bf.isFinished() == true);
    CHECK(bf.hasNegativeCycle() == false);
    CHECK(bf.distanceTo(0) == 0);
}

TEST_CASE("BellmanFord: log contains PASS_START and PASS_END for every pass")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 4, 0);
    g.addEdge(1, 2, -2, 0);
    g.addEdge(0, 2, 3, 0);

    AlgoState state;
    AlgoEventArray log;
    BellmanFord bf;
    bf.init(&g, 0, &state, &log);
    bf.run();

    CHECK(countEvents(log, EventType::PASS_START) >= 1);
    CHECK(countEvents(log, EventType::PASS_START) == countEvents(log, EventType::PASS_END));
    REQUIRE(log.size() > 0);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);
}

TEST_CASE("BellmanFord: stepping after completion returns false without crashing")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 2, 0);

    AlgoState state;
    BellmanFord bf;
    bf.init(&g, 0, &state, nullptr);

    int steps = 0;
    while (bf.step())
    {
        ++steps;
    }
    CHECK(steps > 0);
    CHECK(bf.isFinished() == true);
    CHECK(bf.step() == false);
    CHECK(bf.step() == false);
    CHECK(bf.distanceTo(1) == 2);
}

TEST_CASE("BellmanFord: invalid source finishes at once with InvalidInput")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);

    AlgoState state;
    BellmanFord bf;
    bf.init(&g, 9, &state, nullptr);

    CHECK(bf.isFinished() == true);
    CHECK(bf.lastReason() == Reason::InvalidInput);
    CHECK(bf.step() == false);
}