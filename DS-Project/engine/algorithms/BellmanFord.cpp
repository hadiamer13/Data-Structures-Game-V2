#include "./BellmanFord.h"

#include "../../contracts/Util.h"

namespace
{
    // Values written to AlgoState::phase by Bellman-Ford.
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
}

BellmanFord::BellmanFord()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_pass = 1;
    m_arc = 0;
    m_arcCount = 0;
    m_reason = Reason::None;
    m_changed = false;
    m_negCycle = false;
    m_finished = true;
}

void BellmanFord::init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_pass = 1;
    m_arc = 0;
    m_arcCount = 0;
    m_reason = Reason::Ok;
    m_changed = false;
    m_negCycle = false;
    m_finished = false;

    if (g->isDirected())
    {
        m_arcCount = g->edgeCount();
    }
    else
    {
        m_arcCount = 2 * g->edgeCount();
    }

    resetState(m_state);
    m_state->algorithm = AlgoName::BellmanFord;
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
        return;
    }

    m_state->dist.set(source, 0);
    m_state->visited.set(source, StateConst::Visited);
    m_state->current = source;
}

bool BellmanFord::step()
{
    if (m_finished)
    {
        return false;
    }

    if (m_arc == 0)
    {
        emitEvent(m_log, makeEvent(EventType::PASS_START, kNull, kNull, kNull, m_pass, kNull));
    }

    if (m_arc < m_arcCount)
    {
        relaxArc(m_arc);
        ++m_arc;
    }

    if (m_finished)
    {
        return true;
    }
    if (m_arc >= m_arcCount)
    {
        endPass();
    }
    return true;
}

void BellmanFord::run()
{
    while (step())
    {
    }
}

bool BellmanFord::isFinished() const
{
    return m_finished;
}

int BellmanFord::currentPass() const
{
    return m_pass;
}

bool BellmanFord::hasNegativeCycle() const
{
    return m_negCycle;
}

int BellmanFord::distanceTo(int vertex) const
{
    if (m_graph == nullptr || m_graph->vertexAt(vertex) == nullptr)
    {
        return kInfDist;
    }
    return m_state->dist.get(vertex);
}

int BellmanFord::parentOf(int vertex) const
{
    if (m_graph == nullptr || m_graph->vertexAt(vertex) == nullptr)
    {
        return kNull;
    }
    return m_state->parent.get(vertex);
}

bool BellmanFord::pathTo(int target, IntArray* outVertices, int* outCost)
{
    if (outVertices == nullptr || outCost == nullptr)
    {
        return false;
    }
    outVertices->clear();
    if (m_graph == nullptr || m_graph->vertexAt(target) == nullptr)
    {
        return false;
    }
    if (m_negCycle || m_state->dist.get(target) >= kInfDist)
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

bool BellmanFord::pathEdgesTo(int target, IntArray* outEdges)
{
    if (outEdges == nullptr)
    {
        return false;
    }
    outEdges->clear();
    if (m_graph == nullptr || m_graph->vertexAt(target) == nullptr)
    {
        return false;
    }
    if (m_negCycle || m_state->dist.get(target) >= kInfDist)
    {
        return false;
    }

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

int BellmanFord::lastReason() const
{
    return m_reason;
}

int BellmanFord::edgeOfArc(int arc) const
{
    if (m_graph->isDirected())
    {
        return arc;
    }
    return arc / 2;
}

bool BellmanFord::isReversedArc(int arc) const
{
    return !m_graph->isDirected() && arc % 2 == 1;
}

void BellmanFord::relaxArc(int arc)
{
    int edgeId = edgeOfArc(arc);
    const GraphEdge* edge = m_graph->edgeAt(edgeId);
    if (edge == nullptr)
    {
        return;
    }

    int from = edge->from;
    int to = edge->to;
    if (isReversedArc(arc))
    {
        swapInt(&from, &to);
    }

    int du = m_state->dist.get(from);
    if (du >= kInfDist)
    {
        return;
    }
    if (edge->weight > 0 && edge->weight > kInfDist - du)
    {
        return;
    }

    int candidate = du + edge->weight;
    int oldDist = m_state->dist.get(to);
    if (candidate >= oldDist)
    {
        return;
    }

    if (m_pass == m_graph->vertexCount())
    {
        // Still relaxable on the check pass: a negative cycle is reachable from the source.
        m_negCycle = true;
        m_reason = Reason::NegativeCycle;
        emitEvent(m_log, makeEvent(EventType::NEG_CYCLE, to, edgeId, from, kNull, kNull));
        finish();
        return;
    }

    m_state->dist.set(to, candidate);
    m_state->parent.set(to, from);
    m_parentEdge.set(to, edgeId);
    m_state->visited.set(to, StateConst::Visited);
    m_state->current = to;
    m_changed = true;
    emitEvent(m_log, makeEvent(EventType::RELAX, to, edgeId, from, oldDist, candidate));
}

void BellmanFord::endPass()
{
    emitEvent(m_log, makeEvent(EventType::PASS_END, kNull, kNull, kNull, m_pass, m_changed ? 1 : 0));

    if (m_pass == m_graph->vertexCount() || !m_changed)
    {
        finish();
        return;
    }

    ++m_pass;
    m_arc = 0;
    m_changed = false;
}

void BellmanFord::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}