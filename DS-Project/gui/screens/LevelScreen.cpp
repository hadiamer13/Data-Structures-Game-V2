#include "./LevelScreen.h"

#include "../AppContext.h"
#include "../DemoContent.h"
#include "../EventText.h"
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
}

LevelScreen::LevelScreen(AppContext* context)
    : m_context(context), m_selectedVertex(-1), m_selectedEdge(-1)
{
    m_lastAction.kind = ActionKind::Restart;
    m_lastAction.vertex = kNull;
    m_lastAction.edge = kNull;
    m_lastAction.choice = kNull;
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u backgroundSize = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / backgroundSize.x,
        static_cast<float>(Theme::WindowHeight) / backgroundSize.y);
    m_fixture.loadMission(context->selectedMission);
    m_renderer.setCanvas(sf::FloatRect(40.f, 128.f, 760.f, 450.f));
    m_renderer.setGraph(&m_fixture.graph(), &context->assets->font());
    m_renderer.setState(&m_fixture.state());
    m_statePanel.init(context->assets->font());
    m_statePanel.refresh(context->selectedMission, m_fixture.state(), &m_fixture.graph());
    m_hud.init(context->assets->font());
    const MissionInfo* mission = DemoContent::missionAt(context->selectedMission);
    m_hud.setMission(std::string(mission->id) + "  " + mission->title);
    m_hud.setValues(0, 0, "Demo events are mock data");
    m_objective.setFont(context->assets->font());
    m_objective.setString(mission->objective);
    m_objective.setCharacterSize(13);
    m_objective.setFillColor(Theme::Muted);
    m_objective.setPosition(45.f, 108.f);
    m_eventLog.init(context->assets->font());
    m_toolbar.init(context->assets->font(), &context->assets->buttonFrame(), onToolbar, this);
    m_animation.setCallbacks(onDemoStep, this);
    m_back.init(context->assets->font(), "BACK", sf::Vector2f(95.f, 635.f),
        sf::Vector2f(135.f, 45.f), onBack, this);
    m_back.setFrame(&context->assets->buttonFrame());
    m_result.init(context->assets->font(), "DEMO RESULT", sf::Vector2f(350.f, 635.f),
        sf::Vector2f(190.f, 45.f), onResult, this);
    m_result.setFrame(&context->assets->buttonFrame());
    m_result.setEnabled(false);
    m_selection.setFont(context->assets->font());
    m_selection.setCharacterSize(15);
    m_selection.setFillColor(Theme::Current);
    m_selection.setPosition(60.f, 588.f);
    if (context->selectedMission == 4 || context->selectedMission == 5 || context->selectedMission == 9)
    {
        m_selection.setString("Select an edge for this mission (demo input only)");
    }
    else if (context->selectedMission == 7 || context->selectedMission == 8)
    {
        m_selection.setString("Select a vertex or edge for this mission (demo input only)");
    }
    else
    {
        m_selection.setString("Select a vertex for this mission (demo input only)");
    }
}

void LevelScreen::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onBack(this);
        return;
    }
    m_toolbar.handleEvent(event, *m_context->window);
    m_back.handleEvent(event, *m_context->window);
    m_result.handleEvent(event, *m_context->window);
    m_eventLog.handleEvent(event);

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f point = m_context->window->mapPixelToCoords(
            sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        bool edgeOnly = m_context->selectedMission == 4 || m_context->selectedMission == 5 ||
            m_context->selectedMission == 9;
        bool edgeOrVertex = m_context->selectedMission == 7 || m_context->selectedMission == 8;
        if (edgeOnly || edgeOrVertex)
        {
            int edge = m_renderer.pickEdge(point);
            if (edge >= 0)
            {
                m_selectedEdge = edge;
                m_selectedVertex = -1;
                m_renderer.setSelection(m_selectedVertex, m_selectedEdge);
                m_lastAction.kind = ActionKind::SelectEdge;
                m_lastAction.vertex = kNull;
                m_lastAction.edge = edge;
                m_lastAction.choice = edge;
                m_selection.setString("Selected edge " + std::to_string(edge) +
                    "  |  mock PlayerAction kind: SelectEdge");
                return;
            }
        }
        int vertex = m_renderer.pickVertex(point);
        if (vertex >= 0 && !edgeOnly)
        {
            m_selectedVertex = vertex;
            m_selectedEdge = -1;
            m_renderer.setSelection(m_selectedVertex, m_selectedEdge);
            m_lastAction.kind = ActionKind::SelectVertex;
            m_lastAction.vertex = vertex;
            m_lastAction.edge = kNull;
            m_lastAction.choice = vertex;
            const GraphVertex* item = m_fixture.graph().vertexAt(vertex);
            m_selection.setString("Selected vertex " + item->label + "  |  mock PlayerAction kind: SelectVertex");
        }
        else if (edgeOrVertex)
        {
            int edge = m_renderer.pickEdge(point);
            if (edge >= 0)
            {
                m_selectedEdge = edge;
                m_selectedVertex = -1;
                m_renderer.setSelection(m_selectedVertex, m_selectedEdge);
                m_lastAction.kind = ActionKind::SelectEdge;
                m_lastAction.vertex = kNull;
                m_lastAction.edge = edge;
                m_lastAction.choice = edge;
                m_selection.setString("Selected edge " + std::to_string(edge) +
                    "  |  mock PlayerAction kind: SelectEdge");
            }
        }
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
        screen->m_lastAction.kind = ActionKind::Run;
        screen->m_lastAction.vertex = kNull;
        screen->m_lastAction.edge = kNull;
        screen->m_lastAction.choice = kNull;
        screen->m_animation.run();
        screen->m_hud.setValues(0, 0, "Running canned demo events");
    }
    else if (action == ToolbarAction::Step)
    {
        screen->m_lastAction.kind = ActionKind::Step;
        screen->m_lastAction.vertex = kNull;
        screen->m_lastAction.edge = kNull;
        screen->m_lastAction.choice = kNull;
        screen->m_animation.pause();
        screen->m_animation.stepOne();
    }
    else if (action == ToolbarAction::Restart)
    {
        screen->m_lastAction.kind = ActionKind::Restart;
        screen->m_lastAction.vertex = kNull;
        screen->m_lastAction.edge = kNull;
        screen->m_lastAction.choice = kNull;
        screen->m_animation.pause();
        screen->m_fixture.reset();
        screen->m_eventLog.clear();
        screen->m_result.setEnabled(false);
        screen->m_selectedVertex = -1;
        screen->m_selectedEdge = -1;
        screen->m_renderer.setSelection(-1, -1);
        screen->m_hud.setValues(0, 0, "Demo reset to initial state");
        screen->m_selection.setString("Click a vertex or edge to select it (demo input only)");
        screen->refreshState();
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

void LevelScreen::onDemoStep(void* context)
{
    static_cast<LevelScreen*>(context)->advanceDemo();
}

void LevelScreen::advanceDemo()
{
    if (!m_fixture.advance())
    {
        m_animation.pause();
        return;
    }
    AlgoEvent event = m_fixture.events().get(m_fixture.cursor());
    m_eventLog.addLine(describeEventText(event, &m_fixture.graph()));
    refreshState();
    if (m_fixture.complete())
    {
        m_context->demoPlayed[m_context->selectedMission] = true;
        m_animation.pause();
        m_result.setEnabled(true);
        m_hud.setValues(0, 0, "Demo playback ended; no backend result");
    }
}

void LevelScreen::refreshState()
{
    m_renderer.setGraph(&m_fixture.graph(), &m_context->assets->font());
    m_renderer.setState(&m_fixture.state());
    m_statePanel.refresh(m_context->selectedMission, m_fixture.state(), &m_fixture.graph());
}
