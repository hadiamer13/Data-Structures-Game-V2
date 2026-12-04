#pragma once

#include "Screen.h"

#include "../AnimationController.h"
#include "../DemoContent.h"
#include "../Renderer.h"
#include "../StatePanel.h"
#include "../widgets/EventLogPanel.h"
#include "../widgets/Hud.h"
#include "../widgets/Toolbar.h"
#include "../widgets/Button.h"
#include "../../contracts/PlayerAction.h"

struct LevelButtonContext
{
    class LevelScreen* owner;
    int action;
};

class LevelScreen : public Screen
{
public:
    explicit LevelScreen(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static void onToolbar(void* context, int action);
    static void onBack(void* context);
    static void onResult(void* context);
    static void onDemoStep(void* context);
    void advanceDemo();
    void refreshState();
    AppContext* m_context;
    sf::Sprite m_background;
    DemoFixture m_fixture;
    Renderer m_renderer;
    StatePanel m_statePanel;
    Hud m_hud;
    EventLogPanel m_eventLog;
    Toolbar m_toolbar;
    AnimationController m_animation;
    Button m_back;
    Button m_result;
    sf::Text m_selection;
    sf::Text m_objective;
    int m_selectedVertex;
    int m_selectedEdge;
    PlayerAction m_lastAction;
};
