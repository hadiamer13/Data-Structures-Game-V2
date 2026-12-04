#pragma once

#include <SFML/Graphics.hpp>

namespace Theme
{
    inline const unsigned WindowWidth = 1280;
    inline const unsigned WindowHeight = 720;
    inline const unsigned FrameLimit = 60;
    inline const char* const FontPath = "assets/fonts/vault.ttf";
    inline const char* const MenuBackgroundPath = "assets/images/menu_bg.png";
    inline const char* const CampaignBackgroundPath = "assets/images/campaign_bg.png";
    inline const char* const BannerPath = "assets/images/ui/banner.png";
    inline const char* const SkullPath = "assets/images/ui/ui_skull_01.png";
    inline const char* const RingPath = "assets/images/ui/ui_ring_01.png";
    inline const char* const ButtonFramePath = "assets/images/ui/ui_title_06.png";
    inline const char* const DividerPath = "assets/images/ui/ui_divider_04.png";
    inline const char* const DividerAltPath = "assets/images/ui/ui_divider_08.png";
    inline const char* const CornerPath = "assets/images/ui/ui_corner_03.png";
    inline const char* const HighlightPath = "assets/images/ui/ui_corner_07.png";
    inline const char* const SmallCornerPath = "assets/images/ui/ui_small_08.png";
    inline const int FrameBorder = 12;
    inline const unsigned TitleSize = 48;

    inline const sf::Color Background(15, 10, 14);
    inline const sf::Color Panel(14, 8, 12, 238);
    inline const sf::Color PanelLine(190, 40, 50);
    inline const sf::Color Text(235, 225, 218);
    inline const sf::Color Muted(170, 158, 153);
    inline const sf::Color Accent(220, 50, 55);
    inline const sf::Color ButtonIdle(28, 12, 16, 220);
    inline const sf::Color ButtonHover(110, 20, 30, 235);
    inline const sf::Color ButtonPressed(60, 10, 16, 245);
    inline const sf::Color ButtonOutline(190, 40, 50);
    inline const sf::Color Gold(255, 205, 80);
    inline const sf::Color BannerNormal(170, 55, 60, 215);
    inline const sf::Color BannerSelected(255, 70, 70);
    inline const sf::Color BannerLocked(105, 100, 108, 190);
    inline const sf::Color BannerHover(255, 120, 105);
    inline const sf::Color TextColor(235, 225, 220);
    inline const sf::Color TitleColor(220, 50, 55);
    inline const sf::Color NodeGlow(255, 90, 80);
    inline const sf::Color NodeLockedLine(120, 110, 115);
    inline const sf::Color StarOn(255, 205, 80);
    inline const sf::Color StarOff(90, 70, 75);
    inline const float Pi = 3.14159265f;
    inline const sf::Color Neutral(115, 120, 126);
    inline const sf::Color Current(239, 184, 64);
    inline const sf::Color Frontier(68, 142, 205);
    inline const sf::Color Visited(69, 144, 133);
    inline const sf::Color Accepted(68, 175, 104);
    inline const sf::Color Rejected(215, 65, 68);
}
