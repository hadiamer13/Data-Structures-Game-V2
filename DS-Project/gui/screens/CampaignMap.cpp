#include "./CampaignMap.h"

#include <cmath>
#include <string>

#include "../AppContext.h"
#include "../MissionCatalog.h"
#include "../Theme.h"
#include "../UIManager.h"

namespace
{
    const char* const ActNames[5] =
    {
        "Representation and Traversal",
        "Shortest Paths",
        "Minimum Spanning Trees",
        "Ordering and Assignment",
        "Critical Points and Flow"
    };

    float minValue(float a, float b)
    {
        return a < b ? a : b;
    }

    float maxValue(float a, float b)
    {
        return a > b ? a : b;
    }

    void centerText(sf::Text& text)
    {
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f,
            bounds.top + bounds.height / 2.f);
    }

    void placeCorner(sf::Sprite& sprite, const sf::Texture& texture,
        float x, float y, float size, bool flipX, bool flipY)
    {
        sf::Vector2u textureSize = texture.getSize();
        if (textureSize.x == 0 || textureSize.y == 0)
        {
            return;
        }
        float longest = static_cast<float>(textureSize.x > textureSize.y ?
            textureSize.x : textureSize.y);
        float scale = size / longest;
        sprite.setTexture(texture);
        sprite.setOrigin(flipX ? static_cast<float>(textureSize.x) : 0.f,
            flipY ? static_cast<float>(textureSize.y) : 0.f);
        sprite.setScale(flipX ? -scale : scale, flipY ? -scale : scale);
        sprite.setPosition(x, y);
    }
}

CampaignMap::CampaignMap(AppContext* context)
    : m_context(context), m_font(&context->assets->font()),
      m_act(0), m_selected(0), m_tabHover(-1)
{
    const float width = static_cast<float>(Theme::WindowWidth);
    const float height = static_cast<float>(Theme::WindowHeight);
    const sf::Font& font = *m_font;

    const sf::Texture& background = context->assets->campaignBackground();
    m_background.setTexture(background);
    m_background.setScale(width / static_cast<float>(background.getSize().x),
        height / static_cast<float>(background.getSize().y));
    m_dim.setSize(sf::Vector2f(width, height));
    m_dim.setFillColor(sf::Color(0, 0, 0, 110));

    const sf::Texture& corner = context->assets->corner();
    placeCorner(m_corners[0], corner, 12.f, 12.f, 70.f, false, false);
    placeCorner(m_corners[1], corner, width - 12.f, 12.f, 70.f, true, false);
    placeCorner(m_corners[2], corner, 12.f, height - 12.f, 70.f, false, true);
    placeCorner(m_corners[3], corner, width - 12.f, height - 12.f, 70.f, true, true);
    for (int i = 0; i < 4; ++i)
    {
        m_corners[i].setColor(Theme::ButtonOutline);
    }

    const float tabY = 34.f;
    for (int act = 0; act < ActCount; ++act)
    {
        m_tabs[act].setFont(font);
        m_tabs[act].setString("ACT " + std::to_string(act + 1));
        m_tabs[act].setCharacterSize(27);
        m_tabs[act].setFillColor(Theme::Text);
        m_tabs[act].setOutlineColor(sf::Color(0, 0, 0, 200));
        m_tabs[act].setOutlineThickness(2.f);
        centerText(m_tabs[act]);
        float x = 320.f + static_cast<float>(act) * 160.f;
        m_tabs[act].setPosition(x, tabY);
        m_tabBounds[act] = sf::FloatRect(x - 68.f, tabY - 22.f, 136.f, 44.f);
    }

    const sf::Texture& highlight = context->assets->highlight();
    sf::Vector2u highlightSize = highlight.getSize();
    m_tabHighlight.setTexture(highlight);
    m_tabHighlight.setOrigin(highlightSize.x / 2.f, 0.f);
    m_tabHighlight.setScale(120.f / static_cast<float>(highlightSize.x),
        120.f / static_cast<float>(highlightSize.x));
    m_tabHighlight.setColor(Theme::Accent);

    buildArrow(m_arrows[0], true, 225.f, tabY);
    buildArrow(m_arrows[1], false, 1090.f, tabY);
    m_arrowBounds[0] = sf::FloatRect(195.f, 8.f, 60.f, 52.f);
    m_arrowBounds[1] = sf::FloatRect(1060.f, 8.f, 60.f, 52.f);
    m_arrowAmount[0] = 0.f;
    m_arrowAmount[1] = 0.f;
    m_arrowHovered[0] = false;
    m_arrowHovered[1] = false;

    m_actName.setFont(font);
    m_actName.setCharacterSize(21);
    m_actName.setFillColor(Theme::Accent);
    m_actName.setOutlineColor(sf::Color(0, 0, 0, 200));
    m_actName.setOutlineThickness(2.f);
    m_actName.setString(ActNames[0]);
    centerText(m_actName);
    m_actName.setPosition(width / 2.f, 78.f);

    const sf::Texture& divider = context->assets->divider();
    sf::Vector2u dividerSize = divider.getSize();
    m_divider.setTexture(divider);
    m_divider.setOrigin(dividerSize.x / 2.f, dividerSize.y / 2.f);
    float dividerScale = 400.f / static_cast<float>(dividerSize.x);
    m_divider.setScale(dividerScale, dividerScale);
    m_divider.setPosition(width / 2.f, 108.f);
    m_divider.setColor(Theme::Accent);

    for (int slot = 0; slot < MissionsPerAct; ++slot)
    {
        m_bannerContexts[slot].owner = this;
        m_bannerContexts[slot].missionSlot = slot;
        m_banners[slot].setCallback(&CampaignMap::onBannerClick,
            &m_bannerContexts[slot]);
        m_banners[slot].init(slot == 0 ? "1" : "2", font,
            context->assets->banner(), context->assets->skull(),
            sf::Vector2f(slot == 0 ? 455.f : 825.f, 280.f), 310.f, false);
    }

    m_infoPanel.setPosition(100.f, 453.f);
    m_infoPanel.setSize(sf::Vector2f(1080.f, 248.f));
    m_infoPanel.setFillColor(Theme::Panel);
    m_infoPanel.setOutlineColor(Theme::ButtonOutline);
    m_infoPanel.setOutlineThickness(3.f);

    styleText(m_missionTitle, 34, Theme::Accent, 130.f, 467.f);
    styleText(m_status, 18, Theme::Accent, 130.f, 510.f);
    styleText(m_concept, 20, Theme::Text, 130.f, 545.f);
    styleText(m_objective, 17, Theme::Text, 130.f, 583.f);
    styleText(m_bestLabel, 18, Theme::Accent, 900.f, 510.f);
    buildStars(994.f, 522.f);

    m_start.init(font, "Start", sf::Vector2f(1035.f, 661.f),
        sf::Vector2f(220.f, 56.f), onStartClick, this);
    m_start.setFrame(&context->assets->buttonFrame());
    m_debug.init(font, context->debugUnlockAll ? "DEBUG UNLOCKS: ON" : "DEBUG UNLOCKS: OFF",
        sf::Vector2f(775.f, 661.f),
        sf::Vector2f(250.f, 56.f), onDebugClick, this);
    m_debug.setFrame(&context->assets->buttonFrame());
    m_back.init(font, "Back", sf::Vector2f(108.f, tabY),
        sf::Vector2f(150.f, 42.f), onBackClick, this);
    m_back.setFrame(&context->assets->buttonFrame());

    setAct(0);
}

void CampaignMap::styleText(sf::Text& text, unsigned size,
    const sf::Color& color, float x, float y)
{
    text.setFont(*m_font);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setOutlineColor(sf::Color(0, 0, 0, 200));
    text.setOutlineThickness(2.f);
    text.setPosition(x, y);
}

void CampaignMap::buildArrow(sf::ConvexShape& shape, bool left, float x, float y)
{
    float direction = left ? -1.f : 1.f;
    shape.setPointCount(3);
    shape.setPoint(0, sf::Vector2f(direction * 14.f, 0.f));
    shape.setPoint(1, sf::Vector2f(-direction * 10.f, -16.f));
    shape.setPoint(2, sf::Vector2f(-direction * 10.f, 16.f));
    shape.setPosition(x, y);
    shape.setFillColor(Theme::ButtonOutline);
    shape.setOutlineColor(sf::Color(0, 0, 0, 200));
    shape.setOutlineThickness(2.f);
}

void CampaignMap::buildStars(float x, float y)
{
    const float outer = 14.f;
    const float inner = outer * 0.45f;
    for (int star = 0; star < 3; ++star)
    {
        m_stars[star].setPointCount(10);
        for (int point = 0; point < 10; ++point)
        {
            float radius = point % 2 == 0 ? outer : inner;
            float angle = -3.14159265f / 2.f + point * (3.14159265f / 5.f);
            m_stars[star].setPoint(point, sf::Vector2f(
                radius * std::cos(angle), radius * std::sin(angle)));
        }
        m_stars[star].setPosition(x + star * 36.f, y);
        m_stars[star].setFillColor(sf::Color(0, 0, 0, 0));
        m_stars[star].setOutlineColor(Theme::Muted);
        m_stars[star].setOutlineThickness(1.5f);
    }
}

void CampaignMap::setAct(int act)
{
    if (act < 0)
    {
        act = 0;
    }
    if (act >= ActCount)
    {
        act = ActCount - 1;
    }
    m_act = act;
    m_actName.setString(ActNames[act]);
    centerText(m_actName);
    m_tabHighlight.setPosition(m_tabs[act].getPosition().x,
        m_tabs[act].getPosition().y + 25.f);
    for (int slot = 0; slot < MissionsPerAct; ++slot)
    {
        int missionIndex = m_act * MissionsPerAct + slot;
        bool unlocked = m_context->debugUnlockAll ||
            (m_context->levels != nullptr && m_context->levels->isUnlocked(missionIndex));
        m_banners[slot].setState(m_context->completedStars[missionIndex], unlocked);
    }
    setSelected(0);
}

void CampaignMap::setSelected(int slot)
{
    if (slot < 0)
    {
        slot = 0;
    }
    if (slot >= MissionsPerAct)
    {
        slot = MissionsPerAct - 1;
    }
    m_selected = slot;
    for (int i = 0; i < MissionsPerAct; ++i)
    {
        m_banners[i].setSelected(i == slot);
    }
    refreshInfo();
}

void CampaignMap::refreshInfo()
{
    int missionIndex = m_act * MissionsPerAct + m_selected;
    const MissionInfo* mission = MissionCatalog::missionAt(missionIndex);
    if (mission == nullptr)
    {
        return;
    }

    const LevelData* level = m_context->levels == nullptr ? nullptr :
        m_context->levels->levelAt(missionIndex);
    const char* missionId = level == nullptr ? mission->id : level->id.c_str();
    const char* missionTitle = level == nullptr ? mission->title : level->title.c_str();
    m_missionTitle.setString(std::string(missionId) + "  " + missionTitle);
    int stars = m_context->completedStars[missionIndex];
    if (m_context->levels != nullptr && m_context->levels->isCompleted(missionIndex))
    {
        m_status.setString("CLEARED");
    }
    else if (!m_context->debugUnlockAll &&
        (m_context->levels == nullptr || !m_context->levels->isUnlocked(missionIndex)))
    {
        m_status.setString("LOCKED");
    }
    else
    {
        m_status.setString("OPEN");
    }
    m_concept.setString(std::string(mission->algorithm) + "  |  " + mission->kind);
    m_objective.setString(mission->objective);
    m_bestLabel.setString("BEST");
    for (int i = 0; i < 3; ++i)
    {
        bool earned = i < stars;
        m_stars[i].setFillColor(earned ? Theme::Gold : sf::Color(0, 0, 0, 0));
        m_stars[i].setOutlineColor(earned ? Theme::Gold : Theme::Muted);
    }
}

void CampaignMap::onBannerClick(void* context)
{
    CampaignBannerContext* banner = static_cast<CampaignBannerContext*>(context);
    banner->owner->onBannerClicked(banner->missionSlot);
}

void CampaignMap::onBackClick(void* context)
{
    static_cast<CampaignMap*>(context)->onBack();
}

void CampaignMap::onStartClick(void* context)
{
    static_cast<CampaignMap*>(context)->onStart();
}

void CampaignMap::onDebugClick(void* context)
{
    static_cast<CampaignMap*>(context)->onDebugToggle();
}

void CampaignMap::onBannerClicked(int slot)
{
    if (slot == m_selected)
    {
        onStart();
    }
    else
    {
        setSelected(slot);
    }
}

void CampaignMap::onBack()
{
    m_context->requestScreen(m_context->uiManager, ScreenId::MainMenu);
}

void CampaignMap::onStart()
{
    int missionIndex = m_act * MissionsPerAct + m_selected;
    if (MissionCatalog::missionAt(missionIndex) == nullptr || m_context->levels == nullptr ||
        (!m_context->debugUnlockAll && !m_context->levels->isUnlocked(missionIndex)) ||
        m_context->levels->levelAt(missionIndex) == nullptr)
    {
        return;
    }
    m_context->selectedMission = missionIndex;
    m_context->requestScreen(m_context->uiManager, ScreenId::Briefing);
}

void CampaignMap::onDebugToggle()
{
    m_context->debugUnlockAll = !m_context->debugUnlockAll;
    m_debug.setLabel(m_context->debugUnlockAll ? "DEBUG UNLOCKS: ON" : "DEBUG UNLOCKS: OFF");
    for (int slot = 0; slot < MissionsPerAct; ++slot)
    {
        int missionIndex = m_act * MissionsPerAct + slot;
        bool unlocked = m_context->debugUnlockAll ||
            (m_context->levels != nullptr && m_context->levels->isUnlocked(missionIndex));
        m_banners[slot].setState(m_context->completedStars[missionIndex], unlocked);
    }
    refreshInfo();
}

void CampaignMap::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            onBack();
            return;
        }
        if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::Q)
        {
            setAct(m_act - 1);
        }
        else if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::E)
        {
            setAct(m_act + 1);
        }
        else if (event.key.code == sf::Keyboard::Up)
        {
            setSelected(m_selected - 1);
        }
        else if (event.key.code == sf::Keyboard::Down)
        {
            setSelected(m_selected + 1);
        }
        else if (event.key.code == sf::Keyboard::Return)
        {
            onStart();
        }
    }

    if (event.type == sf::Event::MouseMoved)
    {
        float x = static_cast<float>(event.mouseMove.x);
        float y = static_cast<float>(event.mouseMove.y);
        m_tabHover = -1;
        for (int i = 0; i < ActCount; ++i)
        {
            if (m_tabBounds[i].contains(x, y))
            {
                m_tabHover = i;
            }
        }
        m_arrowHovered[0] = m_arrowBounds[0].contains(x, y);
        m_arrowHovered[1] = m_arrowBounds[1].contains(x, y);
    }

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left)
    {
        float x = static_cast<float>(event.mouseButton.x);
        float y = static_cast<float>(event.mouseButton.y);
        if (m_arrowBounds[0].contains(x, y))
        {
            setAct(m_act - 1);
        }
        else if (m_arrowBounds[1].contains(x, y))
        {
            setAct(m_act + 1);
        }
        else
        {
            for (int i = 0; i < ActCount; ++i)
            {
                if (m_tabBounds[i].contains(x, y))
                {
                    setAct(i);
                    break;
                }
            }
        }
    }

    for (int i = 0; i < MissionsPerAct; ++i)
    {
        m_banners[i].handleEvent(event);
    }
    m_start.handleEvent(event, *m_context->window);
    m_back.handleEvent(event, *m_context->window);
    m_debug.handleEvent(event, *m_context->window);
}

void CampaignMap::update(float dt)
{
    for (int i = 0; i < MissionsPerAct; ++i)
    {
        m_banners[i].update(dt);
    }
    m_start.update(dt);
    m_debug.update(dt);
    m_back.update(dt);

    for (int act = 0; act < ActCount; ++act)
    {
        m_tabs[act].setFillColor(act == m_act ? Theme::Accent :
            (act == m_tabHover ? Theme::BannerHover : Theme::Text));
    }

    for (int arrow = 0; arrow < 2; ++arrow)
    {
        float target = m_arrowHovered[arrow] ? 1.f : 0.f;
        float step = 8.f * dt;
        m_arrowAmount[arrow] = target > m_arrowAmount[arrow]
            ? minValue(target, m_arrowAmount[arrow] + step)
            : maxValue(target, m_arrowAmount[arrow] - step);
        bool atEnd = (arrow == 0 && m_act == 0) ||
            (arrow == 1 && m_act == ActCount - 1);
        float scale = (atEnd ? 0.7f : 1.f) + 0.25f * m_arrowAmount[arrow];
        m_arrows[arrow].setScale(scale, scale);
        m_arrows[arrow].setFillColor(atEnd ? Theme::Muted :
            (m_arrowAmount[arrow] > 0.5f ? Theme::Accent : Theme::ButtonOutline));
        m_arrows[arrow].setOutlineColor(atEnd ? sf::Color::Transparent :
            sf::Color(0, 0, 0, 200));
    }
}

void CampaignMap::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_dim);
    for (int i = 0; i < 4; ++i)
    {
        window.draw(m_corners[i]);
    }

    m_back.draw(window);
    for (int act = 0; act < ActCount; ++act)
    {
        window.draw(m_tabs[act]);
    }
    window.draw(m_tabHighlight);
    window.draw(m_arrows[0]);
    window.draw(m_arrows[1]);
    window.draw(m_actName);
    window.draw(m_divider);

    for (int slot = 0; slot < MissionsPerAct; ++slot)
    {
        if (slot != m_selected)
        {
            m_banners[slot].draw(window);
        }
    }
    m_banners[m_selected].draw(window);

    window.draw(m_infoPanel);
    window.draw(m_missionTitle);
    window.draw(m_status);
    window.draw(m_concept);
    window.draw(m_objective);
    window.draw(m_bestLabel);
    for (int star = 0; star < 3; ++star)
    {
        window.draw(m_stars[star]);
    }
    m_start.draw(window);
    m_debug.draw(window);
}
