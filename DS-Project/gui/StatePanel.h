#pragma once

#include <SFML/Graphics.hpp>

#include "../contracts/AlgoState.h"
#include "../engine/Graph.h"

class StatePanel
{
public:
    StatePanel();
    void init(const sf::Font& font);
    void refresh(int missionIndex, const AlgoState& state, const Graph* graph);
    void draw(sf::RenderTarget& target) const;

    // Returns the bounds of the state panel.
    sf::FloatRect bounds() const
    {
        return m_panel.getGlobalBounds();
    }

private:
    sf::RectangleShape m_panel;
    sf::Text m_title;
    sf::Text m_content;
};