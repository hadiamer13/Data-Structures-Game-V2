#include "./StatePanel.h"

#include <string>

#include "./Theme.h"

namespace
{
    std::string arrayText(const IntArray& values)
    {
        std::string text = "[";
        for (int i = 0; i < values.size(); ++i)
        {
            if (i > 0)
            {
                text += ", ";
            }
            text += std::to_string(values.get(i));
        }
        text += "]";
        return text;
    }
}

StatePanel::StatePanel()
{
    m_panel.setPosition(830.f, 128.f);
    m_panel.setSize(sf::Vector2f(410.f, 295.f));
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::PanelLine);
    m_panel.setOutlineThickness(2.f);
}

void StatePanel::init(const sf::Font& font)
{
    m_title.setFont(font);
    m_title.setString("ALGORITHM STATE  |  DEMO DATA");
    m_title.setCharacterSize(20);
    m_title.setFillColor(Theme::Current);
    m_title.setPosition(850.f, 146.f);
    for (int i = 0; i < 11; ++i)
    {
        m_lines[i].setFont(font);
        m_lines[i].setCharacterSize(16);
        m_lines[i].setFillColor(Theme::Text);
        m_lines[i].setPosition(850.f, 185.f + static_cast<float>(i) * 33.f);
    }
}

void StatePanel::refresh(int missionIndex, const AlgoState& state, const Graph* graph)
{
    for (int i = 0; i < 11; ++i)
    {
        m_lines[i].setString("");
        m_lines[i].setCharacterSize(missionIndex == 0 ? 13 : 16);
    }
    if (missionIndex == 0 && graph != nullptr)
    {
        m_panel.setSize(sf::Vector2f(410.f, 450.f));
        m_title.setString("GRAPH REPRESENTATIONS  |  DEMO");
        m_lines[0].setString("Adjacency list:");
        for (int line = 0; line < 3; ++line)
        {
            std::string rows;
            for (int offset = 0; offset < 2; ++offset)
            {
                int vertexId = line * 2 + offset;
                const GraphVertex* vertex = graph->vertexAt(vertexId);
                rows += vertex->label + ": ";
                for (int j = 0; j < graph->adjacencyCount(vertexId); ++j)
                {
                    if (j > 0)
                    {
                        rows += ",";
                    }
                    int edgeId = graph->adjacentEdge(vertexId, j);
                    rows += graph->vertexAt(graph->otherEnd(edgeId, vertexId))->label;
                }
                if (offset == 0)
                {
                    rows += "   ";
                }
            }
            m_lines[line + 1].setString(rows);
        }
        m_lines[4].setString("Adjacency matrix (rows A-F):");
        for (int line = 0; line < 3; ++line)
        {
            std::string rows;
            for (int offset = 0; offset < 2; ++offset)
            {
                int row = line * 2 + offset;
                rows += graph->vertexAt(row)->label + ":";
                for (int column = 0; column < graph->vertexCount(); ++column)
                {
                    int connected = 0;
                    for (int edge = 0; edge < graph->edgeCount(); ++edge)
                    {
                        const GraphEdge* item = graph->edgeAt(edge);
                        if ((item->from == row && item->to == column) ||
                            (!item->directed && item->from == column && item->to == row))
                        {
                            connected = 1;
                        }
                    }
                    rows += std::to_string(connected);
                }
                if (offset == 0)
                {
                    rows += "  ";
                }
            }
            m_lines[line + 5].setString(rows);
        }
        m_lines[8].setString("Edge list (endpoints, weight):");
        for (int line = 0; line < 2; ++line)
        {
            std::string edges;
            for (int offset = 0; offset < 4; ++offset)
            {
                int edgeId = line * 4 + offset;
                const GraphEdge* edge = graph->edgeAt(edgeId);
                if (edge == nullptr)
                {
                    break;
                }
                if (offset > 0)
                {
                    edges += "  ";
                }
                edges += graph->vertexAt(edge->from)->label + graph->vertexAt(edge->to)->label +
                    ":" + std::to_string(edge->weight);
            }
            m_lines[line + 9].setString(edges);
        }
        return;
    }
    m_panel.setSize(sf::Vector2f(410.f, 295.f));
    m_title.setString("ALGORITHM STATE  |  DEMO DATA");
    m_lines[0].setString(missionIndex == 6 ? "Order / queue: " + arrayText(state.queue) :
        "Queue: " + arrayText(state.queue));
    m_lines[1].setString("Stack: " + arrayText(state.stack));
    if (missionIndex == 2 || missionIndex == 3)
    {
        m_lines[2].setString("Distance: " + arrayText(state.dist));
    }
    else if (missionIndex == 4 || missionIndex == 5)
    {
        m_lines[2].setString("Accepted edges: " + arrayText(state.acceptedEdges));
    }
    else if (missionIndex == 9)
    {
        m_lines[2].setString("Flow / edge: " + arrayText(state.flowPerEdge));
    }
    else if (missionIndex == 7)
    {
        m_lines[2].setString("Colours: " + arrayText(state.color));
    }
    else
    {
        m_lines[2].setString("Visited: " + arrayText(state.visited));
    }
    m_lines[3].setString("Frontier: " + arrayText(state.frontier));
    m_lines[4].setString("Current id: " + std::to_string(state.current));
    m_lines[5].setString("Phase: " + std::to_string(state.phase));
}

void StatePanel::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_title);
    for (int i = 0; i < 11; ++i)
    {
        target.draw(m_lines[i]);
    }
}
