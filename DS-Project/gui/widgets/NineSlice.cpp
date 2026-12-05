#include "./NineSlice.h"

namespace
{
    int clampBorder(int border, unsigned textureSize)
    {
        int limit = (static_cast<int>(textureSize) - 1) / 2;
        if (border > limit)
        {
            border = limit;
        }
        if (border < 1)
        {
            border = 1;
        }
        return border;
    }

    float minFloat(float first, float second)
    {
        return first < second ? first : second;
    }
}

NineSlice::NineSlice()
    : m_texture(nullptr), m_border(0), m_color(sf::Color::White)
{
}

void NineSlice::setTexture(const sf::Texture* texture, int border)
{
    m_texture = nullptr;
    m_border = border;
    if (texture != nullptr && texture->getSize().x >= 3 && texture->getSize().y >= 3)
    {
        m_texture = texture;
    }
    rebuild();
}

void NineSlice::setRect(const sf::FloatRect& rect)
{
    m_rect = rect;
    rebuild();
}

void NineSlice::setColor(const sf::Color& color)
{
    m_color = color;
    for (int i = 0; i < 9; ++i)
    {
        m_parts[i].setColor(color);
    }
}

bool NineSlice::hasTexture() const
{
    return m_texture != nullptr;
}

void NineSlice::draw(sf::RenderTarget& target) const
{
    if (m_texture == nullptr)
    {
        return;
    }
    for (int i = 0; i < 9; ++i)
    {
        target.draw(m_parts[i]);
    }
}

void NineSlice::rebuild()
{
    if (m_texture == nullptr)
    {
        return;
    }
    sf::Vector2u textureSize = m_texture->getSize();
    int textureWidth = static_cast<int>(textureSize.x);
    int textureHeight = static_cast<int>(textureSize.y);
    int borderX = clampBorder(m_border, textureSize.x);
    int borderY = clampBorder(m_border, textureSize.y);
    int border = borderX < borderY ? borderX : borderY;
    float borderFloat = static_cast<float>(border);
    float scale = minFloat(1.f, minFloat(m_rect.width / (2.f * borderFloat),
        m_rect.height / (2.f * borderFloat)));
    float corner = borderFloat * scale;
    float sourceX[3] = {0.f, static_cast<float>(border), static_cast<float>(textureWidth - border)};
    float sourceY[3] = {0.f, static_cast<float>(border), static_cast<float>(textureHeight - border)};
    float sourceWidth[3] = {static_cast<float>(border), static_cast<float>(textureWidth - 2 * border), static_cast<float>(border)};
    float sourceHeight[3] = {static_cast<float>(border), static_cast<float>(textureHeight - 2 * border), static_cast<float>(border)};
    float destinationX[3] = {m_rect.left, m_rect.left + corner, m_rect.left + m_rect.width - corner};
    float destinationY[3] = {m_rect.top, m_rect.top + corner, m_rect.top + m_rect.height - corner};
    float destinationWidth[3] = {corner, m_rect.width - 2.f * corner, corner};
    float destinationHeight[3] = {corner, m_rect.height - 2.f * corner, corner};

    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            sf::Sprite& part = m_parts[row * 3 + column];
            part.setTexture(*m_texture);
            part.setTextureRect(sf::IntRect(static_cast<int>(sourceX[column]),
                static_cast<int>(sourceY[row]), static_cast<int>(sourceWidth[column]),
                static_cast<int>(sourceHeight[row])));
            part.setPosition(destinationX[column], destinationY[row]);
            part.setScale(destinationWidth[column] / sourceWidth[column],
                destinationHeight[row] / sourceHeight[row]);
            part.setColor(m_color);
        }
    }
}
