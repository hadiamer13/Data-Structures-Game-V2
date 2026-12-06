#pragma once

#include "./Screen.h"

#include "../widgets/Button.h"

class ResultScreen : public Screen
{
public:
    explicit ResultScreen(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static void onRetry(void* context);
    static void onCampaign(void* context);
    AppContext* m_context;
    sf::Sprite m_background;
    sf::RectangleShape m_panel;
    sf::Text m_title;
    sf::Text m_outcome;
    sf::Text m_stars;
    sf::Text m_reference;
    sf::Text m_glossary;
    Button m_retry;
    Button m_campaign;
};