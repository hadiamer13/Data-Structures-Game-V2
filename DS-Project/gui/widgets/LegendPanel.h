#pragma once

#include <SFML/Graphics.hpp>

// Toggleable key panel. Explains every label the renderer draws, the colour meanings,
// and the HUD terms. Hidden by default so it never covers the graph canvas.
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