#include "./StatePanel.h"

#include <string>

#include "./TextFit.h"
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
    m_title.setCharacterSize(20);
    m_title.setFillColor(Theme::Current);
    m_title.setPosition(850.f, 146.f);
    m_content.setFont(font);
    m_content.setFillColor(Theme::Text);
    m_content.setPosition(850.f, 185.f);
    m_content.setLineSpacing(1.f);
}

void StatePanel::refresh(int missionIndex, const AlgoState& state, const Graph* graph)
{
    std::string content;
    if (missionIndex == 0 && graph != nullptr)
    {
        m_panel.setSize(sf::Vector2f(410.f, 450.f));
        m_title.setString("GRAPH REPRESENTATIONS");
        content = "Adjacency list:\n";
        for (int vertexId = 0; vertexId < graph->vertexCount(); ++vertexId)
        {
            const GraphVertex* vertex = graph->vertexAt(vertexId);
            if (vertex == nullptr)
            {
                continue;
            }
            content += vertex->label + ": ";
            for (int j = 0; j < graph->adjacencyCount(vertexId); ++j)
            {
                if (j > 0)
                {
                    content += ", ";
                }
                int edgeId = graph->adjacentEdge(vertexId, j);
                const GraphVertex* neighbor = graph->vertexAt(
                    graph->otherEnd(edgeId, vertexId));
                if (neighbor != nullptr)
                {
                    content += neighbor->label;
                }
            }
            content += "\n";
        }

        content += "\nAdjacency matrix:\n";
        for (int row = 0; row < graph->vertexCount(); ++row)
        {
            const GraphVertex* vertex = graph->vertexAt(row);
            if (vertex == nullptr)
            {
                continue;
            }
            content += vertex->label + ":";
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
                content += std::to_string(connected);
            }
            content += "\n";
        }

        content += "\nEdge list (endpoints, weight):\n";
        for (int edgeId = 0; edgeId < graph->edgeCount(); ++edgeId)
        {
            const GraphEdge* edge = graph->edgeAt(edgeId);
            if (edge == nullptr)
            {
                continue;
            }
            if (edgeId > 0)
            {
                content += "   ";
            }
            content += graph->vertexAt(edge->from)->label + "-" +
                graph->vertexAt(edge->to)->label + ":" + std::to_string(edge->weight);
        }
    }
    else
    {
        m_panel.setSize(sf::Vector2f(410.f, 295.f));
        m_title.setString("ALGORITHM STATE");
        content = missionIndex == 6 ? "Order / queue: " + arrayText(state.queue) :
            "Queue: " + arrayText(state.queue);
        content += "\nStack: " + arrayText(state.stack);
        if (missionIndex == 2 || missionIndex == 3)
        {
            content += "\nDistance: " + arrayText(state.dist);
        }
        else if (missionIndex == 4 || missionIndex == 5)
        {
            content += "\nAccepted edges: " + arrayText(state.acceptedEdges);
        }
        else if (missionIndex == 9)
        {
            content += "\nFlow / edge: " + arrayText(state.flowPerEdge);
        }
        else if (missionIndex == 7)
        {
            content += "\nColours: " + arrayText(state.color);
        }
        else
        {
            content += "\nVisited: " + arrayText(state.visited);
        }
        content += "\nFrontier: " + arrayText(state.frontier);
        content += "\nCurrent id: " + std::to_string(state.current);
        content += "\nPhase: " + std::to_string(state.phase);
    }

    unsigned size = missionIndex == 0 ? 13 : 16;
    float spacing = 1.f;
    float panelHeight = m_panel.getSize().y;
    m_content.setString(TextFit::fit(*m_content.getFont(), content,
        size, 8, 372.f, panelHeight - 73.f, 1.f, &size, &spacing));
    m_content.setCharacterSize(size);
    m_content.setLineSpacing(spacing);
}

void StatePanel::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_title);
    target.draw(m_content);
}
