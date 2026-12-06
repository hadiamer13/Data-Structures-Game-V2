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
            enqueueReady(v);
        }
    }
}

bool KahnTopoSort::step()
{
    if (m_finished)
    {
        return false;
    }
    if (readyEmpty())
    {
        finish();
        return false;
    }
    processFront();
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
    if (m_state == nullptr)
    {
        return 0;
    }
    return m_state->order.size();
}

int KahnTopoSort::orderAt(int index) const
{
    if (m_state == nullptr)
    {
        return kNull;
    }
    return m_state->order.get(index);
}

bool KahnTopoSort::bestChoices(IntArray* out) const
{
    if (out == nullptr)
    {
        return false;
    }
    out->clear();
    if (m_state == nullptr || m_finished)
    {
        return false;
    }
    for (int p = m_state->queueHead; p < m_state->queue.size(); ++p)
    {
        out->push(m_state->queue.get(p));
    }
    return out->size() > 0;
}

bool KahnTopoSort::applyChoice(int vertex)
{
    if (m_finished || readyEmpty())
    {
        return false;
    }

    int head = m_state->queueHead;
    int found = kNull;
    for (int p = head; p < m_state->queue.size(); ++p)
    {
        if (m_state->queue.get(p) == vertex)
        {
            found = p;
            break;
        }
    }
    if (found == kNull)
    {
        return false;
    }

    // Any ready order is valid for Kahn, so the chosen district simply swaps to the front.
    if (found != head)
    {
        int atHead = m_state->queue.get(head);
        m_state->queue.set(found, atHead);
        m_state->queue.set(head, vertex);
    }
    processFront();
    return true;
}

void KahnTopoSort::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;

    int stuck = m_graph->vertexCount() - m_state->order.size();
    if (stuck > 0)
    {
        m_cycle = true;
        emitEvent(m_log, makeEvent(EventType::CYCLE_FOUND, kNull, kNull, kNull, stuck, kNull));
    }
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

// Takes the district at the front of the ready list, emits it into the order, and releases its streets.
void KahnTopoSort::processFront()
{
    int u = m_state->queue.get(m_state->queueHead);
    ++m_state->queueHead;
    m_state->order.push(u);
    m_state->current = u;
    emitEvent(m_log, makeEvent(EventType::ORDER_EMIT, u, kNull, kNull, kNull, kNull));
    releaseOutEdges(u);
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
            enqueueReady(to);
        }
    }
}

void KahnTopoSort::enqueueReady(int vertex)
{
    m_state->queue.push(vertex);
    emitEvent(m_log, makeEvent(EventType::PUSH, vertex, kNull, kNull, kNull, kNull));
}

bool KahnTopoSort::readyEmpty() const
{
    return m_state->queueHead >= m_state->queue.size();
}