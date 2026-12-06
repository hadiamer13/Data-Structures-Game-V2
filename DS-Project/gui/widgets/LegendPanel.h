#pragma once

#include <SFML/Graphics.hpp>

class LegendPanel
{
public:
    LegendPanel();
    void init(const sf::Font& font);
    void toggle();
    void hide();
    bool isVisible() const;
    void draw(sf::RenderTarget& target) const;

private:
    bool m_visible;
    sf::RectangleShape m_panel;
    sf::Text m_title;
    sf::Text m_content;
};