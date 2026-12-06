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
    m_instructions.setString(
        "GOAL: Reach the Airfield by clearing the ten missions in order.\n"
        "Play by clicking. Each mission says where to click and where not to click.\n"
        "Blue = click next. Gold = being handled now. Green = accepted or marked.\n"
        "Teal = visited or settled. Red = rejected. Grey = not used yet.\n"
        "Step moves the algorithm one state. Use it only if you get stuck.\n"
        "Run plays the whole algorithm. Restart resets the level. Esc goes back.\n"
        "Hint names the choices that are legal now. Using a hint caps stars at 2.\n"
        "H reopens the tutorial in a level. D switches BFS and DFS in mission 1.2.\n"
        "STARS, ROUTE (2.1, 2.2): 3 = best cost, no mistakes. 2 = cost within\n"
        "1.25x best, at most 1 mistake. 1 = valid finish within the heat budget.\n"
        "STARS, CHOICE (1.2, 3.x, 4.x, 5.x): 3 = no mistakes. 2 = 1 mistake.\n"
        "1 = correct finish with 2 or more mistakes. Step or Run in 5.1 or 5.2 caps at 1.\n"
        "A failed run gets 0 stars.\n"
        "HEAT: route heat is the total travel cost used. Each wrong choice adds a penalty."
    );
    m_instructions.setCharacterSize(22);
    m_instructions.setFillColor(Theme::Text);
    m_instructions.setLineSpacing(1.1f);
    m_instructions.setPosition(100.f, 215.f);

    m_start.init(context->assets->font(), "START CAMPAIGN", sf::Vector2f(640.f, 338.f),
        sf::Vector2f(320.f, 54.f), onStart, this);
    m_start.setFrame(&context->assets->buttonFrame());
    m_instructionsButton.init(context->assets->font(), "INSTRUCTIONS", sf::Vector2f(640.f, 408.f),
        sf::Vector2f(320.f, 54.f), onInstructions, this);
    m_instructionsButton.setFrame(&context->assets->buttonFrame());
    m_exit.init(context->assets->font(), "EXIT", sf::Vector2f(640.f, 478.f),
        sf::Vector2f(320.f, 54.f), onExit, this);
    m_exit.setFrame(&context->assets->buttonFrame());
    m_closeInstructions.init(context->assets->font(), "PRESS ESC TO RETURN",
        sf::Vector2f(640.f, 640.f), sf::Vector2f(340.f, 40.f), onInstructions, this);
    m_closeInstructions.setFrame(&context->assets->buttonFrame());
}

void MainMenu::handleEvent(const sf::Event& event)
{
    if (m_showInstructions)
    {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            m_showInstructions = false;
            return;
        }
        m_closeInstructions.handleEvent(event, *m_context->window);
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
    m_closeInstructions.update(dt);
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
        sf::RectangleShape panel(sf::Vector2f(1140.f, 480.f));
        panel.setPosition(70.f, 190.f);
        panel.setFillColor(Theme::Panel);
        panel.setOutlineColor(Theme::PanelLine);
        panel.setOutlineThickness(2.f);
        window.draw(panel);
        window.draw(m_instructions);
        m_closeInstructions.draw(window);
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