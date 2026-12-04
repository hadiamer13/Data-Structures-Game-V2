#include "..\third_party\doctest\doctest.h"

#include "../contracts/AlgoResult.h"
#include "../contracts/Containers.h"
#include "../contracts/Types.h"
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

    // Copies count values from a plain array into an IntArray.
    void fill(IntArray* arr, const int* values, int count)
    {
        arr->clear();
        for (int i = 0; i < count; ++i)
        {
            arr->push(values[i]);
        }
    }

    // Builds the undirected 4-vertex graph used for MST tests.
    // e0 0-1 (1), e1 1-2 (2), e2 0-2 (3), e3 2-3 (4), e4 1-3 (5). The MST is e0, e1, e3 with weight 7.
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

TEST_CASE("Validator: checkTraversal accepts real parent links and rejects a fake one")
{
    // Undirected path 0-1-2.
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);

    IntArray visited;
    IntArray parent;
    const int seen[] = { 1, 1, 1 };
    const int goodParent[] = { kNull, 0, 1 };
    const int badParent[] = { kNull, 0, 0 };
    fill(&visited, seen, 3);

    Validator validator;
    fill(&parent, goodParent, 3);
    CHECK(validator.checkTraversal(&g, &visited, &parent, 0) == true);
    CHECK(validator.lastReason() == Reason::Ok);

    // Vertex 2 claims vertex 0 as its parent, but there is no edge 0-2.
    fill(&parent, badParent, 3);
    CHECK(validator.checkTraversal(&g, &visited, &parent, 0) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);
}

TEST_CASE("Validator: checkPath accepts a valid path and rejects a missing edge and a wrong cost")
{
    // Directed: 0->1 (3), 1->2 (4), 0->2 (10).
    Graph g;
    g.init(3, true);
    addVertices(&g, 3);
    g.addEdge(0, 1, 3, 0);
    g.addEdge(1, 2, 4, 0);
    g.addEdge(0, 2, 10, 0);

    IntArray path;
    Validator validator;

    const int good[] = { 0, 1, 2 };
    fill(&path, good, 3);
    CHECK(validator.checkPath(&g, &path, 7, 0, 2) == true);
    CHECK(validator.lastReason() == Reason::Ok);

    CHECK(validator.checkPath(&g, &path, 8, 0, 2) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);

    // 2->1 is not an edge, because edges are directed. The cost argument is irrelevant here.
    const int missing[] = { 0, 2, 1 };
    fill(&path, missing, 3);
    CHECK(validator.checkPath(&g, &path, 14, 0, 1) == false);
}

TEST_CASE("Validator: checkTopoOrder accepts a valid order and rejects reversed and incomplete orders")
{
    // DAG: 0->1, 0->2, 1->3, 2->3.
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(0, 2, 1, 0);
    g.addEdge(1, 3, 1, 0);
    g.addEdge(2, 3, 1, 0);

    IntArray order;
    Validator validator;

    const int good[] = { 0, 1, 2, 3 };
    fill(&order, good, 4);
    CHECK(validator.checkTopoOrder(&g, &order) == true);

    const int reversed[] = { 3, 2, 1, 0 };
    fill(&order, reversed, 4);
    CHECK(validator.checkTopoOrder(&g, &order) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);

    const int missingVertex[] = { 0, 1, 2 };
    fill(&order, missingVertex, 3);
    CHECK(validator.checkTopoOrder(&g, &order) == false);
    CHECK(validator.lastReason() == Reason::NotDag);
}

TEST_CASE("Validator: checkMst accepts the known MST and rejects a cycle and too few edges")
{
    Graph g;
    buildMstGraph(&g);

    IntArray edges;
    Validator validator;

    // e0, e1, e3 form the MST with total weight 7.
    const int mst[] = { 0, 1, 3 };
    fill(&edges, mst, 3);
    CHECK(validator.checkMst(&g, &edges, 7, false) == true);
    CHECK(validator.lastReason() == Reason::Ok);

    // e0, e1, e2 form the triangle 0-1-2, which is a cycle.
    const int cycle[] = { 0, 1, 2 };
    fill(&edges, cycle, 3);
    CHECK(validator.checkMst(&g, &edges, 6, false) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);

    // Two edges cannot connect four vertices.
    const int tooFew[] = { 0, 1 };
    fill(&edges, tooFew, 2);
    CHECK(validator.checkMst(&g, &edges, 3, false) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);
}

TEST_CASE("Validator: checkMst accepts a spanning forest on a disconnected graph")
{
    // Components {0-1 (2)} and {2-3 (5)}.
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 2, 0);
    g.addEdge(2, 3, 5, 0);

    IntArray edges;
    const int forest[] = { 0, 1 };
    fill(&edges, forest, 2);

    Validator validator;
    CHECK(validator.checkMst(&g, &edges, 7, true) == true);
    CHECK(validator.checkMst(&g, &edges, 7, false) == false);
    CHECK(validator.lastReason() == Reason::Disconnected);
}

TEST_CASE("Validator: checkMstAgreement accepts equal weights and rejects different ones")
{
    Validator validator;
    CHECK(validator.checkMstAgreement(7, 7) == true);
    CHECK(validator.checkMstAgreement(7, 8) == false);
}

TEST_CASE("Validator: checkBipartite accepts a valid colouring and rejects a same-colour edge")
{
    // Undirected path 0-1-2-3.
    Graph g;
    g.init(4, false);
    addVertices(&g, 4);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 3, 1, 0);

    IntArray colors;
    Validator validator;

    const int good[] = { 0, 1, 0, 1 };
    fill(&colors, good, 4);
    CHECK(validator.checkBipartite(&g, &colors) == true);

    const int bad[] = { 0, 0, 1, 0 };
    fill(&colors, bad, 4);
    CHECK(validator.checkBipartite(&g, &colors) == false);
    CHECK(validator.lastReason() == Reason::NotBipartite);

    const int outOfRange[] = { 0, 2, 1, 0 };
    fill(&colors, outOfRange, 4);
    CHECK(validator.checkBipartite(&g, &colors) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);
}

TEST_CASE("Validator: checkBipartiteConflict accepts a same-colour conflict edge only")
{
    // Triangle: e0 0-1, e1 1-2, e2 2-0.
    Graph g;
    g.init(3, false);
    addVertices(&g, 3);
    g.addEdge(0, 1, 1, 0);
    g.addEdge(1, 2, 1, 0);
    g.addEdge(2, 0, 1, 0);

    IntArray colors;
    const int values[] = { 0, 1, 0 };
    fill(&colors, values, 3);

    Validator validator;
    CHECK(validator.checkBipartiteConflict(&g, &colors, 2) == true);
    CHECK(validator.checkBipartiteConflict(&g, &colors, 0) == false);
}

TEST_CASE("Validator: checkCutVertices accepts the correct cut set and rejects a non-bridge")
{
    // Path 0-1-2-3: bridges e0, e1, e2; articulation vertices 1 and 2.
    Graph path;
    path.init(4, false);
    addVertices(&path, 4);
    path.addEdge(0, 1, 1, 0);
    path.addEdge(1, 2, 1, 0);
    path.addEdge(2, 3, 1, 0);

    IntArray bridges;
    IntArray articulation;
    const int allBridges[] = { 0, 1, 2 };
    const int cutVertices[] = { 1, 2 };
    fill(&bridges, allBridges, 3);
    fill(&articulation, cutVertices, 2);

    Validator validator;
    CHECK(validator.checkCutVertices(&path, &articulation, &bridges) == true);

    // Cycle 0-1-2-3-0: no edge is a bridge, so reporting e0 as a bridge must fail.
    Graph cycle;
    cycle.init(4, false);
    addVertices(&cycle, 4);
    cycle.addEdge(0, 1, 1, 0);
    cycle.addEdge(1, 2, 1, 0);
    cycle.addEdge(2, 3, 1, 0);
    cycle.addEdge(3, 0, 1, 0);

    IntArray wrongBridges;
    IntArray noCut;
    const int notABridge[] = { 0 };
    fill(&wrongBridges, notABridge, 1);
    fill(&noCut, cutVertices, 0);
    CHECK(validator.checkCutVertices(&cycle, &noCut, &wrongBridges) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);
}

TEST_CASE("Validator: checkMaxFlow accepts a correct flow and rejects overflow, bad conservation and bad value")
{
    // Directed: e0 0->1 (3), e1 1->3 (2), e2 0->2 (2), e3 2->3 (2). Max flow 4, min cut 4.
    Graph g;
    g.init(4, true);
    addVertices(&g, 4);
    g.addEdge(0, 1, 0, 3);
    g.addEdge(1, 3, 0, 2);
    g.addEdge(0, 2, 0, 2);
    g.addEdge(2, 3, 0, 2);

    IntArray flows;
    Validator validator;

    const int correct[] = { 2, 2, 2, 2 };
    fill(&flows, correct, 4);
    CHECK(validator.checkMaxFlow(&g, &flows, 4, 4, 0, 3) == true);
    CHECK(validator.lastReason() == Reason::Ok);

    // Flow 3 on e1 exceeds its capacity of 2.
    const int overflow[] = { 2, 3, 2, 2 };
    fill(&flows, overflow, 4);
    CHECK(validator.checkMaxFlow(&g, &flows, 4, 4, 0, 3) == false);
    CHECK(validator.lastReason() == Reason::InvalidInput);

    // Vertex 1 receives 2 but sends only 1, which breaks conservation.
    const int badConservation[] = { 2, 1, 2, 2 };
    fill(&flows, badConservation, 4);
    CHECK(validator.checkMaxFlow(&g, &flows, 4, 4, 0, 3) == false);

    // The flow is valid, but the claimed min cut value is wrong.
    fill(&flows, correct, 4);
    CHECK(validator.checkMaxFlow(&g, &flows, 4, 5, 0, 3) == false);
}