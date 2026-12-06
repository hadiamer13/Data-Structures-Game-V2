#include "./GameSession.h"

#include "../contracts/Types.h"

namespace
{
    // Returns the label of a vertex, or its id as text when the id is unknown.
    std::string vertexName(const Graph* graph, int vertex)
    {
        const GraphVertex* found = graph == nullptr ? nullptr : graph->vertexAt(vertex);
        if (found == nullptr)
        {
            return std::to_string(vertex);
        }
        return found->label;
    }

    // Returns "A-B" for an edge, or its id as text when the edge is unknown.
    std::string edgeName(const Graph* graph, int edgeId)
    {
        const GraphEdge* edge = graph == nullptr ? nullptr : graph->edgeAt(edgeId);
        if (edge == nullptr)
        {
            return std::to_string(edgeId);
        }
        return vertexName(graph, edge->from) + "-" + vertexName(graph, edge->to);
    }

    bool containsValue(const IntArray& values, int value)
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

    void copyInto(const IntArray& source, IntArray* destination)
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
}

GameSession::GameSession(LevelManager* levels)
    : m_levels(levels), m_level(nullptr), m_levelIndex(kNull), m_depthFirst(false),
    m_finished(true), m_valid(false), m_hudStatus(HudStatus::Playing),
    m_finalCost(0), m_stars(0), m_representationStep(0),
    m_componentCount(0), m_hasCycle(false), m_usedAlgorithm(false),
    m_questionIndex(kNull), m_correctOption(kNull), m_optionCount(0),
    m_truthFlowValue(0), m_truthCutCapacity(0)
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
    m_usedAlgorithm = false;
    m_questionIndex = kNull;
    m_correctOption = kNull;
    m_optionCount = 0;
    m_prompt.clear();
    m_depthFirst = false;
    m_events.clear();
    resetState(&m_state);
    resetResult(&m_result);
    m_score.startLevel(m_level);
    m_foundVertices.clear();
    m_foundEdges.clear();
    m_truthVertices.clear();
    m_truthEdges.clear();
    m_truthFlows.clear();
    m_truthFlowValue = 0;
    m_truthCutCapacity = 0;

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
        m_questionIndex = 0;
        prepareQuestion();
        m_message = m_level->questionCount > 0 ?
            "Answer each question by clicking an option." :
            "Review the graph representations, then use Run to complete the level.";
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
        m_message = m_depthFirst ? "DFS ready. Click a blue district or use Step." :
            "BFS ready. Click the blue district or use Step.";
    }
    else if (m_level->algorithm == AlgoName::Dijkstra)
    {
        initialized = m_dijkstra.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = initialized ? "Click a blue district to settle it." :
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
        m_message = "Click a street that joins two different areas.";
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        m_prim.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = "Click the cheapest street that leaves the grown area.";
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        m_topological.init(graphValue, &m_state, &m_events);
        m_message = "Click a blue district whose incoming streets are done.";
    }
    else if (m_level->algorithm == AlgoName::Bipartite)
    {
        m_bipartite.init(graphValue, m_level->source, &m_state, &m_events);
        m_message = "Bipartite BFS ready. Step colours the next district.";
    }
    else if (m_level->algorithm == AlgoName::CutVertices)
    {
        m_cutFinder.init(graphValue, &m_state, &m_events);
        m_message = "Mark the critical districts and streets.";
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        m_maxFlow.init(graphValue, m_level->source, m_level->target, &m_state, &m_events);
        m_message = "Click the streets of the minimum cut.";
    }
    else
    {
        initialized = false;
        m_message = "The level references an unsupported algorithm.";
    }

    if (initialized && isIdentificationLevel())
    {
        prepareIdentification();
    }
    if (initialized)
    {
        autoAdvance();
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
        return makeActionResult(startLevel(m_levelIndex));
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

    bool isClick = action.kind == ActionKind::SelectVertex || action.kind == ActionKind::SelectEdge;
    if (isClick && m_level->kind == MissionKind::Representation)
    {
        m_message = "Answer the question by clicking an option, not by clicking districts.";
        return makeActionResult(false);
    }

    if (action.kind == ActionKind::SelectVertex)
    {
        int vertex = action.vertex != kNull ? action.vertex : action.choice;
        accepted = applyVertexChoice(vertex);
    }
    else if (action.kind == ActionKind::SelectEdge)
    {
        int edge = action.edge != kNull ? action.edge : action.choice;
        accepted = applyEdgeChoice(edge);
    }
    else if (action.kind == ActionKind::Choose)
    {
        accepted = applyQuestionChoice(action.choice);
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

    if (isClick && !accepted)
    {
        m_score.addMistake();
        m_message = "Not that one. " + clickHelpText();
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

    // After a legal click, streets that can no longer join areas are rejected automatically.
    if (isClick && accepted)
    {
        autoAdvance();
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

int GameSession::mistakeBudget() const
{
    return m_level == nullptr ? 0 : m_level->mistakeBudget;
}

const std::string& GameSession::questionPrompt() const
{
    return m_prompt;
}

int GameSession::optionCount() const
{
    return m_optionCount;
}

std::string GameSession::optionLabel(int index) const
{
    if (index < 0 || index >= m_optionCount)
    {
        return std::string();
    }
    return m_options[index];
}

std::string GameSession::goalText() const
{
    if (m_level == nullptr)
    {
        return "No mission is loaded.";
    }
    if (m_finished)
    {
        if (m_hudStatus == HudStatus::Won)
        {
            return "Mission complete.";
        }
        return "Mission failed. Press Restart to try again.";
    }
    if (m_level->kind == MissionKind::Representation)
    {
        return m_level->questionCount > 0 ?
            "Answer the question by clicking an option." :
            "Press Run to complete the level.";
    }
    if (isIdentificationLevel())
    {
        int found = m_foundVertices.size() + m_foundEdges.size();
        int total = m_truthVertices.size() + m_truthEdges.size();
        std::string progress = std::to_string(found) + " of " + std::to_string(total) + " marked. ";
        if (m_level->algorithm == AlgoName::CutVertices)
        {
            return progress + "Click a district or street whose removal splits the city.";
        }
        return progress + "Click a street on the wall between the two sides.";
    }

    IntArray choices;
    bool edges = false;
    bool hasChoice = collectLegalChoices(&choices, &edges);

    if (m_level->algorithm == AlgoName::Traversal)
    {
        if (!hasChoice)
        {
            return "Press Step to continue the search.";
        }
        return m_depthFirst ? "Click a blue district to explore it next." :
            "Click the blue district to visit it next.";
    }
    if (m_level->algorithm == AlgoName::Dijkstra)
    {
        return hasChoice ? "Click a blue district to settle it." : "Press Step to continue.";
    }
    if (m_level->algorithm == AlgoName::Kahn)
    {
        return hasChoice ? "Click a blue district to output it next." : "Press Step to continue.";
    }
    if (m_level->algorithm == AlgoName::Kruskal)
    {
        return hasChoice ? "Click a street that joins two areas." : "Press Step to continue.";
    }
    if (m_level->algorithm == AlgoName::Prim)
    {
        return hasChoice ? "Click the cheapest street leaving the grown area." : "Press Step to continue.";
    }
    if (m_level->algorithm == AlgoName::BellmanFord)
    {
        return "Press Step to relax the next street. Pass " +
            std::to_string(m_bellmanFord.currentPass()) + ".";
    }
    if (m_level->algorithm == AlgoName::Bipartite)
    {
        return "Press Step to colour the next district.";
    }
    if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        return "Press Step to find the next augmenting route.";
    }
    return "Press Step to continue.";
}

std::string GameSession::legalChoicesText() const
{
    if (m_level == nullptr || m_finished || m_level->kind == MissionKind::Representation ||
        isIdentificationLevel())
    {
        return "";
    }

    IntArray choices;
    bool edges = false;
    if (!collectLegalChoices(&choices, &edges))
    {
        return "";
    }

    std::string text = "Legal now: ";
    for (int i = 0; i < choices.size(); ++i)
    {
        if (i > 0)
        {
            text += ", ";
        }
        text += edges ? edgeName(m_level->graph, choices.get(i)) :
            vertexName(m_level->graph, choices.get(i));
    }
    return text;
}

bool GameSession::legalChoices(IntArray* out, bool* outEdges) const
{
    return collectLegalChoices(out, outEdges);
}

std::string GameSession::clickHelpText() const
{
    if (m_level == nullptr)
    {
        return "";
    }
    if (m_level->kind == MissionKind::Representation)
    {
        return "CLICK the answer you think is right. Run and Step are not needed here.";
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        if (m_depthFirst)
        {
            return "CLICK the blue district to go deeper. DO NOT click grey or teal districts. STEP is a backup.";
        }
        return "CLICK the blue district at the front of the queue. DO NOT click grey districts. STEP is a backup.";
    }
    if (m_level->algorithm == AlgoName::Dijkstra)
    {
        return "CLICK the blue district with the smallest number. DO NOT click districts marked unreached.";
    }
    if (m_level->algorithm == AlgoName::Kruskal)
    {
        return "CLICK a street that joins two areas. DO NOT click streets inside one area.";
    }
    if (m_level->algorithm == AlgoName::Prim)
    {
        return "CLICK the cheapest street leaving the grown area. DO NOT click streets inside it.";
    }
    if (m_level->algorithm == AlgoName::Kahn)
    {
        return "CLICK a blue district whose incoming streets are all done. DO NOT click districts still waiting.";
    }
    if (m_level->algorithm == AlgoName::CutVertices)
    {
        return "CLICK each district or street whose removal splits the city. DO NOT click the others.";
    }
    if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        return "CLICK each street of the minimum cut, the wall between the Vault side and the far side. DO NOT click other streets.";
    }
    if (m_level->algorithm == AlgoName::BellmanFord)
    {
        return "No click action on this mission yet. PRESS STEP to relax each street.";
    }
    if (m_level->algorithm == AlgoName::Bipartite)
    {
        return "No click action on this mission yet. PRESS STEP to colour each district.";
    }
    return "PRESS STEP to continue.";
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
        if (isIdentificationLevel())
        {
            m_usedAlgorithm = true;
        }
    }
    return advanced;
}

void GameSession::runToEnd()
{
    if (m_level->kind == MissionKind::Representation)
    {
        if (m_level->questionCount == 0)
        {
            finish(true, Reason::Ok);
        }
        else
        {
            m_message = "Answer the questions by clicking an option. Run does not answer for you.";
        }
        return;
    }
    if (isIdentificationLevel())
    {
        m_usedAlgorithm = true;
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
    if (m_level->algorithm == AlgoName::CutVertices)
    {
        return identifyVertex(vertex);
    }
    if (m_level->algorithm == AlgoName::Traversal)
    {
        bool applied = m_depthFirst ? m_dfs.applyChoice(vertex) : m_bfs.applyChoice(vertex);
        if (applied)
        {
            m_message = "Selected district " + vertexName(m_level->graph, vertex) + ".";
        }
        return applied;
    }
    if (m_level->algorithm == AlgoName::Dijkstra)
    {
        bool applied = m_dijkstra.applyChoice(vertex);
        if (applied)
        {
            m_message = "Settled district " + vertexName(m_level->graph, vertex) + ".";
        }
        return applied;
    }
    if (m_level->algorithm == AlgoName::Kahn)
    {
        bool applied = m_topological.applyChoice(vertex);
        if (applied)
        {
            m_message = "Placed district " + vertexName(m_level->graph, vertex) + " in the order.";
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
    if (m_level->algorithm == AlgoName::CutVertices || m_level->algorithm == AlgoName::EdmondsKarp)
    {
        return identifyEdge(edge);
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
        m_message = "Accepted street " + edgeName(m_level->graph, edge) + ".";
    }
    return applied;
}

bool GameSession::applyQuestionChoice(int option)
{
    if (m_level->kind != MissionKind::Representation || m_questionIndex < 0 ||
        m_questionIndex >= m_level->questionCount)
    {
        return false;
    }

    if (option == m_correctOption)
    {
        ++m_questionIndex;
        if (m_questionIndex >= m_level->questionCount)
        {
            m_optionCount = 0;
            m_prompt.clear();
            m_message = "All questions answered correctly.";
            finish(true, Reason::Ok);
            return true;
        }
        prepareQuestion();
        m_message = "Correct. Next question.";
        return true;
    }

    m_score.addMistake();
    m_message = "That answer is not right. Check the graph and try again.";
    if (m_score.isBudgetExhausted())
    {
        m_optionCount = 0;
        m_prompt.clear();
        finish(false, Reason::InvalidInput);
    }
    return false;
}

int GameSession::answerFor(const QuestionData& question) const
{
    const Graph* graph = m_level->graph;
    if (question.type == QuestionType::EdgeCount)
    {
        return graph->edgeCount();
    }
    if (question.type == QuestionType::HasEdge)
    {
        int count = graph->adjacencyCount(question.vertex);
        for (int i = 0; i < count; ++i)
        {
            int edge = graph->adjacentEdge(question.vertex, i);
            if (graph->otherEnd(edge, question.vertex) == question.other)
            {
                return 1;
            }
        }
        return 0;
    }
    return graph->degree(question.vertex);
}

void GameSession::prepareQuestion()
{
    m_optionCount = 0;
    m_correctOption = kNull;
    if (m_level == nullptr || m_questionIndex < 0 || m_questionIndex >= m_level->questionCount)
    {
        m_prompt.clear();
        return;
    }

    const QuestionData& question = m_level->questions[m_questionIndex];
    int answer = answerFor(question);
    m_prompt = "Question " + std::to_string(m_questionIndex + 1) + " of " +
        std::to_string(m_level->questionCount) + ": " + question.prompt;

    if (question.type == QuestionType::HasEdge)
    {
        m_optionCount = 2;
        m_options[0] = "No";
        m_options[1] = "Yes";
        m_correctOption = answer;
        return;
    }

    // The correct answer sits at a position that rotates with the question number,
    // so the right button is not always the first one.
    int position = m_questionIndex % kOptionSlots;
    int start = answer - position;
    if (start < 0)
    {
        start = 0;
    }
    m_optionCount = kOptionSlots;
    for (int i = 0; i < kOptionSlots; ++i)
    {
        m_options[i] = std::to_string(start + i);
    }
    m_correctOption = answer - start;
}

bool GameSession::collectLegalChoices(IntArray* out, bool* outEdges) const
{
    out->clear();
    *outEdges = false;
    if (m_level == nullptr || m_level->kind == MissionKind::Representation || isIdentificationLevel())
    {
        return false;
    }

    if (m_level->algorithm == AlgoName::Traversal)
    {
        return m_depthFirst ? m_dfs.bestChoices(out) : m_bfs.bestChoices(out);
    }
    if (m_level->algorithm == AlgoName::Dijkstra)
    {
        return m_dijkstra.bestChoices(out);
    }
    if (m_level->algorithm == AlgoName::Kahn)
    {
        return m_topological.bestChoices(out);
    }
    if (m_level->algorithm == AlgoName::Kruskal)
    {
        *outEdges = true;
        return m_kruskal.bestChoices(out);
    }
    if (m_level->algorithm == AlgoName::Prim)
    {
        *outEdges = true;
        return m_prim.bestChoices(out);
    }
    return false;
}

// Makes forced moves that need no click: streets that can no longer join areas are rejected,
// Prim starts or finishes trees, and Kahn finishes when nothing is ready.
void GameSession::autoAdvance()
{
    if (m_finished || m_level == nullptr || m_level->kind == MissionKind::Representation ||
        isIdentificationLevel())
    {
        return;
    }

    if (m_level->algorithm == AlgoName::Kruskal)
    {
        int guard = m_kruskal.candidateCount() + 1;
        while (!m_kruskal.isFinished() && guard > 0)
        {
            --guard;
            IntArray legal;
            bool hasLegal = m_kruskal.bestChoices(&legal);
            if (hasLegal && containsValue(legal, m_kruskal.nextCandidateEdge()))
            {
                break;
            }
            m_kruskal.step();
        }
    }
    else if (m_level->algorithm == AlgoName::Prim)
    {
        int guard = m_level->graph->edgeCount() + m_level->graph->vertexCount() + 2;
        while (!m_prim.isFinished() && m_prim.candidateCount() == 0 && guard > 0)
        {
            --guard;
            m_prim.step();
        }
    }
    else if (m_level->algorithm == AlgoName::Kahn)
    {
        IntArray ready;
        if (!m_topological.isFinished() && !m_topological.bestChoices(&ready))
        {
            m_topological.step();
        }
    }
}

bool GameSession::isIdentificationLevel() const
{
    if (m_level == nullptr || m_level->kind == MissionKind::Representation)
    {
        return false;
    }
    return m_level->algorithm == AlgoName::CutVertices || m_level->algorithm == AlgoName::EdmondsKarp;
}

// Runs the algorithm silently to learn the correct answers for 5.1 and 5.2.
void GameSession::prepareIdentification()
{
    m_truthVertices.clear();
    m_truthEdges.clear();
    m_foundVertices.clear();
    m_foundEdges.clear();
    m_truthFlows.clear();
    m_truthFlowValue = 0;
    m_truthCutCapacity = 0;

    const Graph* graphValue = m_level->graph;
    if (m_level->algorithm == AlgoName::CutVertices)
    {
        AlgoState scratch;
        CutFinder finder;
        finder.init(graphValue, &scratch, nullptr);
        finder.run();
        for (int i = 0; i < finder.articulationCount(); ++i)
        {
            m_truthVertices.push(finder.articulationAt(i));
        }
        for (int i = 0; i < finder.bridgeCount(); ++i)
        {
            m_truthEdges.push(finder.bridgeAt(i));
        }
    }
    else if (m_level->algorithm == AlgoName::EdmondsKarp)
    {
        AlgoState scratch;
        EdmondsKarp solver;
        solver.init(graphValue, m_level->source, m_level->target, &scratch, nullptr);
        solver.run();
        m_truthFlowValue = solver.flowValue();
        m_truthCutCapacity = solver.minCutCapacity();
        for (int e = 0; e < graphValue->edgeCount(); ++e)
        {
            m_truthFlows.push(solver.flowOnEdge(e));
        }
        // The minimum cut is every street with positive capacity that leaves the reachable side.
        for (int e = 0; e < graphValue->edgeCount(); ++e)
        {
            const GraphEdge* edge = graphValue->edgeAt(e);
            bool fromSide = scratch.visited.get(edge->from) == StateConst::Visited;
            bool toSide = scratch.visited.get(edge->to) == StateConst::Visited;
            if (fromSide && !toSide && edge->capacity > 0)
            {
                m_truthEdges.push(e);
            }
        }
    }
}

bool GameSession::identifyVertex(int vertex)
{
    if (containsValue(m_foundVertices, vertex))
    {
        m_message = "District " + vertexName(m_level->graph, vertex) + " is already marked.";
        return true;
    }
    if (!containsValue(m_truthVertices, vertex))
    {
        return false;
    }

    m_foundVertices.push(vertex);
    int marked = m_foundVertices.size() + m_foundEdges.size();
    int total = m_truthVertices.size() + m_truthEdges.size();
    m_message = "Marked district " + vertexName(m_level->graph, vertex) + ". " +
        std::to_string(total - marked) + " left.";
    if (marked == total)
    {
        finishIdentification();
    }
    return true;
}

bool GameSession::identifyEdge(int edge)
{
    if (containsValue(m_foundEdges, edge))
    {
        m_message = "Street " + edgeName(m_level->graph, edge) + " is already marked.";
        return true;
    }
    if (!containsValue(m_truthEdges, edge))
    {
        return false;
    }

    m_foundEdges.push(edge);
    int marked = m_foundVertices.size() + m_foundEdges.size();
    int total = m_truthVertices.size() + m_truthEdges.size();
    m_message = "Marked street " + edgeName(m_level->graph, edge) + ". " +
        std::to_string(total - marked) + " left.";
    if (marked == total)
    {
        finishIdentification();
    }
    return true;
}

// Called once every correct district or street is marked by the player.
void GameSession::finishIdentification()
{
    if (m_finished)
    {
        return;
    }
    resetResult(&m_result);

    if (m_level->algorithm == AlgoName::CutVertices)
    {
        copyInto(m_foundVertices, &m_result.cutVertices);
        copyInto(m_foundEdges, &m_result.cutEdges);
        m_valid = m_validator.checkCutVertices(m_level->graph, &m_result.cutVertices, &m_result.cutEdges);
        m_message = "All critical districts and streets are marked.";
        finish(m_valid, m_valid ? Reason::Ok : m_validator.lastReason());
        return;
    }

    // Edmonds-Karp: the marked streets must form the minimum cut and match the max-flow value.
    copyInto(m_foundEdges, &m_result.edges);
    copyInto(m_truthFlows, &m_state.flowPerEdge);
    m_result.flowValue = m_truthFlowValue;
    m_finalCost = m_truthFlowValue;
    m_valid = m_validator.checkMaxFlow(m_level->graph, &m_truthFlows, m_truthFlowValue,
        m_truthCutCapacity, m_level->source, m_level->target);
    m_message = "Minimum cut marked: capacity " + std::to_string(m_truthCutCapacity) +
        " equals maximum flow " + std::to_string(m_truthFlowValue) + ".";
    finish(m_valid, m_valid ? Reason::Ok : m_validator.lastReason());
}

void GameSession::addRouteHeat(const IntArray& edges)
{
    for (int i = 0; i < edges.size(); ++i)
    {
        const GraphEdge* edge = m_level->graph->edgeAt(edges.get(i));
        if (edge != nullptr)
        {
            m_score.addTravelCost(edge->weight);
        }
    }
}

void GameSession::syncFrontier()
{
    m_state.frontier.clear();
    if (m_level == nullptr || m_finished || m_level->kind == MissionKind::Representation)
    {
        return;
    }
    IntArray choices;
    bool edges = false;
    if (collectLegalChoices(&choices, &edges) && !edges)
    {
        copyInto(choices, &m_state.frontier);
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
        reason = Reason::Ok;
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
        IntArray edges;
        int cost = kNull;
        if (m_dijkstra.pathTo(m_level->target, &path, &cost))
        {
            copyInto(path, &m_result.order);
            m_result.cost = cost;
            m_finalCost = cost;
            m_valid = cost == m_level->expectedCost &&
                m_validator.checkPath(m_level->graph, &path, cost, m_level->source, m_level->target);
            reason = m_valid ? Reason::Ok : m_validator.lastReason();
            if (m_dijkstra.pathEdgesTo(m_level->target, &edges))
            {
                addRouteHeat(edges);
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
            m_valid = true;
            reason = Reason::NegativeCycle;
            m_message = "Bellman-Ford detected a source-reachable negative cycle.";
        }
        else
        {
            IntArray path;
            IntArray edges;
            int cost = kNull;
            if (m_bellmanFord.pathTo(m_level->target, &path, &cost))
            {
                copyInto(path, &m_result.order);
                m_result.cost = cost;
                m_finalCost = cost;
                m_valid = cost == m_level->expectedCost &&
                    m_validator.checkPath(m_level->graph, &path, cost, m_level->source, m_level->target);
                reason = m_valid ? Reason::Ok : m_validator.lastReason();
                if (m_bellmanFord.pathEdgesTo(m_level->target, &edges))
                {
                    addRouteHeat(edges);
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
        copyInto(m_state.acceptedEdges, &m_result.edges);
        m_result.cost = m_level->algorithm == AlgoName::Kruskal ?
            m_kruskal.totalWeight() : m_prim.totalWeight();
        m_finalCost = m_result.cost;
        bool forest = m_level->algorithm == AlgoName::Kruskal ?
            m_kruskal.isForest() : m_prim.isForest();
        m_valid = m_validator.checkMst(m_level->graph, &m_result.edges, m_result.cost, forest);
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
            m_result.negativeCycle = false;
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
        copyInto(m_state.color, &m_result.colors);
        if (m_bipartite.isBipartite())
        {
            m_valid = m_validator.checkBipartite(m_level->graph, &m_result.colors);
            reason = m_valid ? Reason::Ok : m_validator.lastReason();
            m_message = "The graph is bipartite; every district has a valid group.";
        }
        else
        {
            m_valid = m_validator.checkBipartiteConflict(m_level->graph, &m_result.colors,
                m_bipartite.conflictEdge());
            reason = Reason::NotBipartite;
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
        copyInto(m_state.flowPerEdge, &m_result.edges);
        IntArray sourceSide;
        bool haveCut = m_maxFlow.minCutSourceSide(&sourceSide);
        int cutCapacity = m_maxFlow.minCutCapacity();
        m_valid = haveCut && m_validator.checkMaxFlow(m_level->graph, &m_state.flowPerEdge,
            m_result.flowValue, cutCapacity, m_level->source, m_level->target);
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
    // Letting the algorithm do the work for an identification mission earns at most one star.
    if (m_usedAlgorithm && isIdentificationLevel() && m_stars > 1)
    {
        m_stars = 1;
    }
    if (m_hudStatus == HudStatus::Won)
    {
        if (m_levels != nullptr)
        {
            m_levels->markCompleted(m_levelIndex);
        }
        m_message += " Mission cleared.";
    }
    else
    {
        m_stars = 0;
        m_message += " Mission failed. Restart to try again.";
    }
    m_state.phase = m_hudStatus == HudStatus::Won ? 1 : 2;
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