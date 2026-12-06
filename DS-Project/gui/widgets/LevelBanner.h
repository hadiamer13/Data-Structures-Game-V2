#pragma once
#include <SFML/Graphics.hpp>
#include "Button.h"   

using LevelBannerCallback = void (*)(void*);

class LevelBanner 
{
public:
    void init(const char* number, const sf::Font& font,
              const sf::Texture& banner, const sf::Texture& skull,
              sf::Vector2f center, float height, bool isBoss);

    void setState(int stars, bool unlocked);

    void setSelected(bool s)
    {
        m_selected = s;
    }

    void setCallback(LevelBannerCallback cb, void* context)
    {
        m_onClick = cb;
        m_context = context;
    }

    bool isHovered() const
    {
        return m_state != StateIdle;
    }

    void handleEvent(const sf::Event& e);
    void update(float dt);
    void draw(sf::RenderWindow& window) const;

  private:
    static const int StateIdle = 0;
    static const int StateHover = 1;
    static const int StatePressed = 2;

    void applyLayout(float s);
    void buildStars();

    sf::Vector2f m_center;
    float m_height = 340.f;
    bool m_boss = false;
    bool m_unlocked = false;
    bool m_selected = false;
    int m_stars = 0;

    int m_state = StateIdle;
    float m_hoverAmt = 0.f;
    float m_selAmt = 0.f;
    float m_time = 0.f;

    sf::Sprite m_glow;
    sf::Sprite m_banner;
    sf::Sprite m_skull;

    sf::Text m_head;
    sf::Text m_num;
    sf::Text m_status;

    sf::ConvexShape m_star[3];
    sf::RectangleShape m_lockBody;
    sf::CircleShape m_lockShackle;

    LevelBannerCallback m_onClick = nullptr;
    void* m_context = nullptr;
};
