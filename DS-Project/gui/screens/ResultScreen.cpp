#include "./ResultScreen.h"

#include "../AppContext.h"
#include "../DemoContent.h"
#include "../Theme.h"
#include "../UIManager.h"

ResultScreen::ResultScreen(AppContext* context)
    : m_context(context)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u size = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / size.x,
        static_cast<float>(Theme::WindowHeight) / size.y);
    const MissionInfo* mission = DemoContent::missionAt(context->selectedMission);
    m_panel.setSize(sf::Vector2f(900.f, 420.f));
    m_panel.setPosition(190.f, 125.f);
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::ButtonOutline);
    m_panel.setOutlineThickness(2.f);

    m_title.setFont(context->assets->font());
    m_title.setString(std::string("DEMO RESULT  |  ") + mission->id + " " + mission->title);
    m_title.setCharacterSize(31);
    m_title.setFillColor(Theme::Accent);
    m_title.setOutlineColor(sf::Color(0, 0, 0, 190));
    m_title.setOutlineThickness(2.f);
    m_title.setPosition(245.f, 165.f);
    m_outcome.setFont(context->assets->font());
    m_outcome.setString("Sample outcome: SUCCESS (illustrative demo value only)\n"
        "A real success/failure result requires GameSession validation.");
    m_outcome.setCharacterSize(20);
    m_outcome.setFillColor(Theme::Current);
    m_outcome.setPosition(245.f, 235.f);
    m_stars.setFont(context->assets->font());
    m_stars.setString("Sample stars: 2 / 3  |  illustrative value, not a score");
    m_stars.setCharacterSize(20);
    m_stars.setFillColor(Theme::Text);
    m_stars.setPosition(245.f, 315.f);
    m_reference.setFont(context->assets->font());
    m_reference.setString("Reference answer: demo fixture (not a computed answer).\n"
        "Explanation: provided by the game layer after validation.\n"
        "This sample result is not algorithm evidence.");
    m_reference.setCharacterSize(18);
    m_reference.setFillColor(Theme::Muted);
    m_reference.setPosition(245.f, 370.f);

    m_retry.init(context->assets->font(), "REPLAY DEMO", sf::Vector2f(560.f, 585.f),
        sf::Vector2f(220.f, 50.f), onRetry, this);
    m_retry.setFrame(&context->assets->buttonFrame());
    m_campaign.init(context->assets->font(), "CAMPAIGN", sf::Vector2f(820.f, 585.f),
        sf::Vector2f(220.f, 50.f), onCampaign, this);
    m_campaign.setFrame(&context->assets->buttonFrame());
}

void ResultScreen::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onRetry(this);
        return;
    }
    m_retry.handleEvent(event, *m_context->window);
    m_campaign.handleEvent(event, *m_context->window);
}

void ResultScreen::update(float dt)
{
    m_retry.update(dt);
    m_campaign.update(dt);
}

void ResultScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_panel);
    window.draw(m_title);
    window.draw(m_outcome);
    window.draw(m_stars);
    window.draw(m_reference);
    m_retry.draw(window);
    m_campaign.draw(window);
}

void ResultScreen::onRetry(void* context)
{
    ResultScreen* screen = static_cast<ResultScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Level);
}

void ResultScreen::onCampaign(void* context)
{
    ResultScreen* screen = static_cast<ResultScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Campaign);
}
