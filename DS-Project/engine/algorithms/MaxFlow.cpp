#include "./MaxFlow.h"

#include "../../contracts/Util.h"

namespace
{
    // Values written to AlgoState::phase by the flow solver.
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

    // Forward arcs sit at even indices and their reverse arcs at odd indices.
    bool isForwardArc(int arc)
    {
        return arc % 2 == 0;
    }

    // A network is valid when it is directed, both terminals exist, and no capacity is negative.
    bool isValidNetwork(const Graph* g, int source, int sink)
    {
        if (!g->isDirected())
        {
            return false;
        }
        if (g->vertexAt(source) == nullptr || g->vertexAt(sink) == nullptr)
        {
            return false;
        }
        for (int e = 0; e < g->edgeCount(); ++e)
        {
            if (g->edgeAt(e)->capacity < 0)
            {
                return false;
            }
        }
        return true;
    }
}

EdmondsKarp::EdmondsKarp()
{
    m_graph = nullptr;
    m_state = nullptr;
    m_log = nullptr;
    m_adjacency = nullptr;
    m_source = kNull;
    m_sink = kNull;
    m_vertexCount = 0;
    m_flowValue = 0;
    m_valid = false;
    m_finished = true;
}

EdmondsKarp::~EdmondsKarp()
{
    delete[] m_adjacency;
}

void EdmondsKarp::init(const Graph* g, int source, int sink, AlgoState* state, AlgoEventArray* log)
{
    m_graph = g;
    m_state = state;
    m_log = log;
    m_source = source;
    m_sink = sink;
    m_vertexCount = g->vertexCount();
    m_flowValue = 0;
    m_finished = false;
    m_queue.clear();

    m_arcTo.clear();
    m_arcCap.clear();
    m_arcOrigin.clear();
    m_arcPair.clear();
    m_parentArc.clear();
    delete[] m_adjacency;
    m_adjacency = nullptr;

    resetState(m_state);
    m_state->algorithm = AlgoName::EdmondsKarp;
    m_state->phase = PhaseRunning;
    for (int v = 0; v < m_vertexCount; ++v)
    {
        m_state->visited.push(StateConst::Unvisited);
        m_state->parent.push(kNull);
        m_parentArc.push(kNull);
    }
    for (int e = 0; e < g->edgeCount(); ++e)
    {
        m_state->flowPerEdge.push(0);
    }

    m_valid = isValidNetwork(g, source, sink);
    if (!m_valid)
    {
        finish();
        return;
    }

    buildResidual();
    m_state->visited.set(source, StateConst::Visited);
    if (source == sink)
    {
        // Equal terminals need no augmenting path: the flow is 0 and the source side is {source}.
        finish();
    }
}

bool EdmondsKarp::step()
{
    if (m_finished)
    {
        return false;
    }
    if (!breadthFirstSearch())
    {
        finish();
        return false;
    }
    augmentPath(bottleneckOnPath());
    return true;
}

void EdmondsKarp::run()
{
    while (step())
    {
    }
}

bool EdmondsKarp::isFinished() const
{
    return m_finished;
}

int EdmondsKarp::flowValue() const
{
    return m_flowValue;
}

int EdmondsKarp::flowOnEdge(int edgeId) const
{
    // The reverse arc of edge e starts at 0 and gains exactly the flow pushed through e.
    int reverseArc = 2 * edgeId + 1;
    if (edgeId < 0 || reverseArc >= m_arcCap.size())
    {
        return 0;
    }
    return m_arcCap.get(reverseArc);
}

int EdmondsKarp::residualCapacity(int residualIndex) const
{
    return m_arcCap.get(residualIndex);
}

bool EdmondsKarp::minCutSourceSide(IntArray* outVertices)
{
    if (outVertices == nullptr)
    {
        return false;
    }
    outVertices->clear();
    if (!m_finished || !m_valid)
    {
        return false;
    }
    for (int v = 0; v < m_vertexCount; ++v)
    {
        if (m_state->visited.get(v) == StateConst::Visited)
        {
            outVertices->push(v);
        }
    }
    return true;
}

int EdmondsKarp::minCutCapacity() const
{
    if (!m_valid || m_source == m_sink)
    {
        return 0;
    }
    int total = 0;
    for (int e = 0; e < m_graph->edgeCount(); ++e)
    {
        const GraphEdge* edge = m_graph->edgeAt(e);
        bool fromSource = m_state->visited.get(edge->from) == StateConst::Visited;
        bool toSink = m_state->visited.get(edge->to) != StateConst::Visited;
        if (fromSource && toSink)
        {
            total = total + edge->capacity;
        }
    }
    return total;
}

void EdmondsKarp::buildResidual()
{
    m_adjacency = new IntArray[m_vertexCount];
    for (int e = 0; e < m_graph->edgeCount(); ++e)
    {
        const GraphEdge* edge = m_graph->edgeAt(e);
        int forward = m_arcTo.size();
        pushArc(edge->from, edge->to, edge->capacity, e, forward + 1);
        pushArc(edge->to, edge->from, 0, e, forward);
    }
}

void EdmondsKarp::pushArc(int tail, int head, int capacity, int origin, int pair)
{
    int arc = m_arcTo.size();
    m_arcTo.push(head);
    m_arcCap.push(capacity);
    m_arcOrigin.push(origin);
    m_arcPair.push(pair);
    m_adjacency[tail].push(arc);
}

void EdmondsKarp::resetSearchArrays()
{
    for (int v = 0; v < m_vertexCount; ++v)
    {
        m_state->visited.set(v, StateConst::Unvisited);
        m_state->parent.set(v, kNull);
        m_parentArc.set(v, kNull);
    }
}

bool EdmondsKarp::breadthFirstSearch()
{
    resetSearchArrays();
    m_queue.clear();

    m_state->visited.set(m_source, StateConst::Visited);
    m_queue.enqueue(m_source);
    emitEvent(m_log, makeEvent(EventType::PUSH, m_source, kNull, kNull, kNull, kNull));

    while (!m_queue.isEmpty())
    {
        int u = m_queue.dequeue();
        m_state->current = u;
        emitEvent(m_log, makeEvent(EventType::POP, u, kNull, kNull, kNull, kNull));

        int count = m_adjacency[u].size();
        for (int i = 0; i < count; ++i)
        {
            int arc = m_adjacency[u].get(i);
            int v = m_arcTo.get(arc);
            if (m_arcCap.get(arc) <= 0 || m_state->visited.get(v) == StateConst::Visited)
            {
                continue;
            }
            m_state->visited.set(v, StateConst::Visited);
            m_state->parent.set(v, u);
            m_parentArc.set(v, arc);
            m_queue.enqueue(v);
            emitEvent(m_log, makeEvent(EventType::PUSH, v, kNull, kNull, kNull, kNull));
        }
    }

    return m_state->visited.get(m_sink) == StateConst::Visited;
}

int EdmondsKarp::bottleneckOnPath() const
{
    int bottleneck = kInfDist;
    int v = m_sink;
    while (v != m_source)
    {
        int arc = m_parentArc.get(v);
        bottleneck = minI(bottleneck, m_arcCap.get(arc));
        // The reverse arc of arc points back to the tail of arc, so walking it moves one vertex back.
        v = m_arcTo.get(m_arcPair.get(arc));
    }
    return bottleneck;
}

void EdmondsKarp::augmentPath(int bottleneck)
{
    emitEvent(m_log, makeEvent(EventType::AUGMENT_PATH, kNull, kNull, kNull, bottleneck, kNull));

    int v = m_sink;
    while (v != m_source)
    {
        int arc = m_parentArc.get(v);
        int pair = m_arcPair.get(arc);
        int origin = m_arcOrigin.get(arc);

        m_arcCap.set(arc, m_arcCap.get(arc) - bottleneck);
        m_arcCap.set(pair, m_arcCap.get(pair) + bottleneck);

        if (isForwardArc(arc))
        {
            emitEvent(m_log, makeEvent(EventType::PUSH_FLOW, kNull, origin, kNull, bottleneck, kNull));
        }
        m_state->flowPerEdge.set(origin, flowOnEdge(origin));

        v = m_arcTo.get(pair);
    }

    m_flowValue = m_flowValue + bottleneck;
}

void EdmondsKarp::finish()
{
    m_finished = true;
    m_state->phase = PhaseDone;
    m_state->current = kNull;
    emitEvent(m_log, makeEvent(EventType::MIN_CUT, kNull, kNull, kNull, minCutCapacity(), kNull));
    emitEvent(m_log, makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}