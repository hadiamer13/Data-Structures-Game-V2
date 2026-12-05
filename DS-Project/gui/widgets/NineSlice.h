#pragma once

#include <SFML/Graphics.hpp>

class NineSlice
{
public:
    NineSlice();
    void setTexture(const sf::Texture* texture, int border);
    void setRect(const sf::FloatRect& rect);
    void setColor(const sf::Color& color);
    bool hasTexture() const;
    void draw(sf::RenderTarget& target) const;

private:
    void rebuild();
    sf::Sprite m_parts[9];
    const sf::Texture* m_texture;
    int m_border;
    sf::FloatRect m_rect;
    sf::Color m_color;
};
