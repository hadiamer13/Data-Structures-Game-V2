#pragma once

#include <SFML/Graphics.hpp>

#include "./Button.h"
#include "../HowToPlay.h"

class HowToPlayOverlay
{
public:
    HowToPlayOverlay();

    void init(const sf::Font& font, const sf::Texture* frame);

    bool open(int mission);

    void close();

    bool isActive() const;
    int mission() const;

    const HowToPlayStep* currentStep() const;

    void setHighlight(sf::FloatRect rect, bool valid);

    bool handleEvent(const sf::Event& event, const sf::RenderWindow& window);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

private:
    static void onNext(void* context);
    static void onBack(void* context);
    static void onSkip(void* context);

    void next();
    void back();
    void refresh();
    void layoutPanel();

    const sf::Font* m_font;
    int m_mission;
    int m_index;
    int m_count;
    bool m_active;
    bool m_hasHighlight;
    sf::FloatRect m_highlight;
    sf::FloatRect m_panel;

    sf::RectangleShape m_dim;
    sf::RectangleShape m_outline;
    sf::RectangleShape m_panelShape;
    sf::Vertex m_arrow[2];
    sf::CircleShape m_dot;
    sf::Text m_title;
    sf::Text m_counter;
    sf::Text m_body;

    Button m_back;
    Button m_skip;
    Button m_next;
};