#pragma once

#include <SFML/Graphics.hpp>

#include "./Assets.h"

struct AppContext
{
    sf::RenderWindow* window;
    Assets* assets;
    void* uiManager;
    void (*requestScreen)(void*, int);
    int selectedMission;
    int completedStars[10];
    bool demoPlayed[10];
    bool demoMode;
};
