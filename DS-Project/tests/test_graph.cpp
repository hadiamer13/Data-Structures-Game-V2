#include "..\third_party\doctest\doctest.h"

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"

TEST_CASE("Graph: undirected triangle has degree 2 and each edge in both lists")
{
    Graph g;
    g.init(3, false);
    int a = g.addVertex("A", 0, 0);
    int b = g.addVertex("B", 1, 0);
    int c = g.addVertex("C", 0, 1);
    int e0 = g.addEdge(a, b, 1, 0);
    int e1 = g.addEdge(b, c, 1, 0);
    int e2 = g.addEdge(c, a, 1, 0);

    CHECK(g.vertexCount() == 3);
    CHECK(g.edgeCount() == 3);
    CHECK(g.isDirected() == false);

    CHECK(g.degree(a) == 2);
    CHECK(g.degree(b) == 2);
    CHECK(g.degree(c) == 2);

    CHECK(g.adjacentEdge(a, 0) == e0);
    CHECK(g.adjacentEdge(a, 1) == e2);
    CHECK(g.adjacentEdge(b, 0) == e0);
    CHECK(g.adjacentEdge(b, 1) == e1);
    CHECK(g.adjacentEdge(c, 0) == e1);
    CHECK(g.adjacentEdge(c, 1) == e2);
}

TEST_CASE("Graph: directed edge 0->1 is only in the out-list of 0")
{
    Graph g;
    g.init(2, true);
    int v0 = g.addVertex("S", 0, 0);
    int v1 = g.addVertex("T", 1, 0);
    int e = g.addEdge(v0, v1, 5, 2);

    CHECK(g.isDirected() == true);
    CHECK(g.degree(v0) == 1);
    CHECK(g.adjacentEdge(v0, 0) == e);
    CHECK(g.degree(v1) == 0);
    CHECK(g.adjacentEdge(v1, 0) == kNull);

    const GraphEdge* edge = g.edgeAt(e);
    REQUIRE(edge != nullptr);
    CHECK(edge->directed == true);
    CHECK(edge->weight == 5);
    CHECK(edge->capacity == 2);
}

TEST_CASE("Graph: addEdge with an invalid vertex id returns kNull and adds nothing")
{
    Graph g;
    g.init(2, false);
    int v0 = g.addVertex("A", 0, 0);
    int v1 = g.addVertex("B", 1, 0);

    CHECK(g.addEdge(v0, 5, 1, 0) == kNull);
    CHECK(g.addEdge(-1, v1, 1, 0) == kNull);
    CHECK(g.edgeCount() == 0);
    CHECK(g.degree(v0) == 0);
    CHECK(g.degree(v1) == 0);
}

TEST_CASE("Graph: otherEnd returns the opposite endpoint, kNull for a non-incident vertex")
{
    Graph g;
    g.init(3, false);
    int a = g.addVertex("A", 0, 0);
    int b = g.addVertex("B", 1, 0);
    int c = g.addVertex("C", 0, 1);
    int e0 = g.addEdge(a, b, 1, 0);

    CHECK(g.otherEnd(e0, a) == b);
    CHECK(g.otherEnd(e0, b) == a);
    CHECK(g.otherEnd(e0, c) == kNull);
    CHECK(g.otherEnd(99, a) == kNull);
}

TEST_CASE("Graph: self loop on an undirected graph is stored once")
{
    Graph g;
    g.init(1, false);
    int v = g.addVertex("X", 0, 0);
    int e = g.addEdge(v, v, 0, 0);

    CHECK(e == 0);
    CHECK(g.edgeCount() == 1);
    CHECK(g.degree(v) == 1);
    CHECK(g.adjacencyCount(v) == 1);
    CHECK(g.adjacentEdge(v, 0) == e);
    CHECK(g.adjacentEdge(v, 1) == kNull);
}

TEST_CASE("Graph: init clears previous vertices and edges")
{
    Graph g;
    g.init(3, false);
    int a = g.addVertex("A", 0, 0);
    int b = g.addVertex("B", 1, 0);
    g.addEdge(a, b, 1, 0);
    CHECK(g.vertexCount() == 2);
    CHECK(g.edgeCount() == 1);

    g.init(5, true);
    CHECK(g.vertexCount() == 0);
    CHECK(g.edgeCount() == 0);
    CHECK(g.isDirected() == true);
    CHECK(g.vertexAt(0) == nullptr);
    CHECK(g.edgeAt(0) == nullptr);
    CHECK(g.degree(0) == 0);

    CHECK(g.addVertex("New", 0, 0) == 0);
    CHECK(g.vertexCount() == 1);
}

TEST_CASE("Graph: vertexAt and edgeAt return nullptr out of range")
{
    Graph g;
    g.init(1, false);
    int a = g.addVertex("A", 3, 4);

    const GraphVertex* v = g.vertexAt(a);
    REQUIRE(v != nullptr);
    CHECK(v->label == "A");
    CHECK(v->x == 3);
    CHECK(v->y == 4);
    CHECK(g.vertexAt(-1) == nullptr);
    CHECK(g.vertexAt(1) == nullptr);
    CHECK(g.edgeAt(0) == nullptr);
}