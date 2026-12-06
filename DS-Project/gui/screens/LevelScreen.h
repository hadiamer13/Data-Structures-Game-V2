#pragma once

#include "Screen.h"

#include "../AnimationController.h"
#include "../Renderer.h"
#include "../StatePanel.h"
#include "../widgets/Button.h"
#include "../widgets/EventLogPanel.h"
#include "../widgets/Hud.h"
#include "../widgets/HowToPlayOverlay.h"
#include "../widgets/Toolbar.h"
#include "../../contracts/ActionResult.h"
#include "../../contracts/AlgoEvent.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/PlayerAction.h"

class LevelScreen;

// Passes the option index to the callback of one answer button.
struct LevelOptionContext
{
    LevelScreen* owner;
    int index;
};

class LevelScreen : public Screen
{
public:
    explicit LevelScreen(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static const int kOptionButtons = 4;

    static void onToolbar(void* context, int action);
    static void onBack(void* context);
    static void onResult(void* context);
    static void onAlgorithmStep(void* context);
    static void onOption(void* context);

    void applyAction(int actionKind);
    void chooseOption(int index);
    void sendClick(int actionKind, int vertex, int edge);
    void handleCanvasClick(sf::Vector2f point);
    void afterAction(const AlgoEventArray* events);
    void openTutorial();
    sf::FloatRect tutorialTarget(bool* valid) const;
    bool isIdentificationLevel() const;
    void refreshHud();
    void refreshGuidance();
    void refreshQuestions();
    void refreshState();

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
    sf::Text m_guidance;
    sf::Text m_objective;
    sf::RectangleShape m_questionPanel;
    sf::Text m_prompt;
    Button m_options[kOptionButtons];
    LevelOptionContext m_optionContexts[kOptionButtons];
    bool m_optionVisible[kOptionButtons];
    HowToPlayOverlay m_tutorial;

    // Copy of the session state with the player's correct marks added. Used only for drawing 5.1 and 5.2.
    AlgoState m_viewState;
    IntArray m_markedVertices;
    IntArray m_markedEdges;

    // Streets the player may click now (Kruskal and Prim). Drawn in blue.
    IntArray m_candidateEdges;

    float m_finishTimer;
    bool m_leaving;
    int m_selectedVertex;
    int m_selectedEdge;
};