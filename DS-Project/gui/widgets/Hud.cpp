#include "./Hud.h"

#include <string>

#include "../Theme.h"

Hud::Hud()
{
    m_panel.setPosition(40.f, 18.f);
    m_panel.setSize(sf::Vector2f(1200.f, 88.f));
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::PanelLine);
    m_panel.setOutlineThickness(2.f);
}

void Hud::init(const sf::Font& font)
{
    m_mission.setFont(font);
    m_mission.setCharacterSize(22);
    m_mission.setFillColor(Theme::Text);
    m_mission.setPosition(58.f, 32.f);
    m_heat.setFont(font);
    m_heat.setCharacterSize(16);
    m_heat.setFillColor(Theme::Current);
    m_heat.setPosition(60.f, 68.f);
    m_mistakes.setFont(font);
    m_mistakes.setCharacterSize(16);
    m_mistakes.setFillColor(Theme::Text);
    m_mistakes.setPosition(250.f, 68.f);
    m_status.setFont(font);
    m_status.setCharacterSize(17);
    m_status.setFillColor(Theme::Text);
    m_status.setPosition(610.f, 50.f);
}

void Hud::setMission(const sf::String& mission)
{
    m_mission.setString(mission);
}

void Hud::setValues(int heat, int mistakes, const sf::String& status)
{
    m_heat.setString("Heat: " + std::to_string(heat));
    m_mistakes.setString("Mistakes: " + std::to_string(mistakes));
    m_status.setString(status);
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_mission);
    target.draw(m_heat);
    target.draw(m_mistakes);
    target.draw(m_status);
}
