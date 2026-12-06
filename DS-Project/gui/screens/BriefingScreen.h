#pragma once

#include "./Screen.h"

#include "../widgets/Button.h"

class BriefingScreen : public Screen
{
public:
    explicit BriefingScreen(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static void onStart(void* context);
    static void onBack(void* context);
    static void onHowToPlay(void* context);
    AppContext* m_context;
    sf::Sprite m_background;
    sf::RectangleShape m_panel;
    sf::Text m_title;
    sf::Text m_algorithm;
    sf::Text m_objective;
    sf::Text m_dataNotice;
    Button m_start;
    Button m_back;
    Button m_howTo;
};