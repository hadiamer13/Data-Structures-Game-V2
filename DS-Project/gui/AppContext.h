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

    // Session-only. True once a mission's "How to play" overlay has been dismissed.
    bool howToPlaySeen[10] = {};

    // Set by the Briefing HOW TO PLAY button so the next Level screen opens the overlay.
    bool howToPlayRequested = false;
};