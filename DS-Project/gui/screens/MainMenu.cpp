#include "./MainMenu.h"

#include "../AppContext.h"
#include "../Theme.h"
#include "../UIManager.h"

MainMenu::MainMenu(AppContext* context)
    : m_context(context), m_showInstructions(false)
{
    m_background.setTexture(context->assets->menuBackground());
    sf::Vector2u size = context->assets->menuBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / size.x,
        static_cast<float>(Theme::WindowHeight) / size.y);

    m_title.setFont(context->assets->font());
    m_title.setString("VAULT HEIST");
    m_title.setCharacterSize(Theme::TitleSize);
    m_title.setFillColor(Theme::Accent);
    m_title.setOutlineColor(sf::Color(0, 0, 0, 210));
    m_title.setOutlineThickness(3.f);
    m_title.setOrigin(m_title.getLocalBounds().left + m_title.getLocalBounds().width / 2.f,
        m_title.getLocalBounds().top + m_title.getLocalBounds().height / 2.f);
    m_title.setPosition(Theme::WindowWidth / 2.f, 92.f);
    m_subtitle.setFont(context->assets->font());
    m_subtitle.setString("THE ESCAPE NETWORK");
    m_subtitle.setCharacterSize(24);
    m_subtitle.setFillColor(Theme::Text);
    m_subtitle.setOutlineColor(sf::Color(0, 0, 0, 200));
    m_subtitle.setOutlineThickness(2.f);
    m_subtitle.setOrigin(m_subtitle.getLocalBounds().left + m_subtitle.getLocalBounds().width / 2.f,
        m_subtitle.getLocalBounds().top + m_subtitle.getLocalBounds().height / 2.f);
    m_subtitle.setPosition(Theme::WindowWidth / 2.f, 151.f);
    m_instructions.setFont(context->assets->font());
    m_instructions.setString("Run executes the algorithm. Step advances one state.\n"
        "Restart resets the mission. Select vertices or edges as prompted.\n"
        "On Mission 1.2, press D to switch between BFS and DFS.\n"
        "Press ESC to back out of the current screen.");
    m_instructions.setCharacterSize(18);
    m_instructions.setFillColor(Theme::Text);
    m_instructions.setPosition(266.f, 555.f);

    m_start.init(context->assets->font(), "START CAMPAIGN", sf::Vector2f(640.f, 338.f),
        sf::Vector2f(320.f, 54.f), onStart, this);
    m_start.setFrame(&context->assets->buttonFrame());
    m_instructionsButton.init(context->assets->font(), "INSTRUCTIONS", sf::Vector2f(640.f, 408.f),
        sf::Vector2f(320.f, 54.f), onInstructions, this);
    m_instructionsButton.setFrame(&context->assets->buttonFrame());
    m_exit.init(context->assets->font(), "EXIT", sf::Vector2f(640.f, 478.f),
        sf::Vector2f(320.f, 54.f), onExit, this);
    m_exit.setFrame(&context->assets->buttonFrame());
}

void MainMenu::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape && m_showInstructions)
    {
        m_showInstructions = false;
        return;
    }
    m_start.handleEvent(event, *m_context->window);
    m_instructionsButton.handleEvent(event, *m_context->window);
    m_exit.handleEvent(event, *m_context->window);
}

void MainMenu::update(float dt)
{
    m_start.update(dt);
    m_instructionsButton.update(dt);
    m_exit.update(dt);
}

void MainMenu::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_title);
    window.draw(m_subtitle);
    m_start.draw(window);
    m_instructionsButton.draw(window);
    m_exit.draw(window);
    if (m_showInstructions)
    {
        sf::RectangleShape panel(sf::Vector2f(760.f, 128.f));
        panel.setPosition(260.f, 540.f);
        panel.setFillColor(Theme::Panel);
        panel.setOutlineColor(Theme::PanelLine);
        panel.setOutlineThickness(2.f);
        window.draw(panel);
        window.draw(m_instructions);
    }
}

void MainMenu::onStart(void* context)
{
    MainMenu* menu = static_cast<MainMenu*>(context);
    menu->m_context->requestScreen(menu->m_context->uiManager, ScreenId::Campaign);
}

void MainMenu::onInstructions(void* context)
{
    MainMenu* menu = static_cast<MainMenu*>(context);
    menu->m_showInstructions = !menu->m_showInstructions;
}

void MainMenu::onExit(void* context)
{
    MainMenu* menu = static_cast<MainMenu*>(context);
    menu->m_context->requestScreen(menu->m_context->uiManager, -1);
}
