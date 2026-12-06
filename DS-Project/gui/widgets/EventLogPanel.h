#pragma once

#include <SFML/Graphics.hpp>

#include <string>

class EventLogPanel
{
public:
    EventLogPanel();
    void init(const sf::Font& font);
    void clear();
    void addLine(const sf::String& line);
    void handleEvent(const sf::Event& event);
    void draw(sf::RenderTarget& target) const;

    // Returns the bounds of the event log panel.
    sf::FloatRect bounds() const
    {
        return m_panel.getGlobalBounds();
    }

private:
    sf::RectangleShape m_panel;
    sf::Text m_title;
    sf::Text m_content;
    std::string m_entries[6];
};