#pragma once

#include <SFML/Graphics.hpp>

class Hud
{
public:
    Hud();
    void init(const sf::Font& font);
    void setMission(const sf::String& mission);
    void setValues(int heat, int mistakes, int mistakeTotal, const sf::String& status);
    void draw(sf::RenderTarget& target) const;

    // Returns the bounds of the whole HUD panel.
    sf::FloatRect bounds() const
    {
        return m_panel.getGlobalBounds();
    }

private:
    sf::RectangleShape m_panel;
    sf::Text m_mission;
    sf::Text m_heat;
    sf::Text m_mistakes;
    sf::Text m_status;
    sf::RectangleShape m_alarmTrack;
    sf::RectangleShape m_alarmFill;
};