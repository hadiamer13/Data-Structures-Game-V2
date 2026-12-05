#include "./GameSession.h"

#include "../contracts/Types.h"

GameSession::GameSession(LevelManager* levels)
    : m_levels(levels), m_level(nullptr), m_levelIndex(kNull), m_depthFirst(false),
      m_finished(true), m_valid(false), m_hudStatus(HudStatus::Playing),
      m_finalCost(0), m_stars(0), m_representationStep(0),
      m_componentCount(0), m_hasCycle(false)
{
    resetState(&m_state);
    resetResult(&m_result);
}

bool GameSession::startLevel(int levelIndex)
{
    m_level = m_levels == nullptr ? nullptr : m_levels->levelAt(levelIndex);
    if (m_level == nullptr || m_level->graph == nullptr)
    {
        m_levelIndex = kNull;
        m_finished = true;
        m_valid = false;
        m_hudStatus = HudStatus::Lost;
        m_message = "Level data could not be loaded.";
        return false;
    }

    m_levelIndex = levelIndex;
    m_finished = false;
    m_valid = false;
    m_hudStatus = HudStatus::Playing;
    m_finalCost = 0;
    m_stars = 0;
    m_representationStep = 0;
    m_componentCount = 0;
    m_hasCycle = false;
    m_depthFirst = false;
    m_events.clear();
    resetState(&m_state);
    resetResult(&m_result);
    m_score.startLevel(m_level);

    if (m_level->kind == MissionKind::Representation)
    {
        for (int i = 0; i < m_level->graph->vertexCount(); ++i)
        {
            m_state.visited.push(StateConst::Unvisited);
            m_state.parent.push(kNull);
            m_state.dist.push(kInfDist);
            m_state.color.push(StateConst::Unset);
        }
        for (int i = 0; i < m_level->graph->edgeCount(); ++i)
        {
            m_state.flowPerEdge.push(0);
        }
        m_state.algorithm = AlgoName::Traversal;
        m_state.current = kNull;
        m_state.phase = 0;
        m_message = "Review the graph representations, then use Run to complete the level.";
        return true;
    }

    return initializeAlgorithm();
}

bool GameSession::initializeAlgorithm()
{
    m_events.clear();
    resetState(&m_state);
    const Graph* graphValue = m_level->graph;
    bool initialized = true;

    if (m_level->algorithm == AlgoName::Traversal)
    {
        if (m_depthFirst)
        {
            m_dfs.init(graphValue, m_level->source, &m_state, &m_events);
        }
        else
        {
            m_bfs.init(graphValue, m_level->source, &m_state, &m_events);
        }
        m_message = m_depthFirst ? "DFS ready. Select a frontier district or use Step." :
            "BFS ready. Select the next frontier district or use Step.";
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        initialized = m_dijkstra.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = initialized ? "Select a district with the smallest tentative distance." :
            "Dijkstra rejected this graph because it contains a negative edge.";
    }
    else if (m_level->algorithm == AlgoName::BellmanFord)
    {
        m_bellmanFord.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = "Bellman-Ford ready. Step relaxes one directed arc.";
    }
    else if (m_level->algorithm == AlgoName::Kruskal)
    {
        m_kruskal.init(graphValue, &m_state, &m_events);
        m_message = "Select a minimum-weight edge joining different components.";
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        m_prim.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = "Select the minimum-weight edge crossing the current tree boundary.";
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        m_topological.init(graphValue, &m_state, &m_events);
        m_message = "Kahn topological sort ready. Step emits the next zero-indegree district.";
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        m_bipartite.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = "Bipartite BFS ready. Step colours the next district.";
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        m_cutFinder.init(graphValue, &m_state, &m_events);
        m_message = "Low-link search ready. Step examines one edge or finishes one district.";
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        m_maxFlow.init(graphValue, m_level->source, m_level->target, &m_state, &m_events);
        m_message = "Edmonds-Karp ready. Step finds one augmenting path.";
    }
    else
    {
        initialized = false;
        m_message = "The level references an unsupported algorithm.";
    }

    syncFrontier();
    if (!initialized)
    {
        finish(false, Reason::InvalidInput);
    }
    else
    {
        finishIfReady();
    }
    return initialized;
}

ActionResult GameSession::apply(const PlayerAction& action)
{
    m_events.clear();
    bool accepted = false;
    if (m_level == nullptr)
    {
        m_message = "No level is active.";
        return makeActionResult(false);
    }
    if (action.kind == ActionKind::Restart)
    {
        bool restarted = startLevel(m_levelIndex);
        return makeActionResult(restarted);
    }
    if (m_finished)
    {
        m_message = "This level is finished. Restart to play again.";
        return makeActionResult(false);
    }
    if (action.kind == ActionKind::Hint)
    {
        m_score.useHint();
        m_message = "Hint: " + m_level->title + " uses the algorithm shown in the state panel.";
        return makeActionResult(true);
    }

    if (action.kind == ActionKind::SelectVertex)
    {
        int vertex = action.vertex != kNull ? action.vertex : action.choice;
        if (m_level->kind == MissionKind::Representation)
        {
            m_message = "Review the graph representations, then use Run to finish this level.";
        }
        else
        {
            accepted = applyVertexChoice(vertex);
        }
    }
    else if (action.kind == ActionKind::SelectEdge)
    {
        int edge = action.edge != kNull ? action.edge : action.choice;
        accepted = applyEdgeChoice(edge);
    }
    else if (action.kind == ActionKind::Step)
    {
        accepted = advanceOne();
        if (!accepted)
        {
            m_message = "There is no next algorithm state.";
        }
    }
    else if (action.kind == ActionKind::Run)
    {
        runToEnd();
        accepted = true;
    }
    else
    {
        m_message = "Unsupported player action.";
    }

    if (!accepted && (action.kind == ActionKind::SelectVertex || action.kind == ActionKind::SelectEdge))
    {
        m_score.addMistake();
        m_message = "That choice is not valid at this step.";
        if (action.kind == ActionKind::SelectVertex)
        {
            m_events.push(makeEvent(EventType::CONFLICT, action.vertex, kNull, kNull, kNull, kNull));
        }
        else
        {
            m_events.push(makeEvent(EventType::REJECT_EDGE, kNull, action.edge, kNull, kNull, kNull));
        }
        if (m_score.isBudgetExhausted())
        {
            finish(false, Reason::InvalidInput);
        }
    }

    syncFrontier();
    finishIfReady();
    return makeActionResult(accepted);
}

bool GameSession::setDepthFirst(bool enabled)
{
    if (m_level == nullptr || m_level->algorithm != AlgoName::Traversal ||
        m_level->kind != MissionKind::Selection || m_finished)
    {
        return false;
    }
    if (enabled == m_depthFirst)
    {
        return true;
    }
    m_depthFirst = enabled;
    m_score.startLevel(m_level);
    m_valid = false;
    m_hudStatus = HudStatus::Playing;
    m_finalCost = 0;
    m_stars = 0;
    resetResult(&m_result);
    return initializeAlgorithm();
}

const LevelData* GameSession::level() const
{
    return m_level;
}

const Graph* GameSession::graph() const
{
    return m_level == nullptr ? nullptr : m_level->graph;
}

const AlgoState& GameSession::state() const
{
    return m_state;
}

const AlgoResult& GameSession::result() const
{
    return m_result;
}

const std::string& GameSession::message() const
{
    return m_message;
}

int GameSession::levelIndex() const
{
    return m_levelIndex;
}

int GameSession::traversalMode() const
{
    return m_depthFirst ? 1 : 0;
}

int GameSession::finalCost() const
{
    return m_finalCost;
}

int GameSession::stars() const
{
    return m_stars;
}

int GameSession::heat() const
{
    return m_score.heat();
}

int GameSession::mistakes() const
{
    return m_score.mistakes();
}

bool GameSession::finished() const
{
    return m_finished;
}

bool GameSession::advanceOne()
{
    bool advanced = false;
    if (m_level->kind == MissionKind::Representation)
    {
        m_message = "Use Run after reviewing the graph representations.";
        return false;
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        advanced = m_depthFirst ? m_dfs.step() : m_bfs.step();
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        advanced = m_dijkstra.step();
    }
    else if (m_level->algorithm == AlgoName::BellmanFord)
    {
        advanced = m_bellmanFord.step();
    }
    else if (m_level->algorithm == AlgoName::Kruskal)
    {
        advanced = m_kruskal.step();
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        advanced = m_prim.step();
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        advanced = m_topological.step();
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        advanced = m_bipartite.step();
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        advanced = m_cutFinder.step();
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        advanced = m_maxFlow.step();
    }
    if (advanced)
    {
        m_message = "Algorithm state advanced.";
    }
    return advanced;
}

void GameSession::runToEnd()
{
    if (m_level->kind == MissionKind::Representation)
    {
        validateResult();
        return;
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        if (m_depthFirst)
        {
            m_dfs.run();
        }
        else
        {
            m_bfs.run();
        }
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        m_dijkstra.run();
    }
    else if (m_level->algorithm == AlgoName::BellmanFord)
    {
        m_bellmanFord.run();
    }
    else if (m_level->algorithm == AlgoName::Kruskal)
    {
        m_kruskal.run();
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        m_prim.run();
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        m_topological.run();
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        m_bipartite.run();
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        m_cutFinder.run();
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        m_maxFlow.run();
    }
    m_message = "Algorithm run completed.";
}

bool GameSession::applyVertexChoice(int vertex)
{
    if (vertex < 0 || m_level->graph->vertexAt(vertex) == nullptr)
    {
        return false;
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        bool applied = m_depthFirst ? m_dfs.applyChoice(vertex) : m_bfs.applyChoice(vertex);
        if (applied)
        {
            m_message = "Selected district " + m_level->graph->vertexAt(vertex)->label + ".";
        }
        return applied;
    }
    if (m_level->algorithm == AlgoName::Dijkstra)
    {
        IntArray choices;
        if (!m_dijkstra.bestChoices(&choices) || !contains(choices, vertex))
        {
            return false;
        }
        bool applied = m_dijkstra.step();
        if (applied)
        {
            m_message = "Settled district " + m_level->graph->vertexAt(vertex)->label + ".";
        }
        return applied;
    }
    return false;
}

bool GameSession::applyEdgeChoice(int edge)
{
    if (edge < 0 || m_level->graph->edgeAt(edge) == nullptr)
    {
        return false;
    }
    bool applied = false;
    if (m_level->algorithm == AlgoName::Kruskal)
    {
        applied = m_kruskal.applyChoice(edge);
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        applied = m_prim.applyChoice(edge);
    }
    if (applied)
    {
        m_message = "Processed selected street.";
    }
    return applied;
}

void GameSession::syncFrontier()
{
    m_state.frontier.clear();
    if (m_level == nullptr || m_finished || m_level->kind == MissionKind::Representation)
    {
        return;
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        IntArray choices;
        bool found = m_depthFirst ? m_dfs.bestChoices(&choices) : m_bfs.bestChoices(&choices);
        if (found)
        {
            copyValues(choices, &m_state.frontier);
        }
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        IntArray best;
        if (m_dijkstra.bestChoices(&best))
        {
            copyValues(best, &m_state.frontier);
        }
    }
    else if (m_level->algorithm == AlgoName::Kruskal)
    {
        IntArray best;
        if (m_kruskal.bestChoices(&best))
        {
            copyValues(best, &m_state.frontier);
        }
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        IntArray best;
        if (m_prim.bestChoices(&best))
        {
            copyValues(best, &m_state.frontier);
        }
    }
}

void GameSession::finishIfReady()
{
    if (m_finished || m_level == nullptr)
    {
        return;
    }
    bool done = false;
    if (m_level->kind == MissionKind::Representation)
    {
        done = false;
    }
    else if (m_level->algorithm == AlgoName::Traversal)
    {
        done = m_depthFirst ? m_dfs.isFinished() : m_bfs.isFinished();
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        done = m_dijkstra.isFinished();
    }
    else if (m_level->algorithm == AlgoName::BellmanFord)
    {
        done = m_bellmanFord.isFinished();
    }
    else if (m_level->algorithm == AlgoName::Kruskal)
    {
        done = m_kruskal.isFinished();
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        done = m_prim.isFinished();
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        done = m_topological.isFinished();
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        done = m_bipartite.isFinished();
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        done = m_cutFinder.isFinished();
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        done = m_maxFlow.isFinished();
    }
    if (done)
    {
        validateResult();
    }
}

void GameSession::validateResult()
{
    if (m_finished || m_level == nullptr)
    {
        return;
    }
    resetResult(&m_result);
    m_valid = false;
    int reason = Reason::InvalidInput;

    if (m_level->kind == MissionKind::Representation)
    {
        m_valid = true;
        reason = m_valid ? Reason::Ok : Reason::InvalidInput;
        m_message = "Graph representations reviewed and level completed.";
    }
    else if (m_level->algorithm == AlgoName::Traversal)
    {
        m_valid = m_validator.checkTraversal(m_level->graph, &m_state.visited,
            &m_state.parent, m_level->source);
        reason = m_valid ? Reason::Ok : m_validator.lastReason();
        m_componentCount = countComponents(m_level->graph);
        m_hasCycle = hasUndirectedCycle(m_level->graph, nullptr);
        m_message = "Traversal complete. Components: " + std::to_string(m_componentCount) +
            "; undirected cycle: " + (m_hasCycle ? "yes" : "no") + ".";
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        IntArray path;
        int cost = kNull;
        bool hasPath = m_dijkstra.pathTo(m_level->target, &path, &cost);
        if (hasPath)
        {
            copyValues(path, &m_result.order);
            m_result.cost = cost;
            m_finalCost = cost;
            m_valid = cost == m_level->expectedCost &&
                m_validator.checkPath(m_level->graph, &path, cost,
                    m_level->source, m_level->target);
            reason = m_valid ? Reason::Ok : m_validator.lastReason();
            for (int i = 0; i + 1 < path.size(); ++i)
            {
                int weight = kInfDist;
                int from = path.get(i);
                int to = path.get(i + 1);
                for (int edgeId = 0; edgeId < m_level->graph->edgeCount(); ++edgeId)
                {
                    const GraphEdge* edge = m_level->graph->edgeAt(edgeId);
                    if (edge->from == from && edge->to == to && edge->weight < weight)
                    {
                        weight = edge->weight;
                    }
                }
                if (weight < kInfDist)
                {
                    m_score.addTravelCost(weight);
                }
            }
            m_message = "Shortest path cost: " + std::to_string(cost) + ".";
        }
        else
        {
            reason = Reason::InvalidInput;
            m_message = "The destination is unreachable.";
        }
    }
    else if (m_level->algorithm == AlgoName::BellmanFord)
    {
        if (m_bellmanFord.hasNegativeCycle())
        {
            m_result.negativeCycle = true;
            m_result.reason = Reason::NegativeCycle;
            m_valid = true;
            reason = Reason::NegativeCycle;
            m_message = "Bellman-Ford detected a source-reachable negative cycle.";
        }
        else
        {
            IntArray path;
            int cost = kNull;
            bool hasPath = m_bellmanFord.pathTo(m_level->target, &path, &cost);
            if (hasPath)
            {
                copyValues(path, &m_result.order);
                m_result.cost = cost;
                m_finalCost = cost;
                m_valid = cost == m_level->expectedCost &&
                    m_validator.checkPath(m_level->graph, &path, cost,
                        m_level->source, m_level->target);
                reason = m_valid ? Reason::Ok : m_validator.lastReason();
                for (int i = 0; i + 1 < path.size(); ++i)
                {
                    int from = path.get(i);
                    int to = path.get(i + 1);
                    for (int edgeId = 0; edgeId < m_level->graph->edgeCount(); ++edgeId)
                    {
                        const GraphEdge* edge = m_level->graph->edgeAt(edgeId);
                        if (edge->from == from && edge->to == to)
                        {
                            m_score.addTravelCost(edge->weight);
                            break;
                        }
                    }
                }
                m_message = "Bellman-Ford path cost: " + std::to_string(cost) + ".";
            }
            else
            {
                m_message = "The destination is unreachable.";
            }
        }
    }
    else if (m_level->algorithm == AlgoName::Kruskal || m_level->algorithm == AlgoName::Prim)
    {
        int count = m_state.acceptedEdges.size();
        for (int i = 0; i < count; ++i)
        {
            m_result.edges.push(m_state.acceptedEdges.get(i));
        }
        m_result.cost = m_level->algorithm == AlgoName::Kruskal ?
            m_kruskal.totalWeight() : m_prim.totalWeight();
        m_finalCost = m_result.cost;
        bool forest = m_level->algorithm == AlgoName::Kruskal ?
            m_kruskal.isForest() : m_prim.isForest();
        m_valid = m_validator.checkMst(m_level->graph, &m_result.edges,
            m_result.cost, forest);
        reason = m_valid ? Reason::Ok : m_validator.lastReason();
        m_message = forest ? "Minimum spanning forest verified." : "Minimum spanning tree verified.";
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        for (int i = 0; i < m_topological.orderCount(); ++i)
        {
            m_result.order.push(m_topological.orderAt(i));
        }
        if (m_topological.hasCycle())
        {
            m_result.reason = Reason::NotDag;
            m_valid = true;
            reason = Reason::NotDag;
            m_message = "A directed cycle prevents a topological ordering.";
        }
        else
        {
            m_valid = m_validator.checkTopoOrder(m_level->graph, &m_result.order);
            reason = m_valid ? Reason::Ok : m_validator.lastReason();
            m_message = "Topological order verified.";
        }
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        copyValues(m_state.color, &m_result.colors);
        if (m_bipartite.isBipartite())
        {
            m_valid = m_validator.checkBipartite(m_level->graph, &m_result.colors);
            reason = m_valid ? Reason::Ok : m_validator.lastReason();
            m_message = "The graph is bipartite; every district has a valid group.";
        }
        else
        {
            m_result.reason = Reason::NotBipartite;
            m_valid = m_validator.checkBipartiteConflict(m_level->graph, &m_result.colors,
                m_bipartite.conflictEdge());
            reason = m_valid ? Reason::NotBipartite : m_validator.lastReason();
            m_message = "A same-colour edge proves the graph is not bipartite.";
        }
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        for (int i = 0; i < m_cutFinder.articulationCount(); ++i)
        {
            m_result.cutVertices.push(m_cutFinder.articulationAt(i));
        }
        for (int i = 0; i < m_cutFinder.bridgeCount(); ++i)
        {
            m_result.cutEdges.push(m_cutFinder.bridgeAt(i));
        }
        m_valid = m_cutFinder.isValid() && m_validator.checkCutVertices(
            m_level->graph, &m_result.cutVertices, &m_result.cutEdges);
        reason = m_valid ? Reason::Ok : m_validator.lastReason();
        m_message = "Low-link search complete. Critical districts and streets are marked.";
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        m_result.flowValue = m_maxFlow.flowValue();
        m_finalCost = m_result.flowValue;
        copyValues(m_state.flowPerEdge, &m_result.edges);
        IntArray sourceSide;
        bool haveCut = m_maxFlow.minCutSourceSide(&sourceSide);
        int cutCapacity = m_maxFlow.minCutCapacity();
        m_valid = haveCut && m_validator.checkMaxFlow(m_level->graph,
            &m_state.flowPerEdge, m_result.flowValue, cutCapacity,
            m_level->source, m_level->target);
        reason = m_valid ? Reason::Ok : m_validator.lastReason();
        m_message = "Maximum flow: " + std::to_string(m_result.flowValue) +
            "; minimum cut: " + std::to_string(cutCapacity) + ".";
    }

    m_result.valid = m_valid;
    m_result.reason = reason;
    finish(m_valid, reason);
}

void GameSession::finish(bool valid, int reason)
{
    if (m_finished)
    {
        return;
    }
    m_finished = true;
    m_valid = valid;
    m_result.valid = valid;
    m_result.reason = reason;
    m_hudStatus = valid && !m_score.isBudgetExhausted() ? HudStatus::Won : HudStatus::Lost;
    m_stars = m_score.stars(valid, m_finalCost);
    if (m_hudStatus == HudStatus::Won && m_levels != nullptr)
    {
        m_levels->markCompleted(m_levelIndex);
        m_message += " Mission cleared.";
    }
    else if (m_hudStatus == HudStatus::Lost)
    {
        m_stars = 0;
        m_message += " Mission failed. Restart to try again.";
    }
    m_state.phase = m_hudStatus == HudStatus::Won ? 1 : 2;
}

void GameSession::copyValues(const IntArray& source, IntArray* destination)
{
    if (destination == nullptr)
    {
        return;
    }
    destination->clear();
    for (int i = 0; i < source.size(); ++i)
    {
        destination->push(source.get(i));
    }
}

bool GameSession::contains(const IntArray& values, int value) const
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

ActionResult GameSession::makeActionResult(bool accepted)
{
    ActionResult result;
    result.accepted = accepted;
    result.hudStatus = m_hudStatus;
    result.heat = m_score.heat();
    result.mistakes = m_score.mistakes();
    result.stars = m_stars;
    result.events = &m_events;
    return result;
}
