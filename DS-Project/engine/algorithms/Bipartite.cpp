#include "./Bipartite.h"

namespace
{
    // Values written to AlgoState::phase by the bipartite check.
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

BipartiteChecker::BipartiteChecker()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_scanNext = 0;
    m_conflictEdge = kNull;
    m_bipartite = false;
    m_finished = true;
}

void BipartiteChecker::init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_queue.clear();
    m_scanNext = 0;
    m_conflictEdge = kNull;
    m_bipartite = true;
    m_finished = false;

    resetState(m_state);
    m_state->algorithm = AlgoName::Bipartite;
    m_state->phase = PhaseRunning;

    if (g->isDirected())
    {
        // Invalid input: the two-colouring check is defined for undirected graphs only.
        m_bipartite = false;
        m_finished = true;
        m_state->phase = PhaseDone;
        return;
    }

    int vertexCount = g->vertexCount();
    for (int v = 0; v < vertexCount; ++v)
    {
        m_state->color.push(kNull);
    }

    if (g->vertexAt(source) != nullptr)
    {
        colourVertex(source, 0);
    }
}

bool BipartiteChecker::step()
{
    if (m_finished)
    {
        return false;
    }
    if (m_queue.isEmpty())
    {
        if (!startNextComponent())
        {
            finish();
            return false;
        }
        return true;
    }

    int u = m_queue.dequeue();
    m_state->current = u;
    if (!processVertex(u))
    {
        finish();
    }
    return true;
}

void BipartiteChecker::run()
{
    while (step())
    {
    }
}

bool BipartiteChecker::isFinished() const
{
    return m_finished;
}

bool BipartiteChecker::isBipartite() const
{
    return m_bipartite;
}

int BipartiteChecker::colorOf(int vertex) const
{
    if (m_state == nullptr)
    {
        return kNull;
    }
    return m_state->color.get(vertex);
}

int BipartiteChecker::conflictEdge() const
{
    return m_conflictEdge;
}

void BipartiteChecker::colourVertex(int vertex, int colour)
{
    m_state->color.set(vertex, colour);
    m_queue.enqueue(vertex);
    emitEvent(m_log, makeEvent(EventType::COLOR, vertex, kNull, kNull, colour, kNull));
}

bool BipartiteChecker::startNextComponent()
{
    int vertexCount = m_graph->vertexCount();
    while (m_scanNext < vertexCount)
    {
        if (m_state->color.get(m_scanNext) == kNull)
        {
            colourVertex(m_scanNext, 0);
            return true;
        }
        ++m_scanNext;
    }
    return false;
}

bool BipartiteChecker::processVertex(int u)
{
    int uColour = m_state->color.get(u);
    int count = m_graph->adjacencyCount(u);

    for (int i = 0; i < count; ++i)
    {
        int edge = m_graph->adjacentEdge(u, i);
        int w = m_graph->otherEnd(edge, u);
        if (w == kNull)
        {
            continue;
        }

        int wColour = m_state->color.get(w);
        if (wColour == kNull)
        {
            colourVertex(w, 1 - uColour);
        }
        else if (wColour == uColour)
        {
            // Covers self loops too: a loop joins u to itself, so both ends share a colour.
            m_conflictEdge = edge;
            m_bipartite = false;
            emitEvent(m_log, makeEvent(EventType::CONFLICT, u, edge, w, kNull, kNull));
            return false;
        }
    }
    return true;
}

void BipartiteChecker::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}