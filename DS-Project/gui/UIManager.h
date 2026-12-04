#pragma once

#include <SFML/Graphics.hpp>

#include "AppContext.h"
#include "../game/GameSession.h"
#include "../game/LevelManager.h"

class Screen;

namespace ScreenId
{
    inline const int MainMenu = 0;
    inline const int Campaign = 1;
    inline const int Briefing = 2;
    inline const int Level = 3;
    inline const int Result = 4;
}

class UIManager
{
public:
    UIManager();
    ~UIManager();
    void start(sf::RenderWindow* window, Assets* assets);
    void requestScreen(int screenId);
    void requestQuit();
    void handleEvent(const sf::Event& event);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    AppContext& context();

private:
    static void requestScreenThunk(void* manager, int screenId);
    Screen* makeScreen(int screenId);
    void applyPending();
    AppContext m_context;
    Screen* m_current;
    int m_pendingScreen;
    bool m_hasPending;
    bool m_quitRequested;
    LevelManager m_levels;
    GameSession m_session;
    std::string m_levelLoadError;
};
