#pragma once

#include "./Screen.h"

#include "../widgets/Button.h"

class MainMenu : public Screen
{
public:
    explicit MainMenu(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static void onStart(void* context);
    static void onInstructions(void* context);
    static void onExit(void* context);
    AppContext* m_context;
    sf::Sprite m_background;
    sf::Text m_title;
    sf::Text m_subtitle;
    sf::Text m_instructions;
    Button m_start;
    Button m_instructionsButton;
    Button m_exit;
    Button m_closeInstructions;
    bool m_showInstructions;
};