#include "./EventLogPanel.h"

#include <string>

#include "../TextFit.h"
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
    m_title.setString("EVENT LOG");
    m_title.setCharacterSize(18);
    m_title.setFillColor(Theme::Current);
    m_title.setPosition(850.f, 450.f);
    m_content.setFont(font);
    m_content.setCharacterSize(14);
    m_content.setFillColor(Theme::Text);
    m_content.setPosition(850.f, 478.f);
    clear();
}

void EventLogPanel::clear()
{
    for (int i = 0; i < 6; ++i)
    {
        m_entries[i].clear();
    }
    m_content.setString("");
}

void EventLogPanel::addLine(const sf::String& line)
{
    for (int i = 0; i < 5; ++i)
    {
        m_entries[i] = m_entries[i + 1];
    }
    m_entries[5] = line.toAnsiString();
    std::string content;
    for (int i = 0; i < 6; ++i)
    {
        if (m_entries[i].empty())
        {
            continue;
        }
        if (!content.empty())
        {
            content += "\n";
        }
        content += m_entries[i];
    }
    unsigned size = 14;
    float spacing = 1.f;
    m_content.setString(TextFit::fit(*m_content.getFont(), content,
        14, 8, 372.f, 103.f, 1.f, &size, &spacing));
    m_content.setCharacterSize(size);
    m_content.setLineSpacing(spacing);
}

void EventLogPanel::handleEvent(const sf::Event& event)
{
    (void)event;
}

void EventLogPanel::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_title);
    target.draw(m_content);
}
