#include "./SpanningTree.h"

namespace
{
    // Values written to AlgoState::phase by the spanning tree algorithms.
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

// ---------------------------------------------------------------- KruskalMst

KruskalMst::KruskalMst()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_cursor = 0;
    m_total = 0;
    m_reason = Reason::None;
    m_forest = false;
    m_finished = true;
}

void KruskalMst::init(const Graph* g, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_cursor = 0;
    m_total = 0;
    m_reason = Reason::Ok;
    m_forest = false;
    m_finished = false;

    m_sortedWeights.clear();
    m_sortedEdges.clear();
    m_accepted.clear();
    m_components.init(g->vertexCount());

    resetState(m_state);
    m_state->algorithm = AlgoName::Kruskal;
    m_state->phase = PhaseRunning;

    if (g->isDirected())
    {
        m_reason = Reason::InvalidInput;
        m_finished = true;
        m_state->phase = PhaseDone;
        return;
    }

    // Keys are weights and ids are edge ids. mergeSortByKey keeps each id with its weight.
    int edgeCount = g->edgeCount();
    for (int e = 0; e < edgeCount; ++e)
    {
        m_sortedWeights.push(g->edgeAt(e)->weight);
        m_sortedEdges.push(e);
    }
    mergeSortByKey(&m_sortedWeights, &m_sortedEdges);
}

bool KruskalMst::step()
{
    if (m_finished)
    {
        return false;
    }
    if (m_cursor >= m_sortedEdges.size())
    {
        finish();
        return false;
    }

    considerCursorEdge();
    return true;
}

void KruskalMst::run()
{
    while (step())
    {
    }
}

bool KruskalMst::isFinished() const
{
    return m_finished;
}

int KruskalMst::totalWeight() const
{
    return m_total;
}

int KruskalMst::acceptedCount() const
{
    return m_accepted.size();
}

int KruskalMst::acceptedEdgeAt(int index) const
{
    return m_accepted.get(index);
}

bool KruskalMst::isForest() const
{
    return m_forest;
}

int KruskalMst::candidateCount() const
{
    return m_sortedEdges.size() - m_cursor;
}

int KruskalMst::nextCandidateEdge() const
{
    if (m_finished || m_cursor >= m_sortedEdges.size())
    {
        return kNull;
    }
    return m_sortedEdges.get(m_cursor);
}

bool KruskalMst::bestChoices(IntArray* out) const
{
    if (out == nullptr)
    {
        return false;
    }
    out->clear();

    // Sorted order means the first unconsidered edge that joins two components has the smallest weight.
    // Later edges with the same weight are also valid choices.
    int n = m_sortedEdges.size();
    int first = m_cursor;
    while (first < n && !joinsDifferentSets(first))
    {
        ++first;
    }
    if (first >= n)
    {
        return false;
    }

    int best = m_sortedWeights.get(first);
    for (int pos = first; pos < n && m_sortedWeights.get(pos) == best; ++pos)
    {
        if (joinsDifferentSets(pos))
        {
            out->push(m_sortedEdges.get(pos));
        }
    }
    return true;
}

bool KruskalMst::applyChoice(int edge)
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

    int found = kNull;
    for (int i = 0; i < choices.size(); ++i)
    {
        if (choices.get(i) == edge)
        {
            found = i;
        }
    }
    if (found == kNull)
    {
        return false;
    }

    // Find the position of the chosen edge in the sorted order and bring it to the cursor.
    // Its weight equals the minimum, so every entry between the cursor and that position has the same
    // weight, and moving it forward keeps the order sorted.
    int n = m_sortedEdges.size();
    int position = kNull;
    for (int pos = m_cursor; pos < n; ++pos)
    {
        if (m_sortedEdges.get(pos) == edge)
        {
            position = pos;
            break;
        }
    }
    if (position == kNull)
    {
        return false;
    }

    moveSortedEntry(position, m_cursor);
    considerCursorEdge();
    return true;
}

int KruskalMst::lastReason() const
{
    return m_reason;
}

bool KruskalMst::joinsDifferentSets(int position) const
{
    const GraphEdge* e = m_graph->edgeAt(m_sortedEdges.get(position));
    if (e == nullptr)
    {
        return false;
    }
    return !m_components.connected(e->from, e->to);
}

void KruskalMst::moveSortedEntry(int from, int to)
{
    int key = m_sortedWeights.get(from);
    int id = m_sortedEdges.get(from);
    for (int pos = from; pos > to; --pos)
    {
        m_sortedWeights.set(pos, m_sortedWeights.get(pos - 1));
        m_sortedEdges.set(pos, m_sortedEdges.get(pos - 1));
    }
    m_sortedWeights.set(to, key);
    m_sortedEdges.set(to, id);
}

void KruskalMst::considerCursorEdge()
{
    int edge = m_sortedEdges.get(m_cursor);
    int weight = m_sortedWeights.get(m_cursor);
    ++m_cursor;

    const GraphEdge* e = m_graph->edgeAt(edge);
    if (m_components.unite(e->from, e->to))
    {
        acceptEdge(edge, e->from, e->to, weight);
    }
    else
    {
        rejectEdge(edge, e->from, e->to);
    }
}

void KruskalMst::acceptEdge(int edge, int from, int to, int weight)
{
    m_accepted.push(edge);
    m_state->acceptedEdges.push(edge);
    m_total = m_total + weight;
    m_state->current = to;
    emitEvent(m_log, makeEvent(EventType::ACCEPT_EDGE, from, edge, to, weight, kNull));
}

void KruskalMst::rejectEdge(int edge, int from, int to)
{
    m_state->current = to;
    emitEvent(m_log, makeEvent(EventType::REJECT_EDGE, from, edge, to, kNull, kNull));
}

void KruskalMst::finish()
{
    // After every edge is considered, one component means connected; more means a forest.
    m_forest = m_components.componentCount() > 1;
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

// ---------------------------------------------------------------- PrimMst

PrimMst::PrimMst()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_trees = 0;
    m_scanNext = 0;
    m_total = 0;
    m_reason = Reason::None;
    m_forest = false;
    m_finished = true;
}

void PrimMst::init(const Graph* g, int start, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_trees = 0;
    m_scanNext = 0;
    m_total = 0;
    m_reason = Reason::Ok;
    m_forest = false;
    m_finished = false;

    m_inTree.clear();
    m_entryEdge.clear();
    m_entryFrom.clear();
    m_entryTo.clear();
    m_accepted.clear();
    m_heap.init(g->vertexCount());

    resetState(m_state);
    m_state->algorithm = AlgoName::Prim;
    m_state->phase = PhaseRunning;

    int vertexCount = g->vertexCount();
    for (int v = 0; v < vertexCount; ++v)
    {
        m_inTree.push(0);
        m_state->visited.push(StateConst::Unvisited);
    }

    if (g->isDirected() || g->vertexAt(start) == nullptr)
    {
        m_reason = Reason::InvalidInput;
        m_finished = true;
        m_state->phase = PhaseDone;
        return;
    }

    startTree(start);
}

bool PrimMst::step()
{
    if (m_finished)
    {
        return false;
    }

    int key = kNull;
    int entry = kNull;
    if (!m_heap.pop(&key, &entry))
    {
        // The current tree has no crossing edges left. Start a new tree or finish.
        int next = nextUntouchedVertex();
        if (next == kNull)
        {
            finish();
            return false;
        }
        startTree(next);
        return true;
    }

    // Lazy deletion: an entry whose target joined the tree meanwhile is stale and skipped silently.
    if (isInTree(m_entryTo.get(entry)))
    {
        return true;
    }

    acceptEntry(entry, key);
    pushIncident(m_entryTo.get(entry));
    return true;
}

void PrimMst::run()
{
    while (step())
    {
    }
}

bool PrimMst::isFinished() const
{
    return m_finished;
}

int PrimMst::totalWeight() const
{
    return m_total;
}

int PrimMst::acceptedCount() const
{
    return m_accepted.size();
}

int PrimMst::acceptedEdgeAt(int index) const
{
    return m_accepted.get(index);
}

bool PrimMst::isForest() const
{
    return m_forest;
}

int PrimMst::candidateCount() const
{
    if (m_graph == nullptr)
    {
        return 0;
    }
    int count = 0;
    int edgeCount = m_graph->edgeCount();
    for (int e = 0; e < edgeCount; ++e)
    {
        if (isCrossing(e))
        {
            ++count;
        }
    }
    return count;
}

bool PrimMst::bestChoices(IntArray* out) const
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

    // Find the smallest crossing weight, then collect every crossing edge with that weight.
    int edgeCount = m_graph->edgeCount();
    bool found = false;
    int best = kInfDist;
    for (int e = 0; e < edgeCount; ++e)
    {
        const GraphEdge* edge = m_graph->edgeAt(e);
        if (isCrossing(e) && edge->weight < best)
        {
            best = edge->weight;
            found = true;
        }
    }
    if (!found)
    {
        return false;
    }

    for (int e = 0; e < edgeCount; ++e)
    {
        const GraphEdge* edge = m_graph->edgeAt(e);
        if (isCrossing(e) && edge->weight == best)
        {
            out->push(e);
        }
    }
    return true;
}

bool PrimMst::applyChoice(int edge)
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
    bool legal = false;
    for (int i = 0; i < choices.size(); ++i)
    {
        if (choices.get(i) == edge)
        {
            legal = true;
        }
    }
    if (!legal)
    {
        return false;
    }

    acceptEdgeById(edge);
    return true;
}

int PrimMst::lastReason() const
{
    return m_reason;
}

bool PrimMst::isInTree(int vertex) const
{
    return m_inTree.get(vertex) == 1;
}

bool PrimMst::isCrossing(int edge) const
{
    const GraphEdge* e = m_graph->edgeAt(edge);
    if (e == nullptr)
    {
        return false;
    }
    return isInTree(e->from) != isInTree(e->to);
}

void PrimMst::startTree(int vertex)
{
    m_inTree.set(vertex, 1);
    m_state->visited.set(vertex, StateConst::Visited);
    m_state->current = vertex;
    ++m_trees;
    if (m_trees > 1)
    {
        m_forest = true;
    }
    emitEvent(m_log, makeEvent(EventType::PUSH, vertex, kNull, kNull, kNull, kNull));
    pushIncident(vertex);
}

void PrimMst::pushIncident(int vertex)
{
    int count = m_graph->adjacencyCount(vertex);
    for (int i = 0; i < count; ++i)
    {
        int edge = m_graph->adjacentEdge(vertex, i);
        const GraphEdge* e = m_graph->edgeAt(edge);
        int other = m_graph->otherEnd(edge, vertex);
        if (e == nullptr || other == kNull || isInTree(other))
        {
            continue;
        }

        // The heap stores (weight, entry index). The entry index points into three parallel arrays
        // that hold the edge id and both endpoints. This keeps the heap a plain (key, vertex) structure.
        int entry = m_entryEdge.size();
        m_entryEdge.push(edge);
        m_entryFrom.push(vertex);
        m_entryTo.push(other);
        m_heap.push(e->weight, entry);
    }
}

int PrimMst::nextUntouchedVertex()
{
    int vertexCount = m_graph->vertexCount();
    while (m_scanNext < vertexCount)
    {
        if (!isInTree(m_scanNext))
        {
            return m_scanNext;
        }
        ++m_scanNext;
    }
    return kNull;
}

void PrimMst::acceptEntry(int entry, int key)
{
    int target = m_entryTo.get(entry);
    int from = m_entryFrom.get(entry);
    int edge = m_entryEdge.get(entry);

    m_inTree.set(target, 1);
    m_state->visited.set(target, StateConst::Visited);
    m_state->current = target;
    m_accepted.push(edge);
    m_state->acceptedEdges.push(edge);
    m_total = m_total + key;
    emitEvent(m_log, makeEvent(EventType::ACCEPT_EDGE, from, edge, target, key, kNull));
}

void PrimMst::acceptEdgeById(int edge)
{
    const GraphEdge* e = m_graph->edgeAt(edge);
    int from = e->from;
    int to = e->to;
    int target = to;
    if (isInTree(to))
    {
        target = from;
    }

    m_inTree.set(target, 1);
    m_state->visited.set(target, StateConst::Visited);
    m_state->current = target;
    m_accepted.push(edge);
    m_state->acceptedEdges.push(edge);
    m_total = m_total + e->weight;
    emitEvent(m_log, makeEvent(EventType::ACCEPT_EDGE, isInTree(from) ? from : to, edge, target, e->weight, kNull));

    // The new vertex may have edges leading outside the tree. Push them so the heap stays complete.
    // Stale heap entries from earlier are still skipped by step() through the lazy-deletion check.
    pushIncident(target);
}

void PrimMst::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}