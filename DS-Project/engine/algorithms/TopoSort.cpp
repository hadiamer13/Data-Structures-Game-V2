#include "./TopoSort.h"

namespace
{
    // Values written to AlgoState::phase by the topological sort.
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

KahnTopoSort::KahnTopoSort()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_finished = true;
    m_cycle = false;
}

void KahnTopoSort::init(const Graph* g, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_indegree.clear();
    m_order.clear();
    m_queue.clear();
    m_finished = false;
    m_cycle = false;

    resetState(m_state);
    m_state->algorithm = AlgoName::Kahn;
    m_state->phase = PhaseRunning;

    if (!g->isDirected())
    {
        // Invalid input: topological order is defined only for directed graphs.
        m_finished = true;
        m_cycle = true;
        m_state->phase = PhaseDone;
        return;
    }

    int vertexCount = g->vertexCount();
    for (int v = 0; v < vertexCount; ++v)
    {
        m_indegree.push(0);
    }
    for (int e = 0; e < g->edgeCount(); ++e)
    {
        const GraphEdge* edge = g->edgeAt(e);
        if (edge != nullptr)
        {
            m_indegree.set(edge->to, m_indegree.get(edge->to) + 1);
        }
    }

    for (int v = 0; v < vertexCount; ++v)
    {
        if (m_indegree.get(v) == 0)
        {
            m_queue.enqueue(v);
            emitEvent(m_log, makeEvent(EventType::PUSH, v, kNull, kNull, kNull, kNull));
        }
    }
}

bool KahnTopoSort::step()
{
    if (m_finished)
    {
        return false;
    }
    if (m_queue.isEmpty())
    {
        finish();
        return false;
    }

    int u = m_queue.dequeue();
    m_order.push(u);
    m_state->current = u;
    emitEvent(m_log, makeEvent(EventType::ORDER_EMIT, u, kNull, kNull, kNull, kNull));
    releaseOutEdges(u);
    return true;
}

void KahnTopoSort::run()
{
    while (step())
    {
    }
}

bool KahnTopoSort::isFinished() const
{
    return m_finished;
}

bool KahnTopoSort::hasCycle() const
{
    return m_cycle;
}

int KahnTopoSort::orderCount() const
{
    return m_order.size();
}

int KahnTopoSort::orderAt(int index) const
{
    return m_order.get(index);
}

void KahnTopoSort::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;

    int stuck = m_graph->vertexCount() - m_order.size();
    if (stuck > 0)
    {
        m_cycle = true;
        emitEvent(m_log, makeEvent(EventType::CYCLE_FOUND, kNull, kNull, kNull, stuck, kNull));
    }
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

void KahnTopoSort::releaseOutEdges(int u)
{
    int count = m_graph->adjacencyCount(u);
    for (int i = 0; i < count; ++i)
    {
        const GraphEdge* edge = m_graph->edgeAt(m_graph->adjacentEdge(u, i));
        if (edge == nullptr)
        {
            continue;
        }
        int to = edge->to;
        int remaining = m_indegree.get(to) - 1;
        m_indegree.set(to, remaining);
        if (remaining == 0)
        {
            m_queue.enqueue(to);
            emitEvent(m_log, makeEvent(EventType::PUSH, to, kNull, kNull, kNull, kNull));
        }
    }
}