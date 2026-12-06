#pragma once

#include <SFML/Graphics.hpp>

#include "./NineSlice.h"

class Button
{
public:
    Button();
    void init(const sf::Font& font, const sf::String& label, sf::Vector2f center,
        sf::Vector2f size, void (*callback)(void*), void* context);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;
    void setLabel(const sf::String& label);
    void setEnabled(bool enabled);
    void setFrame(const sf::Texture* texture);

    // Moves the button so its centre is at center. The label and frame follow.
    void setCenter(sf::Vector2f center)
    {
        m_body.setPosition(center);
        m_text.setPosition(center);
        m_frame.setRect(m_body.getGlobalBounds());
    }

    // Returns the on-screen bounds of the button body.
    sf::FloatRect bounds() const
    {
        return m_body.getGlobalBounds();
    }

private:
    void activate();
    sf::RectangleShape m_body;
    sf::Text m_text;
    NineSlice m_frame;
    void (*m_callback)(void*);
    void* m_context;
    bool m_hovered;
    bool m_enabled;
};