#include "./BriefingScreen.h"

#include "../AppContext.h"
#include "../MissionCatalog.h"
#include "../Theme.h"
#include "../UIManager.h"

namespace
{
    std::string wrapText(const sf::Font& font, unsigned size, const std::string& source, float width)
    {
        sf::Text measure;
        measure.setFont(font);
        measure.setCharacterSize(size);
        std::string result;
        std::string line;
        std::string word;
        for (std::size_t i = 0; i <= source.size(); ++i)
        {
            char current = i < source.size() ? source[i] : ' ';
            if (current != ' ' && current != '\n' && current != '\t')
            {
                word += current;
                continue;
            }
            if (word.empty())
            {
                continue;
            }
            std::string candidate = line.empty() ? word : line + " " + word;
            measure.setString(candidate);
            if (!line.empty() && measure.getLocalBounds().width > width)
            {
                result += line + "\n";
                line = word;
            }
            else
            {
                line = candidate;
            }
            word.clear();
        }
        result += line;
        return result;
    }
}

BriefingScreen::BriefingScreen(AppContext* context)
    : m_context(context)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u size = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / size.x,
        static_cast<float>(Theme::WindowHeight) / size.y);
    const MissionInfo* mission = MissionCatalog::missionAt(context->selectedMission);
    const LevelData* level = context->levels == nullptr ? nullptr :
        context->levels->levelAt(context->selectedMission);
    std::string levelId = level == nullptr ? mission->id : level->id;
    std::string levelTitle = level == nullptr ? mission->title : level->title;
    m_panel.setSize(sf::Vector2f(880.f, 400.f));
    m_panel.setPosition(200.f, 145.f);
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::ButtonOutline);
    m_panel.setOutlineThickness(2.f);

    m_title.setFont(context->assets->font());
    m_title.setString(levelId + "  |  " + levelTitle);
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
    m_objective.setString(wrapText(context->assets->font(), 20, mission->objective, 790.f));
    m_objective.setCharacterSize(20);
    m_objective.setFillColor(Theme::Text);
    m_objective.setPosition(245.f, 320.f);
    m_objective.setLineSpacing(1.35f);
    m_dataNotice.setFont(context->assets->font());
    m_dataNotice.setString(context->levelLoadError == nullptr || context->levelLoadError->empty()
        ? "CAMPAIGN DATA  |  Loaded from the level files."
        : "CAMPAIGN DATA  |  " + *context->levelLoadError);
    m_dataNotice.setString(wrapText(context->assets->font(), 16,
        m_dataNotice.getString().toAnsiString(), 790.f));
    m_dataNotice.setCharacterSize(16);
    m_dataNotice.setFillColor(Theme::Current);
    m_dataNotice.setPosition(245.f, 460.f);

    m_start.init(context->assets->font(), "ENTER MISSION", sf::Vector2f(760.f, 575.f),
        sf::Vector2f(230.f, 50.f), onStart, this);
    m_start.setFrame(&context->assets->buttonFrame());
    m_back.init(context->assets->font(), "BACK TO CAMPAIGN", sf::Vector2f(500.f, 575.f),
        sf::Vector2f(230.f, 50.f), onBack, this);
    m_back.setFrame(&context->assets->buttonFrame());
    m_howTo.init(context->assets->font(), "HOW TO PLAY", sf::Vector2f(240.f, 575.f),
        sf::Vector2f(230.f, 50.f), onHowToPlay, this);
    m_howTo.setFrame(&context->assets->buttonFrame());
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
    m_howTo.handleEvent(event, *m_context->window);
}

void BriefingScreen::update(float dt)
{
    m_start.update(dt);
    m_back.update(dt);
    m_howTo.update(dt);
}

void BriefingScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_panel);
    window.draw(m_title);
    window.draw(m_algorithm);
    window.draw(m_objective);
    window.draw(m_dataNotice);
    m_start.draw(window);
    m_back.draw(window);
    m_howTo.draw(window);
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

void BriefingScreen::onHowToPlay(void* context)
{
    BriefingScreen* screen = static_cast<BriefingScreen*>(context);
    screen->m_context->howToPlayRequested = true;
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Level);
}