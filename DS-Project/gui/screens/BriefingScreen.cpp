#include "./BriefingScreen.h"

#include "../AppContext.h"
#include "../DemoContent.h"
#include "../Theme.h"
#include "../UIManager.h"

BriefingScreen::BriefingScreen(AppContext* context)
    : m_context(context)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u size = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / size.x,
        static_cast<float>(Theme::WindowHeight) / size.y);
    const MissionInfo* mission = DemoContent::missionAt(context->selectedMission);
    m_panel.setSize(sf::Vector2f(880.f, 400.f));
    m_panel.setPosition(200.f, 145.f);
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::ButtonOutline);
    m_panel.setOutlineThickness(2.f);

    m_title.setFont(context->assets->font());
    m_title.setString(std::string(mission->id) + "  |  " + mission->title);
    m_title.setCharacterSize(34);
    m_title.setFillColor(Theme::Accent);
    m_title.setOutlineColor(sf::Color(0, 0, 0, 190));
    m_title.setOutlineThickness(2.f);
    m_title.setPosition(245.f, 190.f);
    m_algorithm.setFont(context->assets->font());
    m_algorithm.setString(std::string("ALGORITHM: ") + mission->algorithm + "    MISSION: " + mission->kind);
    m_algorithm.setCharacterSize(20);
    m_algorithm.setFillColor(Theme::Accent);
    m_algorithm.setPosition(245.f, 262.f);
    m_objective.setFont(context->assets->font());
    m_objective.setString(mission->objective);
    m_objective.setCharacterSize(20);
    m_objective.setFillColor(Theme::Text);
    m_objective.setPosition(245.f, 320.f);
    m_objective.setLineSpacing(1.35f);
    m_demoNotice.setFont(context->assets->font());
    m_demoNotice.setString("DEMO MODE  |  The game-session backend is not connected.");
    m_demoNotice.setCharacterSize(16);
    m_demoNotice.setFillColor(Theme::Current);
    m_demoNotice.setPosition(245.f, 460.f);

    m_start.init(context->assets->font(), "ENTER MISSION", sf::Vector2f(760.f, 575.f),
        sf::Vector2f(230.f, 50.f), onStart, this);
    m_start.setFrame(&context->assets->buttonFrame());
    m_back.init(context->assets->font(), "BACK TO CAMPAIGN", sf::Vector2f(500.f, 575.f),
        sf::Vector2f(230.f, 50.f), onBack, this);
    m_back.setFrame(&context->assets->buttonFrame());
}

void BriefingScreen::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onBack(this);
        return;
    }
    m_start.handleEvent(event, *m_context->window);
    m_back.handleEvent(event, *m_context->window);
}

void BriefingScreen::update(float dt)
{
    m_start.update(dt);
    m_back.update(dt);
}

void BriefingScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_panel);
    window.draw(m_title);
    window.draw(m_algorithm);
    window.draw(m_objective);
    window.draw(m_demoNotice);
    m_start.draw(window);
    m_back.draw(window);
}

void BriefingScreen::onStart(void* context)
{
    BriefingScreen* screen = static_cast<BriefingScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Level);
}

void BriefingScreen::onBack(void* context)
{
    BriefingScreen* screen = static_cast<BriefingScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Campaign);
}
