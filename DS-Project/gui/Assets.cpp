#include "./Assets.h"

#include <cstdio>
#include <fstream>
#include <string>

#include "./Theme.h"

namespace
{
    std::string resolveAssetPath(const char* path)
    {
        const char* prefixes[3] = {"", "DS-Project/", "../../../"};
        for (int i = 0; i < 3; ++i)
        {
            std::string candidate = std::string(prefixes[i]) + path;
            std::ifstream file(candidate.c_str(), std::ios::binary);
            if (file.good())
            {
                return candidate;
            }
        }
        return path;
    }

    bool loadTexture(sf::Texture* texture, const char* path)
    {
        std::string resolvedPath = resolveAssetPath(path);
        if (!texture->loadFromFile(resolvedPath))
        {
            std::fprintf(stderr, "Unable to load texture: %s\n", resolvedPath.c_str());
            return false;
        }
        texture->setSmooth(true);
        return true;
    }

    bool loadFont(sf::Font* font, const char* path)
    {
        std::string resolvedPath = resolveAssetPath(path);
        if (!font->loadFromFile(resolvedPath))
        {
            std::fprintf(stderr, "Unable to load font: %s\n", resolvedPath.c_str());
            return false;
        }
        return true;
    }
}

bool Assets::loadAll()
{
    bool ok = true;
    if (!loadFont(&m_font, Theme::FontPath))
    {
        ok = false;
    }
    ok = loadTexture(&m_menuBackground, Theme::MenuBackgroundPath) && ok;
    ok = loadTexture(&m_campaignBackground, Theme::CampaignBackgroundPath) && ok;
    ok = loadTexture(&m_banner, Theme::BannerPath) && ok;
    loadTexture(&m_skull, Theme::SkullPath);
    loadTexture(&m_ring, Theme::RingPath);
    loadTexture(&m_buttonFrame, Theme::ButtonFramePath);
    loadTexture(&m_divider, Theme::DividerPath);
    loadTexture(&m_dividerAlt, Theme::DividerAltPath);
    loadTexture(&m_corner, Theme::CornerPath);
    loadTexture(&m_highlight, Theme::HighlightPath);
    return ok;
}

const sf::Font& Assets::font() const
{
    return m_font;
}

const sf::Texture& Assets::menuBackground() const
{
    return m_menuBackground;
}

const sf::Texture& Assets::campaignBackground() const
{
    return m_campaignBackground;
}

const sf::Texture& Assets::banner() const
{
    return m_banner;
}

const sf::Texture& Assets::skull() const
{
    return m_skull;
}

const sf::Texture& Assets::ring() const
{
    return m_ring;
}

const sf::Texture& Assets::buttonFrame() const
{
    return m_buttonFrame;
}

const sf::Texture& Assets::divider() const { return m_divider; }
const sf::Texture& Assets::dividerAlt() const { return m_dividerAlt; }
const sf::Texture& Assets::corner() const { return m_corner; }
const sf::Texture& Assets::highlight() const { return m_highlight; }
