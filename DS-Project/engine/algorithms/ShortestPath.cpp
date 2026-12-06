#include "./ShortestPath.h"

namespace
{
    // Values written to AlgoState::phase by Dijkstra.
    inline const int PhaseRunning = 0;
    inline const int PhaseDone = 1;

    // Appends an event to the log. Passing nullptr disables logging.
    void emitEvent(AlgoEventArray* log, const AlgoEvent& event)
    {
        if (log != nullptr)
        {
            log->push(event);
        }
    }

    // Returns the vertex reached by following an edge from the vertex from, or kNull if the edge is unknown.
    int neighbourOf(const Graph* g, int edge, int from)
    {
        const GraphEdge* e = g->edgeAt(edge);
        if (e == nullptr)
        {
            return kNull;
        }
        if (g->isDirected())
        {
            return e->to;
        }
        return g->otherEnd(edge, from);
    }
}

Dijkstra::Dijkstra()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_reason = Reason::None;
    m_finished = true;
}

bool Dijkstra::init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_finished = false;
    m_reason = Reason::None;

    resetState(m_state);
    m_state->algorithm = AlgoName::Dijkstra;
    m_state->phase = PhaseRunning;

    m_parentEdge.clear();
    int vertexCount = g->vertexCount();
    for (int v = 0; v < vertexCount; ++v)
    {
        m_state->visited.push(StateConst::Unvisited);
        m_state->dist.push(kInfDist);
        m_state->parent.push(kNull);
        m_parentEdge.push(kNull);
    }

    if (g->vertexAt(source) == nullptr)
    {
        m_reason = Reason::InvalidInput;
        m_finished = true;
        m_state->phase = PhaseDone;
        return false;
    }

    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        if (edge != nullptr && edge->weight < 0)
        {
            m_reason = Reason::NegativeEdge;
            m_finished = true;
            m_state->phase = PhaseDone;
            return false;
        }
    }

    m_state->dist.set(source, 0);
    m_heap.init(vertexCount);
    m_heap.push(0, source);
    emitEvent(m_log, makeEvent(EventType::PUSH, source, kNull, kNull, kNull, kNull));

    m_reason = Reason::Ok;
    return true;
}

bool Dijkstra::step()
{
    if (m_finished)
    {
        return false;
    }

    // Lazy deletion: skip heap entries for vertices that are already settled.
    int key = kNull;
    int u = kNull;
    while (true)
    {
        if (!m_heap.pop(&key, &u))
        {
            finish();
            return false;
        }
        if (m_state->visited.get(u) != StateConst::Visited)
        {
            break;
        }
    }

    settleVertex(u);
    return true;
}

void Dijkstra::run()
{
    while (step())
    {
    }
}

bool Dijkstra::isFinished() const
{
    return m_finished;
}

int Dijkstra::distanceTo(int vertex) const
{
    if (!isValidVertex(vertex))
    {
        return kInfDist;
    }
    return m_state->dist.get(vertex);
}

int Dijkstra::parentOf(int vertex) const
{
    if (!isValidVertex(vertex))
    {
        return kNull;
    }
    return m_state->parent.get(vertex);
}

bool Dijkstra::isSettled(int vertex) const
{
    if (!isValidVertex(vertex))
    {
        return false;
    }
    return m_state->visited.get(vertex) == StateConst::Visited;
}

bool Dijkstra::pathTo(int target, IntArray* outVertices, int* outCost)
{
    if (outVertices == nullptr || outCost == nullptr)
    {
        return false;
    }
    outVertices->clear();
    if (!isValidVertex(target) || m_state->dist.get(target) >= kInfDist)
    {
        return false;
    }

    int v = target;
    int steps = 0;
    while (v != kNull && steps <= m_graph->vertexCount())
    {
        outVertices->push(v);
        v = m_state->parent.get(v);
        ++steps;
    }

    int n = outVertices->size();
    for (int i = 0; i < n / 2; ++i)
    {
        int front = outVertices->get(i);
        int back = outVertices->get(n - 1 - i);
        outVertices->set(i, back);
        outVertices->set(n - 1 - i, front);
    }

    *outCost = m_state->dist.get(target);
    return true;
}

bool Dijkstra::pathEdgesTo(int target, IntArray* outEdges) const
{
    if (outEdges == nullptr)
    {
        return false;
    }
    outEdges->clear();
    if (!isValidVertex(target) || m_state->dist.get(target) >= kInfDist)
    {
        return false;
    }

    // Walk back from the target along the recorded edges, then reverse into source-to-target order.
    int v = target;
    int steps = 0;
    while (m_state->parent.get(v) != kNull)
    {
        if (steps > m_graph->vertexCount())
        {
            outEdges->clear();
            return false;
        }
        outEdges->push(m_parentEdge.get(v));
        v = m_state->parent.get(v);
        ++steps;
    }

    int n = outEdges->size();
    for (int i = 0; i < n / 2; ++i)
    {
        int front = outEdges->get(i);
        int back = outEdges->get(n - 1 - i);
        outEdges->set(i, back);
        outEdges->set(n - 1 - i, front);
    }
    return true;
}

int Dijkstra::candidateCount() const
{
    if (m_graph == nullptr)
    {
        return 0;
    }
    int count = 0;
    for (int v = 0; v < m_graph->vertexCount(); ++v)
    {
        if (isCandidate(v))
        {
            ++count;
        }
    }
    return count;
}

bool Dijkstra::candidateAt(int i, int* outId) const
{
    if (outId == nullptr || m_graph == nullptr || i < 0)
    {
        return false;
    }
    int seen = 0;
    for (int v = 0; v < m_graph->vertexCount(); ++v)
    {
        if (isCandidate(v))
        {
            if (seen == i)
            {
                *outId = v;
                return true;
            }
            ++seen;
        }
    }
    return false;
}

bool Dijkstra::bestChoices(IntArray* out) const
{
    if (out == nullptr)
    {
        return false;
    }
    out->clear();
    if (m_graph == nullptr)
    {
        return false;
    }

    int best = kInfDist;
    for (int v = 0; v < m_graph->vertexCount(); ++v)
    {
        if (isCandidate(v) && m_state->dist.get(v) < best)
        {
            best = m_state->dist.get(v);
        }
    }
    if (best == kInfDist)
    {
        return false;
    }

    for (int v = 0; v < m_graph->vertexCount(); ++v)
    {
        if (isCandidate(v) && m_state->dist.get(v) == best)
        {
            out->push(v);
        }
    }
    return true;
}

bool Dijkstra::applyChoice(int vertex)
{
    if (m_finished)
    {
        return false;
    }
    IntArray choices;
    if (!bestChoices(&choices))
    {
        return false;
    }
    for (int i = 0; i < choices.size(); ++i)
    {
        if (choices.get(i) == vertex)
        {
            settleVertex(vertex);
            return true;
        }
    }
    return false;
}

int Dijkstra::lastReason() const
{
    return m_reason;
}

bool Dijkstra::isValidVertex(int vertex) const
{
    return m_graph != nullptr && m_graph->vertexAt(vertex) != nullptr;
}

bool Dijkstra::isCandidate(int vertex) const
{
    if (!isValidVertex(vertex))
    {
        return false;
    }
    if (m_state->visited.get(vertex) == StateConst::Visited)
    {
        return false;
    }
    return m_state->dist.get(vertex) < kInfDist;
}

void Dijkstra::relaxEdgesOf(int u)
{
    int du = m_state->dist.get(u);
    int count = m_graph->adjacencyCount(u);

    for (int i = 0; i < count; ++i)
    {
        int edge = m_graph->adjacentEdge(u, i);
        const GraphEdge* e = m_graph->edgeAt(edge);
        if (e == nullptr)
        {
            continue;
        }
        int v = neighbourOf(m_graph, edge, u);
        if (v == kNull)
        {
            continue;
        }

        // Overflow guard: if du + w would exceed kInfDist, do not relax this edge.
        if (e->weight > kInfDist - du)
        {
            continue;
        }

        int candidate = du + e->weight;
        int oldDist = m_state->dist.get(v);
        if (candidate < oldDist)
        {
            m_state->dist.set(v, candidate);
            m_state->parent.set(v, u);
            m_parentEdge.set(v, edge);
            m_heap.push(candidate, v);
            emitEvent(m_log, makeEvent(EventType::RELAX, v, edge, kNull, oldDist, candidate));
        }
    }
}

// Settles one vertex, relaxes its streets, and finishes when no unsettled district can still be reached.
void Dijkstra::settleVertex(int u)
{
    m_state->visited.set(u, StateConst::Visited);
    m_state->current = u;
    emitEvent(m_log, makeEvent(EventType::SETTLE, u, kNull, kNull, m_state->dist.get(u), kNull));
    relaxEdgesOf(u);
    if (candidateCount() == 0)
    {
        finish();
    }
}

void Dijkstra::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}