#pragma once

#include <SFML/Graphics.hpp>

class Assets
{
public:
    bool loadAll();
    const sf::Font& font() const;
    const sf::Texture& menuBackground() const;
    const sf::Texture& campaignBackground() const;
    const sf::Texture& banner() const;
    const sf::Texture& skull() const;
    const sf::Texture& ring() const;
    const sf::Texture& buttonFrame() const;
    const sf::Texture& divider() const;
    const sf::Texture& dividerAlt() const;
    const sf::Texture& corner() const;
    const sf::Texture& highlight() const;

private:
    sf::Font m_font;
    sf::Texture m_menuBackground;
    sf::Texture m_campaignBackground;
    sf::Texture m_banner;
    sf::Texture m_skull;
    sf::Texture m_ring;
    sf::Texture m_buttonFrame;
    sf::Texture m_divider;
    sf::Texture m_dividerAlt;
    sf::Texture m_corner;
    sf::Texture m_highlight;
};
