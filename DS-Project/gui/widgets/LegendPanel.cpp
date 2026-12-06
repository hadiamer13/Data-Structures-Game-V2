#include "./LegendPanel.h"

#include <string>

#include "../TextFit.h"
#include "../Theme.h"

namespace
{
    // The first word of each entry is the exact label the renderer or HUD draws.
    std::string legendText()
    {
        std::string text;
        text += "KEY (press ? or Esc to close)\n";
        text += "DISTRICTS\n";
        text += "UNUSED: grey, not reached yet\n";
        text += "FRONTIER: blue, you may click it now\n";
        text += "VISITED: teal, reached or settled\n";
        text += "CURRENT: gold, being handled now\n";
        text += "SELECTED: gold, your last click\n";
        text += "STREETS\n";
        text += "EDGE: grey, not used yet\n";
        text += "ACCEPTED: green, part of the result\n";
        text += "CURRENT: gold, examined now\n";
        text += "Numbers on streets are travel costs. Arrows mark one-way streets.\n";
        text += "HUD TERMS\n";
        text += "Heat: route cost so far plus penalties for wrong choices. Too much ends the mission.\n";
        text += "Mistakes: wrong clicks so far.\n";
        text += "Stars: 3 is perfect; fewer for extra mistakes or a longer route.";
        return text;
    }
}

LegendPanel::LegendPanel()
    : m_visible(false)
{
    m_panel.setPosition(830.f, 128.f);
    m_panel.setSize(sf::Vector2f(410.f, 467.f));
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::PanelLine);
    m_panel.setOutlineThickness(2.f);
}

void LegendPanel::init(const sf::Font& font)
{
    m_title.setFont(font);
    m_title.setString("LEGEND");
    m_title.setCharacterSize(18);
    m_title.setFillColor(Theme::Current);
    m_title.setPosition(850.f, 136.f);

    m_content.setFont(font);
    m_content.setFillColor(Theme::Text);
    m_content.setPosition(850.f, 168.f);

    unsigned size = 14;
    float spacing = 1.f;
    m_content.setString(TextFit::fit(*m_content.getFont(), legendText(), 14, 9,
        380.f, 415.f, 1.f, &size, &spacing));
    m_content.setCharacterSize(size);
    m_content.setLineSpacing(spacing);
}

void LegendPanel::toggle()
{
    m_visible = !m_visible;
}

void LegendPanel::hide()
{
    m_visible = false;
}

bool LegendPanel::isVisible() const
{
    return m_visible;
}

void LegendPanel::draw(sf::RenderTarget& target) const
{
    if (!m_visible)
    {
        return;
    }
    target.draw(m_panel);
    target.draw(m_title);
    target.draw(m_content);
}