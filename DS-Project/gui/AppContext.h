#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "./Assets.h"

class GameSession;
class LevelManager;

struct AppContext
{
    sf::RenderWindow* window;
    Assets* assets;
    void* uiManager;
    void (*requestScreen)(void*, int);
    int selectedMission;
    int completedStars[10];
    bool debugUnlockAll;
    LevelManager* levels;
    GameSession* session;
    const std::string* levelLoadError;

    bool howToPlaySeen[10] = {};

    bool howToPlayRequested = false;
};