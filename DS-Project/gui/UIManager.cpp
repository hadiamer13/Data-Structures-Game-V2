#include "./UIManager.h"

#include <fstream>

#include "./screens/Screen.h"
#include "./screens/BriefingScreen.h"
#include "./screens/CampaignMap.h"
#include "./screens/MainMenu.h"
#include "./screens/LevelScreen.h"
#include "./screens/ResultScreen.h"

UIManager::UIManager()
    : m_current(nullptr), m_pendingScreen(-1), m_hasPending(false), m_quitRequested(false),
      m_session(&m_levels)
{
    m_context.window = nullptr;
    m_context.assets = nullptr;
    m_context.uiManager = this;
    m_context.requestScreen = requestScreenThunk;
    m_context.selectedMission = 0;
    m_context.debugUnlockAll = false;
    m_context.levels = &m_levels;
    m_context.session = &m_session;
    m_context.levelLoadError = &m_levelLoadError;
    for (int i = 0; i < 10; ++i)
    {
        m_context.completedStars[i] = 0;
    }
}

UIManager::~UIManager()
{
    delete m_current;
}

void UIManager::start(sf::RenderWindow* window, Assets* assets)
{
    m_context.window = window;
    m_context.assets = assets;
    const char* candidates[5] = {"levels", "DS-Project/levels", "../DS-Project/levels",
        "../../DS-Project/levels", "../../../levels"};
    bool loaded = false;
    for (int i = 0; i < 5 && !loaded; ++i)
    {
        std::ifstream probe(std::string(candidates[i]) + "/act1.json", std::ios::binary);
        if (probe.good())
        {
            loaded = m_levels.loadAll(candidates[i], &m_levelLoadError);
        }
    }
    if (!loaded && m_levelLoadError.empty())
    {
        m_levelLoadError = "Campaign level files could not be found.";
    }
    requestScreen(ScreenId::MainMenu);
    applyPending();
}

void UIManager::requestScreen(int screenId)
{
    m_pendingScreen = screenId;
    m_hasPending = true;
}

void UIManager::requestQuit()
{
    m_quitRequested = true;
}

void UIManager::handleEvent(const sf::Event& event)
{
    if (m_current != nullptr)
    {
        m_current->handleEvent(event);
    }
    applyPending();
    if (m_quitRequested && m_context.window != nullptr)
    {
        m_context.window->close();
    }
}

void UIManager::update(float dt)
{
    if (m_current != nullptr)
    {
        m_current->update(dt);
    }
    applyPending();
}

void UIManager::draw(sf::RenderWindow& window)
{
    if (m_current != nullptr)
    {
        m_current->draw(window);
    }
}

AppContext& UIManager::context()
{
    return m_context;
}

Screen* UIManager::makeScreen(int screenId)
{
    if (screenId == ScreenId::MainMenu)
    {
        return new MainMenu(&m_context);
    }
    if (screenId == ScreenId::Campaign)
    {
        return new CampaignMap(&m_context);
    }
    if (screenId == ScreenId::Briefing)
    {
        return new BriefingScreen(&m_context);
    }
    if (screenId == ScreenId::Level)
    {
        return new LevelScreen(&m_context);
    }
    if (screenId == ScreenId::Result)
    {
        return new ResultScreen(&m_context);
    }
    return nullptr;
}

void UIManager::requestScreenThunk(void* manager, int screenId)
{
    UIManager* ui = static_cast<UIManager*>(manager);
    if (screenId < 0)
    {
        ui->requestQuit();
    }
    else
    {
        ui->requestScreen(screenId);
    }
}

void UIManager::applyPending()
{
    if (!m_hasPending)
    {
        return;
    }
    Screen* next = makeScreen(m_pendingScreen);
    if (next != nullptr)
    {
        delete m_current;
        m_current = next;
    }
    m_hasPending = false;
}
