#include "../third_party/doctest/doctest.h"

#include "../contracts/AlgoEvent.h"
#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/algorithms/ShortestPath.h"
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

    // Sums the weights of the edges between consecutive path vertices.
    // Returns kInfDist if a consecutive pair has no edge.
    int pathWeight(const Graph& g, const IntArray& path)
    {
        int total = 0;
        for (int i = 0; i + 1 < path.size(); ++i)
        {
            int from = path.get(i);
            int to = path.get(i + 1);
            bool found = false;
            for (int e = 0; e < g.edgeCount(); ++e)
            {
                const GraphEdge* edge = g.edgeAt(e);
                if (edge->from == from && edge->to == to)
                {
                    total += edge->weight;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                return kInfDist;
            }
        }
        return total;
    }
}

TEST_CASE("Dijkstra: two paths to vertex 3, the cheaper one (0-2-3, cost 4) wins")
{
    // Paths: 0->1->3 costs 1+5=6. 0->2->3 costs 2+2=4.
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 3, 5, 0);
    g.addEdge(0, 2, 2, 0);
    g.addEdge(2, 3, 2, 0);

    AlgoState state;
    AlgoEventArray log;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, &log) == true);
    dijkstra.run();

    CHECK(dijkstra.isFinished() == true);
    CHECK(dijkstra.distanceTo(3) == 4);
    CHECK(dijkstra.parentOf(3) == 2);

    IntArray path;
    int cost = kNull;
    REQUIRE(dijkstra.pathTo(3, &path, &cost) == true);
    REQUIRE(path.size() == 3);
    CHECK(path.get(0) == 0);
    CHECK(path.get(1) == 2);
    CHECK(path.get(2) == 3);
    CHECK(cost == 4);

    Validator validator;
    CHECK(validator.checkPath(&g, &path, cost, 0, 3) == true);
    CHECK(validator.lastReason() == Reason::Ok);
}

TEST_CASE("Dijkstra: unreachable vertex has infinite distance and no path")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    dijkstra.run();

    CHECK(dijkstra.distanceTo(2) == kInfDist);
    CHECK(dijkstra.isSettled(2) == false);

    IntArray path;
    int cost = kNull;
    CHECK(dijkstra.pathTo(2, &path, &cost) == false);
    CHECK(path.size() == 0);
}

TEST_CASE("Dijkstra: zero-weight edge contributes nothing to the distance")
{
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 0, 0);
    g.addEdge(1, 2, 3, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    dijkstra.run();

    CHECK(dijkstra.distanceTo(1) == 0);
    CHECK(dijkstra.distanceTo(2) == 3);
}

TEST_CASE("Dijkstra: an edge weight that would overflow is not relaxed")
{
    // 1000000001 is above kInfDist, so vertex 1 must stay unreached.
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1000000001, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    dijkstra.run();

    CHECK(dijkstra.distanceTo(1) == kInfDist);
}

TEST_CASE("Dijkstra: a negative weight is rejected at init with NegativeEdge")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, -1, 0);

    AlgoState state;
    Dijkstra dijkstra;
    CHECK(dijkstra.init(&g, 0, &state, nullptr) == false);
    CHECK(dijkstra.lastReason() == Reason::NegativeEdge);
    CHECK(dijkstra.isFinished() == true);
    CHECK(dijkstra.step() == false);
}

TEST_CASE("Dijkstra: an invalid source is rejected at init with InvalidInput")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 1, 0);

    AlgoState state;
    Dijkstra dijkstra;
    CHECK(dijkstra.init(&g, 9, &state, nullptr) == false);
    CHECK(dijkstra.lastReason() == Reason::InvalidInput);
    CHECK(dijkstra.isFinished() == true);
}

TEST_CASE("Dijkstra: path cost equals the sum of its edge weights")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 3, 5, 0);
    g.addEdge(0, 2, 2, 0);
    g.addEdge(2, 3, 2, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    dijkstra.run();

    IntArray path;
    int cost = kNull;
    REQUIRE(dijkstra.pathTo(3, &path, &cost) == true);
    CHECK(pathWeight(g, path) == cost);
    CHECK(pathWeight(g, path) == dijkstra.distanceTo(3));
}

TEST_CASE("Dijkstra: after the first step, bestChoices returns the nearest neighbour")
{
    // From source 0: neighbour 1 is at distance 1, neighbour 2 at distance 4.
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 2, 4, 0);
    g.addEdge(1, 3, 9, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    REQUIRE(dijkstra.step() == true);

    CHECK(dijkstra.isSettled(0) == true);
    CHECK(dijkstra.candidateCount() == 2);

    int first = kNull;
    int second = kNull;
    CHECK(dijkstra.candidateAt(0, &first) == true);
    CHECK(dijkstra.candidateAt(1, &second) == true);
    CHECK(first == 1);
    CHECK(second == 2);
    CHECK(dijkstra.candidateAt(2, &first) == false);

    IntArray choices;
    REQUIRE(dijkstra.bestChoices(&choices) == true);
    REQUIRE(choices.size() == 1);
    CHECK(choices.get(0) == 1);
}

TEST_CASE("Dijkstra: bestChoices returns every tied minimum")
{
    // Vertices 1 and 2 are both at distance 2 from source 0.
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 2, 0);
    g.addEdge(0, 2, 2, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    REQUIRE(dijkstra.step() == true);

    IntArray choices;
    REQUIRE(dijkstra.bestChoices(&choices) == true);
    CHECK(choices.size() == 2);
    CHECK(choices.get(0) == 1);
    CHECK(choices.get(1) == 2);
}

TEST_CASE("Dijkstra: step by step settles each reachable vertex once")
{
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(0, 2, 5, 0);
    g.addEdge(2, 3, 1, 0);

    AlgoState state;
    AlgoEventArray log;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, &log) == true);

    int steps = 0;
    while (dijkstra.step())
    {
        ++steps;
    }

    CHECK(steps == 4);
    CHECK(countEvents(log, EventType::SETTLE) == 4);
    CHECK(dijkstra.distanceTo(2) == 2);
    CHECK(dijkstra.distanceTo(3) == 3);
    CHECK(dijkstra.step() == false);
    REQUIRE(log.size() > 0);
    CHECK(log.get(log.size() - 1).type == EventType::DONE);

    IntArray path;
    int cost = kNull;
    REQUIRE(dijkstra.pathTo(3, &path, &cost) == true);
    Validator validator;
    CHECK(validator.checkPath(&g, &path, cost, 0, 3) == true);
}

TEST_CASE("Dijkstra: nullptr log does not crash")
{
    Graph g;
    g.init(2, true);
    addVertices(&g, 2);
    g.addEdge(0, 1, 3, 0);

    AlgoState state;
    Dijkstra dijkstra;
    REQUIRE(dijkstra.init(&g, 0, &state, nullptr) == true);
    dijkstra.run();

    CHECK(dijkstra.distanceTo(1) == 3);
}