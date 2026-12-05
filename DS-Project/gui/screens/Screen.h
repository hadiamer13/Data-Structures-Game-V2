#pragma once

#include <SFML/Graphics.hpp>

struct AppContext;

class Screen
{
public:
    virtual ~Screen()
    {
    }
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
};
