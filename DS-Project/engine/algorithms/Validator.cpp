#include "./Validator.h"

#include "../UnionFind.h"

namespace
{
    // Colour values accepted by checkBipartite.
    inline const int kColourZero = 0;
    inline const int kColourOne = 1;

    // Returns true if id names a vertex of g.
    bool isVertex(const Graph* g, int id)
    {
        return g->vertexAt(id) != nullptr;
    }

    // Writes the smallest weight of an edge that runs from 'from' to 'to'.
    // Undirected edges match in either direction. Returns false if no such edge exists.
    bool cheapestWeight(const Graph* g, int from, int to, int* outWeight)
    {
        bool found = false;
        int best = 0;
        int count = g->adjacencyCount(from);
        for (int i = 0; i < count; ++i)
        {
            int edgeId = g->adjacentEdge(from, i);
            const GraphEdge* edge = g->edgeAt(edgeId);
            if (edge == nullptr || g->otherEnd(edgeId, from) != to)
            {
                continue;
            }
            if (!found || edge->weight < best)
            {
                best = edge->weight;
            }
            found = true;
        }
        if (found)
        {
            *outWeight = best;
        }
        return found;
    }

    // Returns true if an edge runs from 'from' to 'to'.
    bool hasEdge(const Graph* g, int from, int to)
    {
        int ignored = 0;
        return cheapestWeight(g, from, to, &ignored);
    }

    // Follows parent links from v back to the source. Every link must join a visited vertex by a real edge.
    bool linkedToSource(const Graph* g, const IntArray* visited, const IntArray* parent, int v, int source)
    {
        int current = v;
        int steps = 0;
        while (current != source)
        {
            // More steps than vertices means the parent links loop.
            if (steps > g->vertexCount())
            {
                return false;
            }
            int p = parent->get(current);
            if (!isVertex(g, p) || visited->get(p) != StateConst::Visited || !hasEdge(g, p, current))
            {
                return false;
            }
            current = p;
            ++steps;
        }
        return true;
    }

    // Counts connected components of g with one edge and/or one vertex removed (kNull removes nothing).
    int countComponentsWithout(const Graph* g, int skipEdge, int skipVertex)
    {
        UnionFind uf;
        uf.init(g->vertexCount());
        for (int e = 0; e < g->edgeCount(); ++e)
        {
            const GraphEdge* edge = g->edgeAt(e);
            if (e == skipEdge || edge->from == skipVertex || edge->to == skipVertex)
            {
                continue;
            }
            uf.unite(edge->from, edge->to);
        }
        int count = uf.componentCount();
        if (skipVertex != kNull)
        {
            // The removed vertex is still a singleton set inside the union-find, so drop it from the count.
            --count;
        }
        return count;
    }
}

Validator::Validator()
{
    m_reason = Reason::None;
}

int Validator::lastReason() const
{
    return m_reason;
}

bool Validator::fail(int reason)
{
    m_reason = reason;
    return false;
}

bool Validator::pass()
{
    m_reason = Reason::Ok;
    return true;
}

bool Validator::checkTraversal(const Graph* g, const IntArray* visited, const IntArray* parent, int source)
{
    if (g == nullptr || visited == nullptr || parent == nullptr)
    {
        return fail(Reason::InvalidInput);
    }
    int n = g->vertexCount();
    if (visited->size() != n || parent->size() != n || !isVertex(g, source))
    {
        return fail(Reason::InvalidInput);
    }
    if (visited->get(source) != StateConst::Visited)
    {
        return fail(Reason::InvalidInput);
    }
    for (int v = 0; v < n; ++v)
    {
        if (visited->get(v) != StateConst::Visited)
        {
            continue;
        }
        if (!linkedToSource(g, visited, parent, v, source))
        {
            return fail(Reason::InvalidInput);
        }
    }
    return pass();
}

bool Validator::checkPath(const Graph* g, const IntArray* path, int cost, int source, int target)
{
    if (g == nullptr || path == nullptr)
    {
        return fail(Reason::InvalidInput);
    }
    int length = path->size();
    if (length == 0 || path->get(0) != source || path->get(length - 1) != target)
    {
        return fail(Reason::InvalidInput);
    }

    int total = 0;
    for (int i = 0; i < length; ++i)
    {
        if (!isVertex(g, path->get(i)))
        {
            return fail(Reason::InvalidInput);
        }
    }
    for (int i = 0; i + 1 < length; ++i)
    {
        int weight = 0;
        if (!cheapestWeight(g, path->get(i), path->get(i + 1), &weight))
        {
            return fail(Reason::InvalidInput);
        }
        total = total + weight;
    }

    if (total != cost)
    {
        return fail(Reason::InvalidInput);
    }
    return pass();
}

bool Validator::checkMst(const Graph* g, const IntArray* edges, int totalWeight, bool isForest)
{
    if (g == nullptr || edges == nullptr || g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }

    int n = g->vertexCount();
    UnionFind chosenSet;
    chosenSet.init(n);
    int sum = 0;
    for (int i = 0; i < edges->size(); ++i)
    {
        const GraphEdge* edge = g->edgeAt(edges->get(i));
        if (edge == nullptr)
        {
            return fail(Reason::InvalidInput);
        }
        // A rejected union means this edge closes a cycle or repeats an edge already chosen.
        if (!chosenSet.unite(edge->from, edge->to))
        {
            return fail(Reason::InvalidInput);
        }
        sum = sum + edge->weight;
    }
    if (sum != totalWeight)
    {
        return fail(Reason::InvalidInput);
    }

    UnionFind graphSet;
    graphSet.init(n);
    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        graphSet.unite(edge->from, edge->to);
    }
    int graphComponents = graphSet.componentCount();

    if (isForest)
    {
        // A spanning forest has one tree per graph component, so V - components edges.
        if (edges->size() != n - graphComponents)
        {
            return fail(Reason::InvalidInput);
        }
    }
    else
    {
        if (graphComponents != 1)
        {
            return fail(Reason::Disconnected);
        }
        if (edges->size() != n - 1 || chosenSet.componentCount() != 1)
        {
            return fail(Reason::InvalidInput);
        }
    }
    return pass();
}

bool Validator::checkMstAgreement(int kruskalWeight, int primWeight)
{
    if (kruskalWeight != primWeight)
    {
        return fail(Reason::InvalidInput);
    }
    return pass();
}

bool Validator::checkTopoOrder(const Graph* g, const IntArray* order)
{
    if (g == nullptr || order == nullptr || !g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }

    int n = g->vertexCount();
    IntArray position;
    for (int v = 0; v < n; ++v)
    {
        position.push(kNull);
    }
    for (int i = 0; i < order->size(); ++i)
    {
        int v = order->get(i);
        if (!isVertex(g, v) || position.get(v) != kNull)
        {
            return fail(Reason::InvalidInput);
        }
        position.set(v, i);
    }

    // A vertex missing from the output means Kahn could not finish: the graph has a directed cycle.
    if (order->size() != n)
    {
        return fail(Reason::NotDag);
    }

    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        if (position.get(edge->from) >= position.get(edge->to))
        {
            return fail(Reason::InvalidInput);
        }
    }
    return pass();
}

bool Validator::checkBipartite(const Graph* g, const IntArray* colors)
{
    if (g == nullptr || colors == nullptr || g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }
    if (colors->size() != g->vertexCount())
    {
        return fail(Reason::InvalidInput);
    }
    for (int v = 0; v < g->vertexCount(); ++v)
    {
        int c = colors->get(v);
        if (c != kColourZero && c != kColourOne)
        {
            return fail(Reason::InvalidInput);
        }
    }
    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        if (colors->get(edge->from) == colors->get(edge->to))
        {
            return fail(Reason::NotBipartite);
        }
    }
    return pass();
}

bool Validator::checkBipartiteConflict(const Graph* g, const IntArray* colors, int conflictEdge)
{
    if (g == nullptr || colors == nullptr || g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }
    const GraphEdge* edge = g->edgeAt(conflictEdge);
    if (edge == nullptr)
    {
        return fail(Reason::InvalidInput);
    }
    int a = colors->get(edge->from);
    int b = colors->get(edge->to);
    if (a == kNull || b == kNull || a != b)
    {
        return fail(Reason::InvalidInput);
    }
    return pass();
}

bool Validator::checkCutVertices(const Graph* g, const IntArray* articulation, const IntArray* bridges)
{
    if (g == nullptr || articulation == nullptr || bridges == nullptr || g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }

    int base = countComponentsWithout(g, kNull, kNull);

    for (int i = 0; i < bridges->size(); ++i)
    {
        int e = bridges->get(i);
        if (g->edgeAt(e) == nullptr)
        {
            return fail(Reason::InvalidInput);
        }
        if (countComponentsWithout(g, e, kNull) != base + 1)
        {
            return fail(Reason::InvalidInput);
        }
    }

    for (int i = 0; i < articulation->size(); ++i)
    {
        int v = articulation->get(i);
        if (!isVertex(g, v))
        {
            return fail(Reason::InvalidInput);
        }
        if (countComponentsWithout(g, kNull, v) <= base)
        {
            return fail(Reason::InvalidInput);
        }
    }
    return pass();
}

bool Validator::checkMaxFlow(const Graph* g, const IntArray* flowPerEdge, int flowValue, int minCutCapacity,
    int source, int sink)
{
    if (g == nullptr || flowPerEdge == nullptr || !g->isDirected())
    {
        return fail(Reason::InvalidInput);
    }
    if (!isVertex(g, source) || !isVertex(g, sink))
    {
        return fail(Reason::InvalidInput);
    }
    if (flowPerEdge->size() != g->edgeCount())
    {
        return fail(Reason::InvalidInput);
    }

    if (source == sink)
    {
        // Equal terminals carry no flow and have an empty cut.
        if (flowValue != 0 || minCutCapacity != 0)
        {
            return fail(Reason::InvalidInput);
        }
        return pass();
    }

    // netInflow[v] = inflow minus outflow at v, summed over all edges.
    IntArray netInflow;
    for (int v = 0; v < g->vertexCount(); ++v)
    {
        netInflow.push(0);
    }
    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        int f = flowPerEdge->get(e);
        if (f < 0 || f > edge->capacity)
        {
            return fail(Reason::InvalidInput);
        }
        netInflow.set(edge->to, netInflow.get(edge->to) + f);
        netInflow.set(edge->from, netInflow.get(edge->from) - f);
    }

    for (int v = 0; v < g->vertexCount(); ++v)
    {
        if (v == source || v == sink)
        {
            continue;
        }
        if (netInflow.get(v) != 0)
        {
            return fail(Reason::InvalidInput);
        }
    }

    // The source emits flowValue and the sink absorbs flowValue.
    if (netInflow.get(source) != -flowValue || netInflow.get(sink) != flowValue)
    {
        return fail(Reason::InvalidInput);
    }
    if (flowValue != minCutCapacity)
    {
        return fail(Reason::InvalidInput);
    }
    return pass();
}
