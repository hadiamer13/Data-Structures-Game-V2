#include "../engine/Graph.h"

Graph::Graph()
{
    m_vertices = nullptr;
    m_edges = nullptr;
    m_adjacency = nullptr;
    m_vertexCount = 0;
    m_vertexCapacity = 0;
    m_edgeCount = 0;
    m_edgeCapacity = 0;
    m_directed = false;
}

Graph::~Graph()
{
    freeStorage();
}

void Graph::init(int vertexCount, bool directed)
{
    freeStorage();
    m_directed = directed;
    m_vertexCapacity = maxI(vertexCount, kStartCapacity);
    m_edgeCapacity = kStartCapacity;
    m_vertices = new GraphVertex[m_vertexCapacity];
    m_edges = new GraphEdge[m_edgeCapacity];
    m_adjacency = new EdgeArray * [m_vertexCapacity];
    for (int i = 0; i < m_vertexCapacity; ++i)
    {
        m_adjacency[i] = nullptr;
    }
}

int Graph::addVertex(const std::string& label, int x, int y)
{
    if (m_vertices == nullptr)
    {
        return kNull;
    }
    if (m_vertexCount == m_vertexCapacity)
    {
        growVertices(m_vertexCapacity * 2);
    }
    int id = m_vertexCount;
    m_vertices[id].id = id;
    m_vertices[id].label = label;
    m_vertices[id].x = x;
    m_vertices[id].y = y;
    m_adjacency[id] = new EdgeArray();
    ++m_vertexCount;
    return id;
}

int Graph::addEdge(int from, int to, int weight, int capacity)
{
    if (m_edges == nullptr)
    {
        return kNull;
    }
    if (!isValidVertex(from) || !isValidVertex(to))
    {
        return kNull;
    }
    if (m_edgeCount == m_edgeCapacity)
    {
        growEdges(m_edgeCapacity * 2);
    }
    int id = m_edgeCount;
    m_edges[id].id = id;
    m_edges[id].from = from;
    m_edges[id].to = to;
    m_edges[id].weight = weight;
    m_edges[id].capacity = capacity;
    m_edges[id].directed = m_directed;
    ++m_edgeCount;

    addAdjacency(from, id);
    if (!m_directed && to != from)
    {
        addAdjacency(to, id);
    }
    return id;
}

int Graph::vertexCount() const
{
    return m_vertexCount;
}

int Graph::edgeCount() const
{
    return m_edgeCount;
}

bool Graph::isDirected() const
{
    return m_directed;
}

const GraphVertex* Graph::vertexAt(int id) const
{
    if (!isValidVertex(id))
    {
        return nullptr;
    }
    return &m_vertices[id];
}

const GraphEdge* Graph::edgeAt(int id) const
{
    if (id < 0 || id >= m_edgeCount)
    {
        return nullptr;
    }
    return &m_edges[id];
}

int Graph::degree(int vertexId) const
{
    return adjacencyCount(vertexId);
}

int Graph::adjacencyCount(int vertexId) const
{
    if (!isValidVertex(vertexId))
    {
        return 0;
    }
    return m_adjacency[vertexId]->size();
}

int Graph::adjacentEdge(int vertexId, int index) const
{
    if (!isValidVertex(vertexId))
    {
        return kNull;
    }
    return m_adjacency[vertexId]->get(index);
}

int Graph::otherEnd(int edgeId, int vertexId) const
{
    const GraphEdge* edge = edgeAt(edgeId);
    if (edge == nullptr)
    {
        return kNull;
    }
    if (edge->from == vertexId)
    {
        return edge->to;
    }
    if (edge->to == vertexId)
    {
        return edge->from;
    }
    return kNull;
}

bool Graph::isValidVertex(int id) const
{
    return id >= 0 && id < m_vertexCount;
}

void Graph::addAdjacency(int vertexId, int edgeId)
{
    m_adjacency[vertexId]->push(edgeId);
}

void Graph::growVertices(int newCapacity)
{
    GraphVertex* newVertices = new GraphVertex[newCapacity];
    EdgeArray** newAdjacency = new EdgeArray * [newCapacity];
    for (int i = 0; i < newCapacity; ++i)
    {
        newAdjacency[i] = nullptr;
    }
    for (int i = 0; i < m_vertexCount; ++i)
    {
        newVertices[i] = m_vertices[i];
        newAdjacency[i] = m_adjacency[i];
    }
    delete[] m_vertices;
    delete[] m_adjacency;
    m_vertices = newVertices;
    m_adjacency = newAdjacency;
    m_vertexCapacity = newCapacity;
}

void Graph::growEdges(int newCapacity)
{
    GraphEdge* newEdges = new GraphEdge[newCapacity];
    for (int i = 0; i < m_edgeCount; ++i)
    {
        newEdges[i] = m_edges[i];
    }
    delete[] m_edges;
    m_edges = newEdges;
    m_edgeCapacity = newCapacity;
}

void Graph::freeStorage()
{
    if (m_adjacency != nullptr)
    {
        for (int i = 0; i < m_vertexCapacity; ++i)
        {
            delete m_adjacency[i];
        }
        delete[] m_adjacency;
    }
    delete[] m_vertices;
    delete[] m_edges;
    m_adjacency = nullptr;
    m_vertices = nullptr;
    m_edges = nullptr;
    m_vertexCount = 0;
    m_vertexCapacity = 0;
    m_edgeCount = 0;
    m_edgeCapacity = 0;
}