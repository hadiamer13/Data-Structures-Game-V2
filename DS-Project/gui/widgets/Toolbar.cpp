#include "./Toolbar.h"

Toolbar::Toolbar()
    : m_callback(nullptr), m_context(nullptr)
{
}

void Toolbar::init(const sf::Font& font, const sf::Texture* frame,
    void (*callback)(void*, int), void* context)
{
    m_callback = callback;
    m_context = context;
    const char* labels[4] = { "RUN", "STEP", "RESTART", "HINT" };
    for (int i = 0; i < 4; ++i)
    {
        m_buttonContexts[i].owner = this;
        m_buttonContexts[i].action = i;
        m_buttons[i].init(font, labels[i], sf::Vector2f(660.f + static_cast<float>(i) * 160.f, 635.f),
            sf::Vector2f(140.f, 45.f), onButton, &m_buttonContexts[i]);
        m_buttons[i].setFrame(frame);
    }
}

void Toolbar::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    for (int i = 0; i < 4; ++i)
    {
        m_buttons[i].handleEvent(event, window);
    }
}

void Toolbar::update(float dt)
{
    for (int i = 0; i < 4; ++i)
    {
        m_buttons[i].update(dt);
    }
}

void Toolbar::draw(sf::RenderTarget& target) const
{
    for (int i = 0; i < 4; ++i)
    {
        m_buttons[i].draw(target);
    }
}

void Toolbar::onButton(void* context)
{
    ToolbarButtonContext* button = static_cast<ToolbarButtonContext*>(context);
    if (button->owner->m_callback != nullptr)
    {
        button->owner->m_callback(button->owner->m_context, button->action);
    }
}