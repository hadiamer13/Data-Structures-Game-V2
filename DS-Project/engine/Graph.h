#pragma once

#include <string>

#include "../contracts/Containers.h"
#include "../contracts/Types.h"

struct GraphVertex
{
    int id;
    std::string label;
    int x;
    int y;
};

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
    Graph();

    ~Graph();

    Graph(const Graph& other) = delete;

    Graph& operator=(const Graph& other) = delete;

    void init(int vertexCount, bool directed);

    int addVertex(const std::string& label, int x, int y);

    int addEdge(int from, int to, int weight, int capacity);

    int vertexCount() const;

    int edgeCount() const;

    bool isDirected() const;

    const GraphVertex* vertexAt(int id) const;

    const GraphEdge* edgeAt(int id) const;

    int degree(int vertexId) const;

    int adjacencyCount(int vertexId) const;

    int adjacentEdge(int vertexId, int index) const;

    int otherEnd(int edgeId, int vertexId) const;

private:
    bool isValidVertex(int id) const;

    void addAdjacency(int vertexId, int edgeId);

    void growVertices(int newCapacity);

    void growEdges(int newCapacity);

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