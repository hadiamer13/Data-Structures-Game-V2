#include "./DemoContent.h"

#include "../contracts/Types.h"

namespace
{
    const MissionInfo kMissions[10] =
    {
        {"1.1", "Map the City", "Graph representations", "Representation",
            "Inspect the graph as an adjacency list, adjacency matrix, and edge list."},
        {"1.2", "Scout the Districts", "BFS and DFS", "Selection",
            "Explore the districts, track the frontier, and identify components or a cycle."},
        {"2.1", "Fastest Escape", "Dijkstra", "Route",
            "Choose the unsettled vertex with the smallest tentative distance and trace a shortest route."},
        {"2.2", "Toll Trap", "Bellman-Ford", "Route",
            "Relax edges by pass, account for negative weights, and detect a reachable negative cycle."},
        {"3.1", "Build the Tunnel", "Kruskal and Union-Find", "Selection",
            "Accept the lightest edges that join different components to build a spanning tree."},
        {"3.2", "Power the District", "Prim", "Selection",
            "Grow a minimum spanning tree from the start vertex using the cheapest crossing edge."},
        {"4.1", "Schedule the Heist", "Kahn topological sort", "Order",
            "Produce a valid ordering of the directed acyclic graph."},
        {"4.2", "Crew Assignment", "Bipartite BFS", "Assign",
            "Two-colour the graph or identify an edge whose endpoints conflict."},
        {"5.1", "Find the Weak Point", "Bridges and articulation points", "Selection",
            "Identify edges and vertices whose removal increases the number of components."},
        {"5.2", "Escape Capacity", "Edmonds-Karp", "Flow",
            "Trace augmenting paths and compare maximum flow with a minimum cut."}
    };
}

const MissionInfo* DemoContent::missionAt(int index)
{
    if (index < 0 || index >= 10)
    {
        return nullptr;
    }
    return &kMissions[index];
}

int DemoContent::missionCount()
{
    return 10;
}

int DemoContent::actAt(int index)
{
    if (index < 0 || index >= 10)
    {
        return -1;
    }
    return index / 2;
}

DemoFixture::DemoFixture()
    : m_missionIndex(0), m_cursor(-1)
{
    m_state.current = kNull;
    m_state.phase = 0;
    m_state.algorithm = kNull;
}

bool DemoFixture::loadMission(int missionIndex)
{
    if (DemoContent::missionAt(missionIndex) == nullptr)
    {
        return false;
    }
    m_missionIndex = missionIndex;
    reset();
    return true;
}

bool DemoFixture::advance()
{
    if (m_cursor + 1 >= m_events.size())
    {
        return false;
    }
    ++m_cursor;
    applyEvent(m_events.get(m_cursor));
    return true;
}

void DemoFixture::reset()
{
    resetState(&m_state);
    if (m_missionIndex <= 1)
    {
        m_state.algorithm = AlgoName::Traversal;
    }
    else if (m_missionIndex == 2)
    {
        m_state.algorithm = AlgoName::Dijkstra;
    }
    else if (m_missionIndex == 3)
    {
        m_state.algorithm = AlgoName::BellmanFord;
    }
    else if (m_missionIndex == 4)
    {
        m_state.algorithm = AlgoName::Kruskal;
    }
    else if (m_missionIndex == 5)
    {
        m_state.algorithm = AlgoName::Prim;
    }
    else if (m_missionIndex == 6)
    {
        m_state.algorithm = AlgoName::Kahn;
    }
    else if (m_missionIndex == 7)
    {
        m_state.algorithm = AlgoName::Bipartite;
    }
    else if (m_missionIndex == 8)
    {
        m_state.algorithm = AlgoName::CutVertices;
    }
    else
    {
        m_state.algorithm = AlgoName::EdmondsKarp;
    }
    m_state.current = kNull;
    m_state.phase = 0;
    m_events.clear();
    m_cursor = -1;

    bool directed = m_missionIndex == 3 || m_missionIndex == 6 || m_missionIndex == 9;
    m_graph.init(6, directed);
    m_graph.addVertex("A", 100, 225);
    m_graph.addVertex("B", 285, 175);
    m_graph.addVertex("C", 480, 220);
    m_graph.addVertex("D", 700, 185);
    m_graph.addVertex("E", 255, 435);
    m_graph.addVertex("F", 550, 445);
    m_graph.addEdge(0, 1, 4, 7);
    m_graph.addEdge(0, 4, 3, 5);
    m_graph.addEdge(1, 2, 2, 5);
    int connectorWeight = m_missionIndex == 3 ? -2 : 1;
    m_graph.addEdge(1, 4, connectorWeight, 3);
    m_graph.addEdge(2, 3, 5, 4);
    if (m_missionIndex != 8)
    {
        m_graph.addEdge(2, 5, 2, 6);
        m_graph.addEdge(3, 5, 1, 5);
    }
    m_graph.addEdge(4, 5, 6, 4);

    for (int i = 0; i < m_graph.vertexCount(); ++i)
    {
        m_state.visited.push(0);
        m_state.dist.push(kInfDist);
        m_state.parent.push(kNull);
        m_state.color.push(StateConst::Unset);
    }
    for (int i = 0; i < m_graph.edgeCount(); ++i)
    {
        m_state.flowPerEdge.push(0);
    }
    m_state.dist.set(0, 0);
    m_state.frontier.push(0);
    buildEvents();
}

const Graph& DemoFixture::graph() const
{
    return m_graph;
}

const AlgoState& DemoFixture::state() const
{
    return m_state;
}

const AlgoEventArray& DemoFixture::events() const
{
    return m_events;
}

int DemoFixture::cursor() const
{
    return m_cursor;
}

bool DemoFixture::complete() const
{
    return m_cursor >= m_events.size() - 1;
}

void DemoFixture::buildEvents()
{
    m_events.push(makeEvent(EventType::PASS_START, kNull, kNull, kNull, 1, kNull));
    if (m_missionIndex == 4 || m_missionIndex == 5)
    {
        m_events.push(makeEvent(EventType::CHOOSE, kNull, 3, kNull, 1, kNull));
        m_events.push(makeEvent(EventType::ACCEPT_EDGE, kNull, 3, kNull, 1, kNull));
        m_events.push(makeEvent(EventType::UNION, 1, kNull, 4, kNull, kNull));
    }
    else if (m_missionIndex == 6)
    {
        m_events.push(makeEvent(EventType::ORDER_EMIT, 0, kNull, kNull, 0, kNull));
        m_events.push(makeEvent(EventType::ORDER_EMIT, 1, kNull, kNull, 1, kNull));
        m_events.push(makeEvent(EventType::ORDER_EMIT, 2, kNull, kNull, 2, kNull));
    }
    else if (m_missionIndex == 7)
    {
        m_events.push(makeEvent(EventType::VISIT, 0, kNull, kNull, kNull, kNull));
        m_events.push(makeEvent(EventType::COLOR, 0, kNull, kNull, 0, kNull));
        m_events.push(makeEvent(EventType::COLOR, 1, 0, 0, 1, kNull));
    }
    else if (m_missionIndex == 9)
    {
        m_events.push(makeEvent(EventType::AUGMENT_PATH, 0, 0, 5, 3, kNull));
        m_events.push(makeEvent(EventType::PUSH_FLOW, kNull, 0, kNull, 3, kNull));
        m_events.push(makeEvent(EventType::MIN_CUT, kNull, 0, kNull, 3, kNull));
    }
    else if (m_missionIndex == 8)
    {
        m_events.push(makeEvent(EventType::LOWLINK_UPDATE, 5, 5, 4, 1, kNull));
        m_events.push(makeEvent(EventType::CUT_FOUND, 4, kNull, kNull, kNull, kNull));
        m_events.push(makeEvent(EventType::CUT_FOUND, kNull, 5, kNull, kNull, kNull));
    }
    else if (m_missionIndex == 2 || m_missionIndex == 3)
    {
        m_events.push(makeEvent(EventType::RELAX, 1, 0, 0, kInfDist, 4));
        m_events.push(makeEvent(EventType::CHOOSE, 1, kNull, kNull, 4, kNull));
        m_events.push(makeEvent(EventType::SETTLE, 1, kNull, kNull, 4, kNull));
    }
    else
    {
        m_events.push(makeEvent(EventType::VISIT, 0, kNull, kNull, kNull, kNull));
        m_events.push(makeEvent(EventType::PUSH, 1, kNull, kNull, kNull, kNull));
        m_events.push(makeEvent(EventType::VISIT, 1, 0, kNull, kNull, kNull));
    }
    m_events.push(makeEvent(EventType::PASS_END, kNull, kNull, kNull, 1, kNull));
    m_events.push(makeEvent(EventType::DONE, kNull, kNull, kNull, kNull, kNull));
}

void DemoFixture::applyEvent(const AlgoEvent& event)
{
    ++m_state.phase;
    m_state.current = event.vertex != kNull ? event.vertex : event.edge;
    if (event.vertex >= 0 && event.vertex < m_state.visited.size())
    {
        if (event.type == EventType::VISIT || event.type == EventType::SETTLE)
        {
            m_state.visited.set(event.vertex, 1);
        }
        if (event.type == EventType::RELAX)
        {
            m_state.dist.set(event.vertex, event.aux);
            m_state.parent.set(event.vertex, 0);
        }
        if (event.type == EventType::COLOR)
        {
            m_state.color.set(event.vertex, event.value);
        }
    }
    if (event.edge >= 0 && event.edge < m_graph.edgeCount() && event.type == EventType::ACCEPT_EDGE)
    {
        if (!contains(m_state.acceptedEdges, event.edge))
        {
            m_state.acceptedEdges.push(event.edge);
        }
    }
    if (event.edge >= 0 && event.edge < m_state.flowPerEdge.size() && event.type == EventType::PUSH_FLOW)
    {
        m_state.flowPerEdge.set(event.edge, event.value);
    }
    if (event.vertex >= 0 && event.vertex < m_graph.vertexCount() && !contains(m_state.frontier, event.vertex))
    {
        m_state.frontier.push(event.vertex);
    }
    if (event.type == EventType::PUSH && event.vertex >= 0)
    {
        m_state.queue.push(event.vertex);
        m_state.stack.push(event.vertex);
    }
    if (event.type == EventType::ORDER_EMIT && event.vertex >= 0)
    {
        m_state.queue.push(event.vertex);
    }
}

bool DemoFixture::contains(const IntArray& values, int value) const
{
    for (int i = 0; i < values.size(); ++i)
    {
        if (values.get(i) == value)
        {
            return true;
        }
    }
    return false;
}
