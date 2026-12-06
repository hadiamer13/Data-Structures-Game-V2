#include "./CutVertices.h"

#include "../../contracts/Util.h"

namespace
{
    // Values written to AlgoState::phase by the cut finder.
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

CutFinder::CutFinder()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_time = 0;
    m_scanNext = 0;
    m_rootChildren = 0;
    m_valid = false;
    m_finished = true;
}

void CutFinder::init(const Graph* g, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_time = 0;
    m_scanNext = 0;
    m_rootChildren = 0;
    m_finished = false;
    m_valid = !g->isDirected();

    m_disc.clear();
    m_low.clear();
    m_parentEdge.clear();
    m_nextEdge.clear();
    m_isArticulation.clear();
    m_isBridgeEdge.clear();
    m_articulation.clear();
    m_bridges.clear();
    m_stack.clear();

    resetState(m_state);
    m_state->algorithm = AlgoName::CutVertices;
    m_state->phase = PhaseRunning;

    int vertexCount = g->vertexCount();
    for (int v = 0; v < vertexCount; ++v)
    {
        m_disc.push(kNull);
        m_low.push(kNull);
        m_parentEdge.push(kNull);
        m_nextEdge.push(0);
        m_isArticulation.push(0);
        m_state->visited.push(StateConst::Unvisited);
        m_state->parent.push(kNull);
        // dist holds the discovery number of each vertex; kNull means not reached yet.
        m_state->dist.push(kNull);
    }

    int edgeCount = g->edgeCount();
    for (int e = 0; e < edgeCount; ++e)
    {
        m_isBridgeEdge.push(0);
    }

    if (!m_valid)
    {
        // Invalid input: bridges and articulation points are defined for undirected graphs only.
        m_finished = true;
        m_state->phase = PhaseDone;
    }
}

bool CutFinder::step()
{
    if (m_finished)
    {
        return false;
    }

    if (m_stack.isEmpty())
    {
        if (startNextRoot())
        {
            return true;
        }
        finish();
        return false;
    }

    int u = m_stack.top();
    int cursor = m_nextEdge.get(u);
    if (cursor < m_graph->adjacencyCount(u))
    {
        m_nextEdge.set(u, cursor + 1);
        examineEdge(u, m_graph->adjacentEdge(u, cursor));
        return true;
    }

    finishVertex(u);
    return true;
}

void CutFinder::run()
{
    while (step())
    {
    }
}

bool CutFinder::isFinished() const
{
    return m_finished;
}

bool CutFinder::isValid() const
{
    return m_valid;
}

int CutFinder::discoveryOf(int vertex) const
{
    return m_disc.get(vertex);
}

int CutFinder::lowOf(int vertex) const
{
    return m_low.get(vertex);
}

bool CutFinder::isArticulation(int vertex) const
{
    return m_isArticulation.get(vertex) == 1;
}

bool CutFinder::isBridge(int edgeId) const
{
    return m_isBridgeEdge.get(edgeId) == 1;
}

int CutFinder::articulationCount() const
{
    return m_articulation.size();
}

int CutFinder::bridgeCount() const
{
    return m_bridges.size();
}

int CutFinder::articulationAt(int index) const
{
    return m_articulation.get(index);
}

int CutFinder::bridgeAt(int index) const
{
    return m_bridges.get(index);
}

bool CutFinder::startNextRoot()
{
    int vertexCount = m_graph->vertexCount();
    while (m_scanNext < vertexCount)
    {
        if (m_disc.get(m_scanNext) == kNull)
        {
            m_rootChildren = 0;
            discoverVertex(m_scanNext, kNull, kNull);
            return true;
        }
        ++m_scanNext;
    }
    return false;
}

void CutFinder::discoverVertex(int vertex, int parent, int edge)
{
    m_disc.set(vertex, m_time);
    m_low.set(vertex, m_time);
    ++m_time;
    m_parentEdge.set(vertex, edge);
    m_state->parent.set(vertex, parent);
    m_state->visited.set(vertex, StateConst::Visited);
    m_state->dist.set(vertex, m_disc.get(vertex));
    m_stack.push(vertex);
    m_state->current = vertex;
    emitEvent(m_log, makeEvent(EventType::VISIT, vertex, edge, parent, m_disc.get(vertex), kNull));
}

void CutFinder::examineEdge(int u, int edge)
{
    // Skip the edge we arrived by. Matching by edge id (not parent vertex) keeps parallel edges correct.
    if (edge == m_parentEdge.get(u))
    {
        return;
    }

    int w = m_graph->otherEnd(edge, u);
    if (w == kNull)
    {
        return;
    }

    if (m_disc.get(w) == kNull)
    {
        // Tree edge: the root of a DFS tree counts its children for the root articulation rule.
        if (m_state->parent.get(u) == kNull)
        {
            ++m_rootChildren;
        }
        discoverVertex(w, u, edge);
        return;
    }

    // Back edge (or an edge to an already finished descendant): u can reach w's discovery time.
    int lowBefore = m_low.get(u);
    m_low.set(u, minI(lowBefore, m_disc.get(w)));
    if (m_low.get(u) != lowBefore)
    {
        emitEvent(m_log, makeEvent(EventType::LOWLINK_UPDATE, u, edge, w, m_low.get(u), kNull));
    }
}

void CutFinder::finishVertex(int u)
{
    m_stack.pop();
    emitEvent(m_log, makeEvent(EventType::POP, u, kNull, kNull, kNull, kNull));
    m_state->current = m_stack.top();

    int p = m_state->parent.get(u);
    if (p == kNull)
    {
        // u is a DFS root: it is an articulation point only if it has at least two DFS children.
        if (m_rootChildren >= 2)
        {
            markArticulation(u);
        }
        return;
    }

    // u is a child of p: propagate its low-link upward.
    m_low.set(p, minI(m_low.get(p), m_low.get(u)));

    // Tree edge p-u is a bridge when nothing below u reaches p or above.
    if (m_low.get(u) > m_disc.get(p))
    {
        markBridge(m_parentEdge.get(u));
    }

    // A non-root p is an articulation point when its child u cannot reach above p.
    if (m_state->parent.get(p) != kNull && m_low.get(u) >= m_disc.get(p))
    {
        markArticulation(p);
    }
}

void CutFinder::markBridge(int edge)
{
    if (m_isBridgeEdge.get(edge) == 1)
    {
        return;
    }
    m_isBridgeEdge.set(edge, 1);
    m_bridges.push(edge);
    m_state->cutEdges.push(edge);
    emitEvent(m_log, makeEvent(EventType::CUT_FOUND, kNull, edge, kNull, kNull, kNull));
}

void CutFinder::markArticulation(int vertex)
{
    if (m_isArticulation.get(vertex) == 1)
    {
        return;
    }
    m_isArticulation.set(vertex, 1);
    m_articulation.push(vertex);
    m_state->cutVertices.push(vertex);
    emitEvent(m_log, makeEvent(EventType::CUT_FOUND, vertex, kNull, kNull, kNull, kNull));
}

void CutFinder::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}