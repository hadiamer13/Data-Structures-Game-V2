#include "./Button.h"

#include "../Theme.h"

Button::Button()
    : m_callback(nullptr), m_context(nullptr), m_hovered(false), m_enabled(true)
{
    m_body.setOutlineThickness(2.f);
    m_text.setCharacterSize(20);
    m_text.setFillColor(Theme::Text);
}

void Button::init(const sf::Font& font, const sf::String& label, sf::Vector2f center,
    sf::Vector2f size, void (*callback)(void*), void* context)
{
    m_body.setSize(size);
    m_body.setOrigin(size.x * 0.5f, size.y * 0.5f);
    m_body.setPosition(center);
    m_body.setFillColor(Theme::ButtonIdle);
    m_body.setOutlineColor(Theme::ButtonOutline);
    sf::FloatRect bounds = m_body.getGlobalBounds();
    m_frame.setRect(bounds);
    m_text.setFont(font);
    m_callback = callback;
    m_context = context;
    setLabel(label);
}

void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    sf::Vector2i mouse = sf::Mouse::getPosition(window);
    m_hovered = m_enabled && m_body.getGlobalBounds().contains(
        static_cast<float>(mouse.x), static_cast<float>(mouse.y));
    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left && m_hovered)
    {
        activate();
    }
}

void Button::update(float dt)
{
    (void)dt;
    if (m_frame.hasTexture())
    {
        m_body.setFillColor(sf::Color::Transparent);
        m_body.setOutlineThickness(0.f);
        m_frame.setColor(m_enabled && m_hovered ? sf::Color(255, 90, 80) : Theme::ButtonOutline);
    }
    else
    {
        m_body.setFillColor(!m_enabled ? Theme::Panel :
            (m_hovered ? Theme::ButtonHover : Theme::ButtonIdle));
        m_body.setOutlineColor(Theme::ButtonOutline);
        m_body.setOutlineThickness(m_hovered ? 4.f : 2.f);
    }
}

void Button::draw(sf::RenderTarget& target) const
{
    target.draw(m_body);
    m_frame.draw(target);
    target.draw(m_text);
}

void Button::setLabel(const sf::String& label)
{
    m_text.setString(label);
    sf::FloatRect bounds = m_text.getLocalBounds();
    m_text.setOrigin(bounds.left + bounds.width * 0.5f,
        bounds.top + bounds.height * 0.5f);
    m_text.setPosition(m_body.getPosition());
}

void Button::setEnabled(bool enabled)
{
    m_enabled = enabled;
    m_text.setFillColor(enabled ? Theme::Text : Theme::Muted);
}

void Button::setFrame(const sf::Texture* texture)
{
    m_frame.setTexture(texture, Theme::FrameBorder);
    m_frame.setRect(m_body.getGlobalBounds());
}

void Button::activate()
{
    if (m_enabled && m_callback != nullptr)
    {
        m_callback(m_context);
    }
}
