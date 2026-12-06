#include "./Traversal.h"

namespace
{
    // Values written to AlgoState::phase by the traversal algorithms.
    inline const int PhaseExploring = 0;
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

    // Resets the state for a traversal of vertexCount vertices.
    void prepareState(AlgoState* state, int vertexCount)
    {
        resetState(state);
        state->algorithm = AlgoName::Traversal;
        state->phase = PhaseExploring;
        for (int i = 0; i < vertexCount; ++i)
        {
            state->visited.push(StateConst::Unvisited);
            state->dist.push(kInfDist);
            state->parent.push(kNull);
        }
    }
}

// ---------------------------------------------------------------- BfsTraversal

BfsTraversal::BfsTraversal()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_head = 0;
    m_current = kNull;
    m_edgeCursor = 0;
    m_reachable = 0;
    m_finished = true;
}

void BfsTraversal::init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_head = 0;
    m_current = kNull;
    m_edgeCursor = 0;
    m_reachable = 0;
    m_finished = false;

    prepareState(m_state, g->vertexCount());

    if (g->vertexAt(source) == nullptr)
    {
        m_finished = true;
        m_state->phase = PhaseDone;
        return;
    }

    m_state->visited.set(source, StateConst::Visited);
    m_state->dist.set(source, 0);
    m_state->queue.push(source);
    m_reachable = 1;
    emitEvent(m_log, makeEvent(EventType::PUSH, source, kNull, kNull, kNull, kNull));
}

bool BfsTraversal::step()
{
    if (m_finished)
    {
        return false;
    }
    if (m_current == kNull)
    {
        return popNext();
    }
    if (m_edgeCursor < m_graph->adjacencyCount(m_current))
    {
        examineEdge();
        return true;
    }
    m_current = kNull;
    if (m_head >= m_state->queue.size())
    {
        finishTraversal();
    }
    return true;
}

void BfsTraversal::run()
{
    while (step())
    {
    }
}

bool BfsTraversal::isFinished() const
{
    return m_finished;
}

int BfsTraversal::reachableCount() const
{
    return m_reachable;
}

int BfsTraversal::levelOf(int vertex) const
{
    if (m_state == nullptr || m_state->visited.get(vertex) != StateConst::Visited)
    {
        return kNull;
    }
    return m_state->dist.get(vertex);
}

int BfsTraversal::parentOf(int vertex) const
{
    if (m_state == nullptr)
    {
        return kNull;
    }
    return m_state->parent.get(vertex);
}

int BfsTraversal::queueHead() const
{
    return m_head;
}

int BfsTraversal::candidateCount() const
{
    if (m_state == nullptr || m_finished || m_current != kNull)
    {
        return 0;
    }
    return m_state->queue.size() - m_head;
}

bool BfsTraversal::candidateAt(int i, int* outId) const
{
    if (outId == nullptr || i < 0 || i >= candidateCount())
    {
        return false;
    }
    *outId = m_state->queue.get(m_head + i);
    return true;
}

bool BfsTraversal::bestChoices(IntArray* out) const
{
    if (out == nullptr)
    {
        return false;
    }
    out->clear();
    if (candidateCount() == 0)
    {
        return false;
    }
    out->push(m_state->queue.get(m_head));
    return true;
}

bool BfsTraversal::applyChoice(int vertex)
{
    if (candidateCount() == 0 || vertex != m_state->queue.get(m_head))
    {
        return false;
    }
    // A click visits the district and expands all of its streets at once.
    dequeueFront();
    while (m_edgeCursor < m_graph->adjacencyCount(m_current))
    {
        examineEdge();
    }
    m_current = kNull;
    if (m_head >= m_state->queue.size())
    {
        finishTraversal();
    }
    return true;
}

bool BfsTraversal::popNext()
{
    if (m_head >= m_state->queue.size())
    {
        finishTraversal();
        return false;
    }
    dequeueFront();
    return true;
}

void BfsTraversal::dequeueFront()
{
    m_current = m_state->queue.get(m_head);
    ++m_head;
    // The live queue starts at queueHead, so the panel never shows dequeued entries.
    m_state->queueHead = m_head;
    m_edgeCursor = 0;
    m_state->current = m_current;
    emitEvent(m_log, makeEvent(EventType::POP, m_current, kNull, kNull, kNull, kNull));
}

void BfsTraversal::examineEdge()
{
    int edge = m_graph->adjacentEdge(m_current, m_edgeCursor);
    ++m_edgeCursor;

    int neighbour = neighbourOf(m_graph, edge, m_current);
    if (neighbour == kNull || m_state->visited.get(neighbour) == StateConst::Visited)
    {
        return;
    }

    m_state->visited.set(neighbour, StateConst::Visited);
    m_state->dist.set(neighbour, m_state->dist.get(m_current) + 1);
    m_state->parent.set(neighbour, m_current);
    m_state->queue.push(neighbour);
    ++m_reachable;
    emitEvent(m_log, makeEvent(EventType::VISIT, neighbour, edge, m_current, kNull, kNull));
}

void BfsTraversal::finishTraversal()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

// ---------------------------------------------------------------- DfsTraversal

DfsTraversal::DfsTraversal()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_stackTop = 0;
    m_discoveryCounter = 0;
    m_finished = true;
}

void DfsTraversal::init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_stackTop = 0;
    m_discoveryCounter = 0;
    m_finished = false;

    int vertexCount = g->vertexCount();
    prepareState(m_state, vertexCount);

    m_nextEdge.clear();
    m_discovery.clear();
    for (int i = 0; i < vertexCount; ++i)
    {
        m_nextEdge.push(0);
        m_discovery.push(kNull);
    }

    if (g->vertexAt(source) == nullptr)
    {
        m_finished = true;
        m_state->phase = PhaseDone;
        return;
    }

    m_state->visited.set(source, StateConst::Visited);
    m_discovery.set(source, m_discoveryCounter);
    emitEvent(m_log, makeEvent(EventType::VISIT, source, kNull, kNull, m_discoveryCounter, kNull));
    ++m_discoveryCounter;
    pushStack(source);
    m_state->current = source;
    settleExhausted();
}

bool DfsTraversal::step()
{
    if (m_finished)
    {
        return false;
    }
    if (m_stackTop == 0)
    {
        finish();
        return false;
    }

    int u = m_state->stack.get(m_stackTop - 1);
    if (m_nextEdge.get(u) < m_graph->adjacencyCount(u))
    {
        examineEdge(u);
        return true;
    }
    popVertex(u);
    if (m_stackTop == 0)
    {
        finish();
    }
    return true;
}

void DfsTraversal::run()
{
    while (step())
    {
    }
}

bool DfsTraversal::isFinished() const
{
    return m_finished;
}

int DfsTraversal::discoveryOf(int vertex) const
{
    return m_discovery.get(vertex);
}

int DfsTraversal::parentOf(int vertex) const
{
    if (m_state == nullptr)
    {
        return kNull;
    }
    return m_state->parent.get(vertex);
}

int DfsTraversal::candidateCount() const
{
    if (m_graph == nullptr || m_state == nullptr || m_finished || m_stackTop <= 0)
    {
        return 0;
    }
    int u = m_state->stack.get(m_stackTop - 1);
    for (int i = m_nextEdge.get(u); i < m_graph->adjacencyCount(u); ++i)
    {
        int edge = m_graph->adjacentEdge(u, i);
        int neighbour = neighbourOf(m_graph, edge, u);
        if (neighbour != kNull && m_state->visited.get(neighbour) != StateConst::Visited)
        {
            return 1;
        }
    }
    return 0;
}

bool DfsTraversal::candidateAt(int i, int* outId) const
{
    if (outId == nullptr || i < 0 || i >= candidateCount())
    {
        return false;
    }
    int u = m_state->stack.get(m_stackTop - 1);
    if (i != 0)
    {
        return false;
    }
    for (int cursor = m_nextEdge.get(u); cursor < m_graph->adjacencyCount(u); ++cursor)
    {
        int edge = m_graph->adjacentEdge(u, cursor);
        int neighbour = neighbourOf(m_graph, edge, u);
        if (neighbour != kNull && m_state->visited.get(neighbour) != StateConst::Visited)
        {
            *outId = neighbour;
            return true;
        }
    }
    return false;
}

bool DfsTraversal::bestChoices(IntArray* out) const
{
    if (out == nullptr)
    {
        return false;
    }
    out->clear();
    int count = candidateCount();
    for (int i = 0; i < count; ++i)
    {
        int vertex = kNull;
        if (candidateAt(i, &vertex))
        {
            out->push(vertex);
        }
    }
    return out->size() > 0;
}

bool DfsTraversal::applyChoice(int vertex)
{
    if (m_graph == nullptr || m_state == nullptr || m_finished || m_stackTop <= 0)
    {
        return false;
    }
    int u = m_state->stack.get(m_stackTop - 1);
    int candidate = kNull;
    if (!candidateAt(0, &candidate) || candidate != vertex)
    {
        return false;
    }
    for (int cursor = m_nextEdge.get(u); cursor < m_graph->adjacencyCount(u); ++cursor)
    {
        int edge = m_graph->adjacentEdge(u, cursor);
        int neighbour = neighbourOf(m_graph, edge, u);
        if (neighbour == vertex && m_state->visited.get(neighbour) != StateConst::Visited)
        {
            m_nextEdge.set(u, cursor + 1);
            m_state->visited.set(neighbour, StateConst::Visited);
            m_state->parent.set(neighbour, u);
            m_discovery.set(neighbour, m_discoveryCounter);
            emitEvent(m_log, makeEvent(EventType::VISIT, neighbour, edge, u,
                m_discoveryCounter, kNull));
            ++m_discoveryCounter;
            pushStack(neighbour);
            m_state->current = neighbour;
            settleExhausted();
            return true;
        }
    }
    return false;
}

void DfsTraversal::pushStack(int vertex)
{
    if (m_stackTop < m_state->stack.size())
    {
        m_state->stack.set(m_stackTop, vertex);
    }
    else
    {
        m_state->stack.push(vertex);
    }
    ++m_stackTop;
    m_state->stackTop = m_stackTop;
}

void DfsTraversal::popVertex(int vertex)
{
    --m_stackTop;
    m_state->stackTop = m_stackTop;
    emitEvent(m_log, makeEvent(EventType::POP, vertex, kNull, kNull, kNull, kNull));
    if (m_stackTop > 0)
    {
        m_state->current = m_state->stack.get(m_stackTop - 1);
    }
    else
    {
        m_state->current = kNull;
    }
}

void DfsTraversal::examineEdge(int u)
{
    int cursor = m_nextEdge.get(u);
    m_nextEdge.set(u, cursor + 1);

    int edge = m_graph->adjacentEdge(u, cursor);
    int neighbour = neighbourOf(m_graph, edge, u);
    if (neighbour == kNull || m_state->visited.get(neighbour) == StateConst::Visited)
    {
        return;
    }

    m_state->visited.set(neighbour, StateConst::Visited);
    m_state->parent.set(neighbour, u);
    m_discovery.set(neighbour, m_discoveryCounter);
    emitEvent(m_log, makeEvent(EventType::VISIT, neighbour, edge, u, m_discoveryCounter, kNull));
    ++m_discoveryCounter;
    pushStack(neighbour);
    m_state->current = neighbour;
}

// Pops every top vertex that has no unvisited neighbour left, and finishes when the stack empties.
// Popping dead ends early means the player always has a legal click or the level is complete.
void DfsTraversal::settleExhausted()
{
    while (m_stackTop > 0 && candidateCount() == 0)
    {
        popVertex(m_state->stack.get(m_stackTop - 1));
    }
    if (m_stackTop == 0)
    {
        finish();
    }
}

void DfsTraversal::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

// ---------------------------------------------------------------- Free functions

int countComponents(const Graph* g)
{
    int vertexCount = g->vertexCount();
    IntArray seen;
    for (int i = 0; i < vertexCount; ++i)
    {
        seen.push(StateConst::Unvisited);
    }

    int components = 0;
    for (int v = 0; v < vertexCount; ++v)
    {
        if (seen.get(v) == StateConst::Visited)
        {
            continue;
        }
        ++components;

        AlgoState state;
        BfsTraversal bfs;
        bfs.init(g, v, &state, nullptr);
        bfs.run();

        for (int w = 0; w < vertexCount; ++w)
        {
            if (bfs.levelOf(w) != kNull)
            {
                seen.set(w, StateConst::Visited);
            }
        }
    }
    return components;
}

bool hasUndirectedCycle(const Graph* g, AlgoEventArray* log)
{
    int vertexCount = g->vertexCount();
    IntArray visited;
    IntArray parentEdge;
    IntArray nextEdge;
    for (int i = 0; i < vertexCount; ++i)
    {
        visited.push(StateConst::Unvisited);
        parentEdge.push(kNull);
        nextEdge.push(0);
    }

    IntStack stack;
    for (int root = 0; root < vertexCount; ++root)
    {
        if (visited.get(root) == StateConst::Visited)
        {
            continue;
        }
        visited.set(root, StateConst::Visited);
        stack.push(root);

        while (!stack.isEmpty())
        {
            int u = stack.top();
            int cursor = nextEdge.get(u);
            if (cursor >= g->adjacencyCount(u))
            {
                stack.pop();
                continue;
            }
            nextEdge.set(u, cursor + 1);

            int edge = g->adjacentEdge(u, cursor);
            if (edge == parentEdge.get(u))
            {
                continue;
            }
            int w = g->otherEnd(edge, u);
            if (w == kNull)
            {
                continue;
            }

            if (visited.get(w) == StateConst::Visited)
            {
                emitEvent(log, makeEvent(EventType::CYCLE_FOUND, u, edge, w, kNull, kNull));
                return true;
            }

            visited.set(w, StateConst::Visited);
            parentEdge.set(w, edge);
            stack.push(w);
            emitEvent(log, makeEvent(EventType::VISIT, w, edge, u, kNull, kNull));
        }
    }
    return false;
}