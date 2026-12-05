#pragma once

#include "Screen.h"

#include "../AnimationController.h"
#include "../Renderer.h"
#include "../StatePanel.h"
#include "../widgets/EventLogPanel.h"
#include "../widgets/Hud.h"
#include "../widgets/Toolbar.h"
#include "../widgets/Button.h"
#include "../../contracts/PlayerAction.h"
#include "../../contracts/ActionResult.h"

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
    static void onAlgorithmStep(void* context);
    void applyAction(int actionKind);
    void refreshState();
    void refreshFeedback(const ActionResult& result);
    AppContext* m_context;
    sf::Sprite m_background;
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
};
