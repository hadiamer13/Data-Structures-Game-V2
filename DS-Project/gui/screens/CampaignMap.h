#pragma once

#include "./Screen.h"

#include "../widgets/Button.h"
#include "../widgets/LevelBanner.h"

struct CampaignBannerContext
{
    class CampaignMap* owner;
    int missionSlot;
};

class CampaignMap : public Screen
{
public:
    explicit CampaignMap(AppContext* context);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    static const int ActCount = 5;
    static const int MissionsPerAct = 2;

    static void onBannerClick(void* context);
    static void onBackClick(void* context);
    static void onStartClick(void* context);
    static void onDebugClick(void* context);

    void setAct(int act);
    void setSelected(int slot);
    void onBannerClicked(int slot);
    void onBack();
    void onStart();
    void onDebugToggle();
    void refreshInfo();
    void buildArrow(sf::ConvexShape& shape, bool left, float x, float y);
    void buildStars(float x, float y);
    void styleText(sf::Text& text, unsigned size, const sf::Color& color,
        float x, float y);

    AppContext* m_context;
    const sf::Font* m_font;
    int m_act;
    int m_selected;
    int m_tabHover;
    float m_arrowAmount[2];
    bool m_arrowHovered[2];

    sf::Sprite m_background;
    sf::RectangleShape m_dim;
    sf::Sprite m_corners[4];
    sf::Sprite m_divider;
    sf::Text m_tabs[ActCount];
    sf::FloatRect m_tabBounds[ActCount];
    sf::Sprite m_tabHighlight;
    sf::Text m_actName;
    sf::ConvexShape m_arrows[2];
    sf::FloatRect m_arrowBounds[2];

    LevelBanner m_banners[MissionsPerAct];
    CampaignBannerContext m_bannerContexts[MissionsPerAct];

    sf::RectangleShape m_infoPanel;
    sf::Text m_missionTitle;
    sf::Text m_status;
    sf::Text m_concept;
    sf::Text m_objective;
    sf::Text m_bestLabel;
    sf::ConvexShape m_stars[3];
    Button m_start;
    Button m_debug;
    Button m_back;
};
