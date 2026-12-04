#include "./EventLogPanel.h"

#include "../Theme.h"

EventLogPanel::EventLogPanel()
{
    m_panel.setPosition(830.f, 440.f);
    m_panel.setSize(sf::Vector2f(410.f, 155.f));
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::PanelLine);
    m_panel.setOutlineThickness(2.f);
}

void EventLogPanel::init(const sf::Font& font)
{
    m_title.setFont(font);
    m_title.setString("EVENT LOG  |  DEMO EVENTS");
    m_title.setCharacterSize(18);
    m_title.setFillColor(Theme::Current);
    m_title.setPosition(850.f, 450.f);
    for (int i = 0; i < 6; ++i)
    {
        m_lines[i].setFont(font);
        m_lines[i].setCharacterSize(14);
        m_lines[i].setFillColor(Theme::Text);
        m_lines[i].setPosition(850.f, 478.f + static_cast<float>(i) * 18.f);
        m_lines[i].setString("");
    }
}

void EventLogPanel::clear()
{
    for (int i = 0; i < 6; ++i)
    {
        m_lines[i].setString("");
    }
}

void EventLogPanel::addLine(const sf::String& line)
{
    for (int i = 0; i < 5; ++i)
    {
        m_lines[i].setString(m_lines[i + 1].getString());
    }
    m_lines[5].setString(line);
}

void EventLogPanel::handleEvent(const sf::Event& event)
{
    (void)event;
}

void EventLogPanel::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_title);
    for (int i = 0; i < 6; ++i)
    {
        target.draw(m_lines[i]);
    }
}
