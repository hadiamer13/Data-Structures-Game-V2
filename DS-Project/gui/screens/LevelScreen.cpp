#include "./LevelScreen.h"

#include "../AppContext.h"
#include "../EventText.h"
#include "../MissionCatalog.h"
#include "../TextFit.h"
#include "../Theme.h"
#include "../UIManager.h"

namespace
{
    namespace ToolbarAction
    {
        inline const int Run = 0;
        inline const int Step = 1;
        inline const int Restart = 2;
    }

    // Seconds the finished board stays on screen before the result screen opens.
    inline const float kResultDelaySeconds = 1.2f;

    // Half-size of the outline drawn around a highlighted district in the tutorial.
    inline const float kVertexHighlightHalf = 26.f;

    // Index of mission 1.1, the representation mission with the question panel.
    inline const int kRepresentationMission = 0;

    PlayerAction makeAction(int kind)
    {
        PlayerAction action;
        action.kind = kind;
        action.vertex = kNull;
        action.edge = kNull;
        action.choice = kNull;
        return action;
    }

    void setContainedText(sf::Text* text, const sf::String& value,
        float width, float height, unsigned maximumSize, unsigned minimumSize)
    {
        unsigned size = maximumSize;
        float spacing = 1.f;
        text->setString(TextFit::fit(*text->getFont(), value, maximumSize,
            minimumSize, width, height, 1.f, &size, &spacing));
        text->setCharacterSize(size);
        text->setLineSpacing(spacing);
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

    void addUnique(IntArray* values, int value)
    {
        if (!containsValue(*values, value))
        {
            values->push(value);
        }
    }

    // Builds the picture drawn during 5.1 and 5.2: the algorithm's visited set plus the player's marks.
    void buildMarkView(AlgoState* view, const AlgoState& source, const IntArray& markedVertices,
        const IntArray& markedEdges, int vertexCount)
    {
        for (int v = 0; v < vertexCount; ++v)
        {
            int seen = StateConst::Unvisited;
            if (source.visited.get(v) == StateConst::Visited || containsValue(markedVertices, v))
            {
                seen = StateConst::Visited;
            }
            view->visited.set(v, seen);
        }
        view->frontier.clear();
        view->current = source.current;
        view->acceptedEdges.clear();
        for (int i = 0; i < markedEdges.size(); ++i)
        {
            view->acceptedEdges.push(markedEdges.get(i));
        }
    }
}

LevelScreen::LevelScreen(AppContext* context)
    : m_context(context), m_finishTimer(0.f), m_leaving(false),
    m_selectedVertex(kNull), m_selectedEdge(kNull)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u backgroundSize = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / backgroundSize.x,
        static_cast<float>(Theme::WindowHeight) / backgroundSize.y);
    if (context->selectedMission == kRepresentationMission)
    {
        m_renderer.setCanvas(sf::FloatRect(40.f, 128.f, 760.f, 300.f));
    }
    else
    {
        m_renderer.setCanvas(sf::FloatRect(40.f, 128.f, 760.f, 450.f));
    }
    m_statePanel.init(context->assets->font());
    m_hud.init(context->assets->font());

    const MissionInfo* mission = MissionCatalog::missionAt(context->selectedMission);
    const LevelData* level = context->levels == nullptr ? nullptr :
        context->levels->levelAt(context->selectedMission);
    if (context->session != nullptr && level != nullptr)
    {
        context->session->startLevel(context->selectedMission);
    }
    std::string title = level == nullptr ? mission->title : level->title;
    std::string id = level == nullptr ? mission->id : level->id;
    m_hud.setMission(id + "  " + title);

    m_objective.setFont(context->assets->font());
    m_objective.setCharacterSize(13);
    m_objective.setFillColor(Theme::Muted);
    m_objective.setPosition(45.f, 108.f);
    setContainedText(&m_objective, mission->objective,
        static_cast<float>(Theme::WindowWidth) - 160.f, 17.f, 13, 8);

    m_eventLog.init(context->assets->font());
    m_toolbar.init(context->assets->font(), &context->assets->buttonFrame(), onToolbar, this);
    m_animation.setCallbacks(onAlgorithmStep, this);
    m_back.init(context->assets->font(), "BACK", sf::Vector2f(95.f, 635.f),
        sf::Vector2f(135.f, 45.f), onBack, this);
    m_back.setFrame(&context->assets->buttonFrame());
    m_result.init(context->assets->font(), "VIEW RESULT", sf::Vector2f(350.f, 635.f),
        sf::Vector2f(190.f, 45.f), onResult, this);
    m_result.setFrame(&context->assets->buttonFrame());
    m_result.setEnabled(false);

    // The click-help line sits between the canvas and the buttons.
    m_guidance.setFont(context->assets->font());
    m_guidance.setCharacterSize(15);
    m_guidance.setFillColor(Theme::Current);
    m_guidance.setPosition(60.f, 594.f);

    m_tutorial.init(context->assets->font(), &context->assets->buttonFrame());

    m_questionPanel.setPosition(40.f, 440.f);
    m_questionPanel.setSize(sf::Vector2f(760.f, 138.f));
    m_questionPanel.setFillColor(Theme::Panel);
    m_questionPanel.setOutlineColor(Theme::PanelLine);
    m_questionPanel.setOutlineThickness(2.f);
    m_prompt.setFont(context->assets->font());
    m_prompt.setCharacterSize(16);
    m_prompt.setFillColor(Theme::Text);
    m_prompt.setPosition(60.f, 448.f);
    for (int i = 0; i < kOptionButtons; ++i)
    {
        m_optionVisible[i] = false;
        m_optionContexts[i].owner = this;
        m_optionContexts[i].index = i;
        m_options[i].init(context->assets->font(), "",
            sf::Vector2f(135.f + static_cast<float>(i) * 190.f, 530.f),
            sf::Vector2f(170.f, 44.f), onOption, &m_optionContexts[i]);
        m_options[i].setFrame(&context->assets->buttonFrame());
    }

    // The view copy is sized to the level's districts once, then overwritten on every refresh.
    resetState(&m_viewState);
    int vertexCount = (level != nullptr && level->graph != nullptr) ? level->graph->vertexCount() : 0;
    for (int v = 0; v < vertexCount; ++v)
    {
        m_viewState.visited.push(StateConst::Unvisited);
    }

    refreshState();
    refreshHud();
    refreshGuidance();
    refreshQuestions();

    // The tutorial opens on the first visit to a mission, or when the briefing asked for it.
    int missionIndex = context->selectedMission;
    bool validMission = missionIndex >= 0 && missionIndex < 10;
    if (context->howToPlayRequested || (validMission && !context->howToPlaySeen[missionIndex]))
    {
        openTutorial();
    }
    context->howToPlayRequested = false;
}

void LevelScreen::handleEvent(const sf::Event& event)
{
    // While the tutorial is open it takes every event, including Escape (which closes it first).
    if (m_tutorial.isActive())
    {
        m_tutorial.handleEvent(event, *m_context->window);
        return;
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onBack(this);
        return;
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::H)
    {
        openTutorial();
        return;
    }
    for (int i = 0; i < kOptionButtons; ++i)
    {
        if (m_optionVisible[i])
        {
            m_options[i].handleEvent(event, *m_context->window);
        }
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::D &&
        m_context->session != nullptr && m_context->session->level() != nullptr &&
        m_context->session->level()->algorithm == AlgoName::Traversal &&
        m_context->session->level()->kind == MissionKind::Selection)
    {
        bool useDfs = m_context->session->traversalMode() == 0;
        if (m_context->session->setDepthFirst(useDfs))
        {
            m_eventLog.clear();
            afterAction(nullptr);
        }
    }
    m_toolbar.handleEvent(event, *m_context->window);
    m_back.handleEvent(event, *m_context->window);
    m_result.handleEvent(event, *m_context->window);
    m_eventLog.handleEvent(event);

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f point = m_context->window->mapPixelToCoords(
            sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        handleCanvasClick(point);
    }
}

void LevelScreen::update(float dt)
{
    // While the tutorial is open the level is frozen: the animation and the result timer do not run.
    if (m_tutorial.isActive())
    {
        bool valid = false;
        sf::FloatRect target = tutorialTarget(&valid);
        m_tutorial.setHighlight(target, valid);
        m_tutorial.update(dt);
        return;
    }

    m_animation.update(dt);
    m_toolbar.update(dt);
    m_back.update(dt);
    m_result.update(dt);
    for (int i = 0; i < kOptionButtons; ++i)
    {
        if (m_optionVisible[i])
        {
            m_options[i].update(dt);
        }
    }

    // The result opens by itself once the level ends. VIEW RESULT is still there as a shortcut.
    if (!m_leaving && m_context->session != nullptr && m_context->session->finished())
    {
        m_finishTimer += dt;
        if (m_finishTimer >= kResultDelaySeconds)
        {
            m_leaving = true;
            m_context->requestScreen(m_context->uiManager, ScreenId::Result);
        }
    }
}

void LevelScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    m_hud.draw(window);
    window.draw(m_objective);
    m_renderer.draw(window);
    m_statePanel.draw(window);
    if (m_context->selectedMission != kRepresentationMission)
    {
        m_eventLog.draw(window);
    }
    else
    {
        window.draw(m_questionPanel);
        window.draw(m_prompt);
        for (int i = 0; i < kOptionButtons; ++i)
        {
            if (m_optionVisible[i])
            {
                m_options[i].draw(window);
            }
        }
    }
    window.draw(m_guidance);
    m_back.draw(window);
    m_result.draw(window);
    m_toolbar.draw(window);
    if (m_tutorial.isActive())
    {
        m_tutorial.draw(window);
    }
}

void LevelScreen::onToolbar(void* context, int action)
{
    LevelScreen* screen = static_cast<LevelScreen*>(context);
    if (action == ToolbarAction::Run)
    {
        if (screen->isIdentificationLevel() || screen->m_context->session == nullptr ||
            screen->m_context->session->level() == nullptr ||
            screen->m_context->session->level()->kind != MissionKind::Representation)
        {
            screen->m_animation.run();
        }
        else
        {
            screen->applyAction(ActionKind::Run);
        }
    }
    else if (action == ToolbarAction::Step)
    {
        screen->m_animation.pause();
        screen->applyAction(ActionKind::Step);
    }
    else if (action == ToolbarAction::Restart)
    {
        screen->m_animation.pause();
        screen->m_eventLog.clear();
        screen->m_selectedVertex = kNull;
        screen->m_selectedEdge = kNull;
        screen->m_renderer.setSelection(kNull, kNull);
        screen->m_markedVertices.clear();
        screen->m_markedEdges.clear();
        screen->applyAction(ActionKind::Restart);
    }
}

void LevelScreen::onBack(void* context)
{
    LevelScreen* screen = static_cast<LevelScreen*>(context);
    screen->m_animation.pause();
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Briefing);
}

void LevelScreen::onResult(void* context)
{
    LevelScreen* screen = static_cast<LevelScreen*>(context);
    screen->m_animation.pause();
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Result);
}

void LevelScreen::onAlgorithmStep(void* context)
{
    LevelScreen* screen = static_cast<LevelScreen*>(context);
    screen->applyAction(ActionKind::Step);
    if (screen->m_context->session == nullptr || screen->m_context->session->finished())
    {
        screen->m_animation.pause();
    }
}

void LevelScreen::onOption(void* context)
{
    LevelOptionContext* option = static_cast<LevelOptionContext*>(context);
    option->owner->chooseOption(option->index);
}

void LevelScreen::applyAction(int actionKind)
{
    if (m_context->session == nullptr)
    {
        return;
    }
    PlayerAction action = makeAction(actionKind);
    ActionResult result = m_context->session->apply(action);
    afterAction(result.events);
}

void LevelScreen::chooseOption(int index)
{
    if (m_context->session == nullptr)
    {
        return;
    }
    PlayerAction action = makeAction(ActionKind::Choose);
    action.choice = index;
    ActionResult result = m_context->session->apply(action);
    afterAction(result.events);
}

// Routes one click on the canvas to the element the current mission accepts.
// Clicks on anything else do nothing, so they are not counted as mistakes.
void LevelScreen::handleCanvasClick(sf::Vector2f point)
{
    if (m_context->session == nullptr || m_context->session->finished())
    {
        return;
    }
    const LevelData* level = m_context->session->level();
    if (level == nullptr || level->graph == nullptr || level->kind == MissionKind::Representation)
    {
        return;
    }

    bool wantsVertex = false;
    bool wantsEdge = false;
    if (level->algorithm == AlgoName::Traversal || level->algorithm == AlgoName::Dijkstra ||
        level->algorithm == AlgoName::Kahn)
    {
        wantsVertex = true;
    }
    else if (level->algorithm == AlgoName::Kruskal || level->algorithm == AlgoName::Prim ||
        level->algorithm == AlgoName::EdmondsKarp)
    {
        wantsEdge = true;
    }
    else if (level->algorithm == AlgoName::CutVertices)
    {
        wantsVertex = true;
        wantsEdge = true;
    }
    if (!wantsVertex && !wantsEdge)
    {
        return;
    }

    // Districts are checked before streets, because a district sits where its streets meet.
    int vertex = wantsVertex ? m_renderer.pickVertex(point) : kNull;
    int edge = kNull;
    if (vertex < 0 && wantsEdge)
    {
        edge = m_renderer.pickEdge(point);
    }

    if (vertex >= 0)
    {
        m_selectedVertex = vertex;
        m_selectedEdge = kNull;
        sendClick(ActionKind::SelectVertex, vertex, kNull);
    }
    else if (edge >= 0)
    {
        m_selectedVertex = kNull;
        m_selectedEdge = edge;
        sendClick(ActionKind::SelectEdge, kNull, edge);
    }
    else
    {
        return;
    }
    m_renderer.setSelection(m_selectedVertex, m_selectedEdge);
}

void LevelScreen::sendClick(int actionKind, int vertex, int edge)
{
    PlayerAction action = makeAction(actionKind);
    action.vertex = vertex;
    action.edge = edge;
    action.choice = actionKind == ActionKind::SelectVertex ? vertex : edge;
    ActionResult result = m_context->session->apply(action);

    // A correct mark stays on the canvas for 5.1 and 5.2.
    if (result.accepted && isIdentificationLevel())
    {
        if (vertex >= 0)
        {
            addUnique(&m_markedVertices, vertex);
        }
        if (edge >= 0)
        {
            addUnique(&m_markedEdges, edge);
        }
    }
    afterAction(result.events);
}

// Shared refresh after any session call: log the new events, then redraw every panel.
void LevelScreen::afterAction(const AlgoEventArray* events)
{
    if (m_context->session == nullptr)
    {
        return;
    }
    const Graph* graph = m_context->session->graph();
    if (events != nullptr && graph != nullptr)
    {
        for (int i = 0; i < events->size(); ++i)
        {
            m_eventLog.addLine(describeEventText(events->get(i), graph));
        }
    }

    refreshHud();
    refreshGuidance();
    refreshQuestions();
    refreshState();

    if (m_context->session->finished())
    {
        m_animation.pause();
        m_result.setEnabled(true);
        if (m_context->session->stars() > m_context->completedStars[m_context->selectedMission])
        {
            m_context->completedStars[m_context->selectedMission] = m_context->session->stars();
        }
    }
    else
    {
        m_finishTimer = 0.f;
    }
}

void LevelScreen::openTutorial()
{
    int mission = m_context->selectedMission;
    if (mission < 0 || mission >= 10)
    {
        return;
    }
    if (m_tutorial.open(mission))
    {
        m_context->howToPlaySeen[mission] = true;
    }
}

// Returns the on-screen rectangle that the current tutorial step points at.
sf::FloatRect LevelScreen::tutorialTarget(bool* valid) const
{
    *valid = false;
    const HowToPlayStep* step = m_tutorial.currentStep();
    if (step == nullptr || m_context->session == nullptr)
    {
        return sf::FloatRect();
    }

    if (step->highlight == HighlightKind::Canvas)
    {
        *valid = true;
        return m_renderer.canvasBounds();
    }
    if (step->highlight == HighlightKind::Vertex)
    {
        const Graph* graph = m_context->session->graph();
        if (graph == nullptr)
        {
            return sf::FloatRect();
        }
        int vertex = step->target;
        if (vertex == HowToTarget::FirstFrontier)
        {
            const AlgoState& state = m_context->session->state();
            vertex = state.frontier.size() > 0 ? state.frontier.get(0) : kNull;
        }
        if (graph->vertexAt(vertex) == nullptr)
        {
            return sf::FloatRect();
        }
        sf::Vector2f center = m_renderer.vertexScreenPosition(vertex);
        *valid = true;
        return sf::FloatRect(center.x - kVertexHighlightHalf, center.y - kVertexHighlightHalf,
            2.f * kVertexHighlightHalf, 2.f * kVertexHighlightHalf);
    }
    if (step->highlight == HighlightKind::Run)
    {
        *valid = true;
        return m_toolbar.buttonBounds(ToolbarAction::Run);
    }
    if (step->highlight == HighlightKind::Step)
    {
        *valid = true;
        return m_toolbar.buttonBounds(ToolbarAction::Step);
    }
    if (step->highlight == HighlightKind::Restart)
    {
        *valid = true;
        return m_toolbar.buttonBounds(ToolbarAction::Restart);
    }
    if (step->highlight == HighlightKind::StatePanel)
    {
        *valid = true;
        return m_statePanel.bounds();
    }
    if (step->highlight == HighlightKind::EventLog)
    {
        if (m_context->selectedMission == kRepresentationMission)
        {
            return sf::FloatRect();
        }
        *valid = true;
        return m_eventLog.bounds();
    }
    if (step->highlight == HighlightKind::Hud || step->highlight == HighlightKind::Message)
    {
        // The session message is shown in the HUD status box.
        *valid = true;
        return m_hud.bounds();
    }
    return sf::FloatRect();
}

bool LevelScreen::isIdentificationLevel() const
{
    if (m_context->session == nullptr)
    {
        return false;
    }
    const LevelData* level = m_context->session->level();
    if (level == nullptr || level->kind == MissionKind::Representation)
    {
        return false;
    }
    return level->algorithm == AlgoName::CutVertices || level->algorithm == AlgoName::EdmondsKarp;
}

void LevelScreen::refreshHud()
{
    if (m_context->session == nullptr)
    {
        return;
    }
    const LevelData* level = m_context->session->level();
    int mistakeTotal = 0;
    if (level != nullptr && level->kind != MissionKind::Route)
    {
        mistakeTotal = m_context->session->mistakeBudget();
    }
    m_hud.setValues(m_context->session->heat(), m_context->session->mistakes(), mistakeTotal,
        m_context->session->message());
}

// Shows where to click while playing, or the outcome once the level has ended.
void LevelScreen::refreshGuidance()
{
    if (m_context->session == nullptr)
    {
        return;
    }
    std::string text = m_context->session->finished() ?
        m_context->session->goalText() : m_context->session->clickHelpText();
    setContainedText(&m_guidance, text, 1150.f, 18.f, 15, 9);
}

void LevelScreen::refreshQuestions()
{
    bool active = m_context->session != nullptr && m_context->session->level() != nullptr &&
        m_context->session->level()->kind == MissionKind::Representation &&
        !m_context->session->finished();

    for (int i = 0; i < kOptionButtons; ++i)
    {
        m_optionVisible[i] = active && i < m_context->session->optionCount();
    }
    if (!active)
    {
        m_prompt.setString("");
        return;
    }
    setContainedText(&m_prompt, m_context->session->questionPrompt(), 720.f, 56.f, 16, 11);
    for (int i = 0; i < kOptionButtons; ++i)
    {
        if (m_optionVisible[i])
        {
            m_options[i].setLabel(m_context->session->optionLabel(i));
        }
    }
}

void LevelScreen::refreshState()
{
    if (m_context->session == nullptr)
    {
        return;
    }
    int mode = m_context->selectedMission;
    const Graph* graph = m_context->session->graph();
    const AlgoState& sessionState = m_context->session->state();

    if (mode == 1)
    {
        m_hud.setMission(m_context->session->traversalMode() != 0 ?
            "1.2  Scout the Districts  |  DFS" : "1.2  Scout the Districts  |  BFS");
    }

    m_renderer.setGraph(graph, &m_context->assets->font());
    if (isIdentificationLevel() && !m_context->session->finished() && graph != nullptr)
    {
        buildMarkView(&m_viewState, sessionState, m_markedVertices, m_markedEdges,
            graph->vertexCount());
        m_renderer.setState(&m_viewState);
    }
    else
    {
        m_renderer.setState(&sessionState);
    }

    // Blue streets are the choices the player may click now (Kruskal and Prim).
    m_candidateEdges.clear();
    IntArray choices;
    bool choicesAreEdges = false;
    if (!m_context->session->finished() &&
        m_context->session->legalChoices(&choices, &choicesAreEdges) && choicesAreEdges)
    {
        for (int i = 0; i < choices.size(); ++i)
        {
            m_candidateEdges.push(choices.get(i));
        }
    }
    m_renderer.setCandidateEdges(&m_candidateEdges);

    m_statePanel.refresh(mode, sessionState, graph);
}