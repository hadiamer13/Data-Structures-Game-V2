#include "./Hud.h"

#include <string>

#include "../TextFit.h"
#include "../Theme.h"

namespace
{
    sf::String wrapText(const sf::Font& font, unsigned size, const sf::String& source, float width)
    {
        std::string input = source.toAnsiString();
        std::string output;
        std::string line;
        std::string word;
        sf::Text measure;
        measure.setFont(font);
        measure.setCharacterSize(size);
        for (std::size_t i = 0; i <= input.size(); ++i)
        {
            char ch = i < input.size() ? input[i] : ' ';
            if (ch != ' ' && ch != '\t' && ch != '\n')
            {
                word += ch;
                continue;
            }
            if (word.empty())
            {
                continue;
            }
            std::string candidate = line.empty() ? word : line + " " + word;
            measure.setString(candidate);
            if (!line.empty() && measure.getLocalBounds().width > width)
            {
                output += line + "\n";
                line = word;
            }
            else
            {
                line = candidate;
            }
            word.clear();
        }
        output += line;
        return output;
    }
}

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
    m_status.setPosition(610.f, 28.f);
    m_status.setLineSpacing(1.08f);
}

void Hud::setMission(const sf::String& mission)
{
    unsigned size = 22;
    float spacing = 1.f;
    m_mission.setString(TextFit::fit(*m_mission.getFont(), mission, 22, 12,
        520.f, 31.f, 1.f, &size, &spacing));
    m_mission.setCharacterSize(size);
    m_mission.setLineSpacing(spacing);
}

void Hud::setValues(int heat, int mistakes, const sf::String& status)
{
    m_heat.setString("Heat: " + std::to_string(heat));
    m_mistakes.setString("Mistakes: " + std::to_string(mistakes));
    unsigned size = 17;
    float spacing = 1.08f;
    m_status.setString(TextFit::fit(*m_status.getFont(), status, 17, 9,
        580.f, 68.f, 1.08f, &size, &spacing));
    m_status.setCharacterSize(size);
    m_status.setLineSpacing(spacing);
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_mission);
    target.draw(m_heat);
    target.draw(m_mistakes);
    target.draw(m_status);
}
