#pragma once

// Graph storage for one level: vertices, edges and per-vertex adjacency lists.
// Vertex and edge ids are dense integers from 0 (index into the arrays).
// Adjacency lists hold edge ids. Residual edges are not stored here; MaxFlow builds them.

#include <string>

#include "../contracts/Containers.h"
#include "../contracts/Types.h"

// One vertex of the graph, with fixed canvas coordinates.
struct GraphVertex
{
    int id;
    std::string label;
    int x;
    int y;
};

// One edge of the graph. Weight is used by path and tree algorithms, capacity by max flow.
struct GraphEdge
{
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
};

class Graph
{
public:
    // Creates an empty graph with no storage. Call init before adding anything.
    Graph();

    // Frees all vertices, edges and adjacency lists.
    ~Graph();

    // Copying is not allowed, so ownership is never duplicated.
    Graph(const Graph& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    Graph& operator=(const Graph& other) = delete;

    // Clears all data. vertexCount is only a storage hint; the graph starts with 0 vertices.
    void init(int vertexCount, bool directed);

    // Adds a vertex and returns its id, or kNull if init was not called.
    int addVertex(const std::string& label, int x, int y);

    // Adds an edge and returns its id, or kNull if from or to is not a valid vertex id.
    // Undirected edges go into both endpoints' lists; a self loop is added once.
    // Directed edges go only into the from list.
    int addEdge(int from, int to, int weight, int capacity);

    // Returns the number of vertices.
    int vertexCount() const;

    // Returns the number of edges.
    int edgeCount() const;

    // Returns true if the graph was initialised as directed.
    bool isDirected() const;

    // Returns the vertex with this id, or nullptr if the id is out of range.
    const GraphVertex* vertexAt(int id) const;

    // Returns the edge with this id, or nullptr if the id is out of range.
    const GraphEdge* edgeAt(int id) const;

    // Returns the number of edges in the adjacency list of a vertex (out-degree).
    int degree(int vertexId) const;

    // Returns the number of edge ids stored for a vertex, or 0 if the id is invalid.
    int adjacencyCount(int vertexId) const;

    // Returns the edge id at position index in the adjacency list, or kNull if out of range.
    int adjacentEdge(int vertexId, int index) const;

    // Returns the endpoint of the edge that is not vertexId, or kNull if the edge is not incident to it.
    int otherEnd(int edgeId, int vertexId) const;

private:
    // Returns true if id is a valid vertex id.
    bool isValidVertex(int id) const;

    // Appends an edge id to the adjacency list of a vertex.
    void addAdjacency(int vertexId, int edgeId);

    // Moves the vertex storage (and adjacency pointers) into a larger buffer.
    void growVertices(int newCapacity);

    // Moves the edge storage into a larger buffer.
    void growEdges(int newCapacity);

    // Frees all owned storage and resets counts to zero.
    void freeStorage();

    GraphVertex* m_vertices;
    GraphEdge* m_edges;
    EdgeArray** m_adjacency;
    int m_vertexCount;
    int m_vertexCapacity;
    int m_edgeCount;
    int m_edgeCapacity;
    bool m_directed;
};