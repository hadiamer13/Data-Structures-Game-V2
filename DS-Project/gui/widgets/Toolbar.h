#pragma once

#include "./Button.h"

struct ToolbarButtonContext
{
    class Toolbar* owner;
    int action;
};

class Toolbar
{
public:
    Toolbar();
    void init(const sf::Font& font, const sf::Texture* frame,
        void (*callback)(void*, int), void* context);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;

private:
    static void onButton(void* context);
    void (*m_callback)(void*, int);
    void* m_context;
    Button m_buttons[3];
    ToolbarButtonContext m_buttonContexts[3];
};
