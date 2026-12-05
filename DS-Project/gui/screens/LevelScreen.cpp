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
}

LevelScreen::LevelScreen(AppContext* context)
    : m_context(context), m_selectedVertex(kNull), m_selectedEdge(kNull)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u backgroundSize = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / backgroundSize.x,
        static_cast<float>(Theme::WindowHeight) / backgroundSize.y);
    m_renderer.setCanvas(sf::FloatRect(40.f, 128.f, 760.f, 450.f));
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
    m_selection.setFont(context->assets->font());
    m_selection.setCharacterSize(15);
    m_selection.setFillColor(Theme::Current);
    m_selection.setPosition(60.f, 588.f);
    if (context->session != nullptr && context->session->level() != nullptr)
    {
        std::string instruction = context->session->message();
        if (context->selectedMission == 1)
        {
            instruction += " Press D to switch to DFS.";
        }
        setContainedText(&m_selection, instruction, 1150.f, 34.f, 15, 9);
    }
    else
    {
        setContainedText(&m_selection, context->levelLoadError == nullptr ?
            "Campaign data is unavailable." : *context->levelLoadError, 1150.f, 34.f, 15, 9);
    }
    refreshState();
    refreshFeedback(ActionResult{false, HudStatus::Playing, 0, 0, 0, nullptr});
}

void LevelScreen::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onBack(this);
        return;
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
            setContainedText(&m_selection, useDfs ? "DFS selected. Click a legal frontier district or use Step; press D for BFS." :
                "BFS selected. Click the next frontier district or use Step; press D for DFS.",
                1150.f, 34.f, 15, 9);
            refreshState();
        }
    }
    m_toolbar.handleEvent(event, *m_context->window);
    m_back.handleEvent(event, *m_context->window);
    m_result.handleEvent(event, *m_context->window);
    m_eventLog.handleEvent(event);

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left &&
        m_context->session != nullptr && m_context->session->graph() != nullptr)
    {
        sf::Vector2f point = m_context->window->mapPixelToCoords(
            sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        const LevelData* level = m_context->session->level();
        bool edgeFirst = level->algorithm == AlgoName::Kruskal || level->algorithm == AlgoName::Prim;
        int edge = edgeFirst ? m_renderer.pickEdge(point) : kNull;
        if (edge >= 0)
        {
            m_selectedEdge = edge;
            m_selectedVertex = kNull;
            PlayerAction action = makeAction(ActionKind::SelectEdge);
            action.edge = edge;
            action.choice = edge;
            refreshFeedback(m_context->session->apply(action));
        }
        else if ((level->kind == MissionKind::Selection && level->algorithm == AlgoName::Traversal) ||
            level->algorithm == AlgoName::Dijkstra)
        {
            int vertex = m_renderer.pickVertex(point);
            if (vertex >= 0)
            {
                m_selectedVertex = vertex;
                m_selectedEdge = kNull;
                PlayerAction action = makeAction(ActionKind::SelectVertex);
                action.vertex = vertex;
                action.choice = vertex;
                refreshFeedback(m_context->session->apply(action));
            }
        }
        m_renderer.setSelection(m_selectedVertex, m_selectedEdge);
    }
}

void LevelScreen::update(float dt)
{
    m_animation.update(dt);
    m_toolbar.update(dt);
    m_back.update(dt);
    m_result.update(dt);
}

void LevelScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    m_hud.draw(window);
    window.draw(m_objective);
    m_renderer.draw(window);
    m_statePanel.draw(window);
    if (m_context->selectedMission != 0)
    {
        m_eventLog.draw(window);
    }
    window.draw(m_selection);
    m_back.draw(window);
    m_result.draw(window);
    m_toolbar.draw(window);
}

void LevelScreen::onToolbar(void* context, int action)
{
    LevelScreen* screen = static_cast<LevelScreen*>(context);
    if (action == ToolbarAction::Run)
    {
        if (screen->m_context->session != nullptr && screen->m_context->session->level() != nullptr &&
            screen->m_context->session->level()->kind == MissionKind::Representation)
        {
            screen->applyAction(ActionKind::Run);
        }
        else
        {
            screen->m_animation.run();
            screen->m_selection.setString("Running the selected algorithm.");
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

void LevelScreen::applyAction(int actionKind)
{
    if (m_context->session == nullptr)
    {
        return;
    }
    PlayerAction action = makeAction(actionKind);
    ActionResult result = m_context->session->apply(action);
    refreshFeedback(result);
}

void LevelScreen::refreshFeedback(const ActionResult& result)
{
    if (m_context->session == nullptr)
    {
        return;
    }
    setContainedText(&m_selection, m_context->session->message(), 1150.f, 34.f, 15, 9);
    int mistakeTotal = m_context->session->level() != nullptr &&
        m_context->session->level()->kind != MissionKind::Route ? 3 : 0;
    m_hud.setValues(result.heat, result.mistakes, mistakeTotal, m_context->session->message());
    if (result.events != nullptr && m_context->session->graph() != nullptr)
    {
        for (int i = 0; i < result.events->size(); ++i)
        {
            m_eventLog.addLine(describeEventText(result.events->get(i), m_context->session->graph()));
        }
    }
    if (m_context->session->finished())
    {
        m_animation.pause();
        m_result.setEnabled(true);
        if (m_context->session->stars() > m_context->completedStars[m_context->selectedMission])
        {
            m_context->completedStars[m_context->selectedMission] = m_context->session->stars();
        }
    }
    refreshState();
}

void LevelScreen::refreshState()
{
    const AlgoState* state = nullptr;
    const Graph* graph = nullptr;
    int mode = m_context->selectedMission;
    if (m_context->session != nullptr)
    {
        graph = m_context->session->graph();
        state = &m_context->session->state();
        if (m_context->session->traversalMode() != 0 && mode == 1)
        {
            m_hud.setMission("1.2  Scout the Districts  |  DFS");
        }
        else if (mode == 1)
        {
            m_hud.setMission("1.2  Scout the Districts  |  BFS");
        }
    }
    m_renderer.setGraph(graph, &m_context->assets->font());
    m_renderer.setState(state);
    if (state != nullptr)
    {
        m_statePanel.refresh(mode, *state, graph);
    }
}
