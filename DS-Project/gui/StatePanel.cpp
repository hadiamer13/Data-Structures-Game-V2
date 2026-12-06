#include "./StatePanel.h"

#include <string>

#include "./TextFit.h"
#include "./Theme.h"

namespace
{
    // Mission indices in MissionCatalog order.
    inline const int MissionRepresentation = 0;
    inline const int MissionTraversal = 1;
    inline const int MissionDijkstra = 2;
    inline const int MissionBellmanFord = 3;
    inline const int MissionKruskal = 4;
    inline const int MissionPrim = 5;
    inline const int MissionKahn = 6;
    inline const int MissionBipartite = 7;
    inline const int MissionCutVertices = 8;
    inline const int MissionFlow = 9;

    std::string nameOf(const Graph* graph, int vertex)
    {
        const GraphVertex* item = graph == nullptr ? nullptr : graph->vertexAt(vertex);
        return item == nullptr ? std::string("?") : item->label;
    }

    std::string edgeLabel(const Graph* graph, int edgeId)
    {
        const GraphEdge* edge = graph == nullptr ? nullptr : graph->edgeAt(edgeId);
        if (edge == nullptr)
        {
            return "?";
        }
        return nameOf(graph, edge->from) + "-" + nameOf(graph, edge->to);
    }

    // Lists the vertex names stored in values[from .. to). Empty ranges read "none".
    std::string namesInRange(const Graph* graph, const IntArray& values, int from, int to)
    {
        std::string text;
        for (int i = from; i < to && i < values.size(); ++i)
        {
            if (!text.empty())
            {
                text += ", ";
            }
            text += nameOf(graph, values.get(i));
        }
        return text.empty() ? std::string("none") : text;
    }

    std::string namesOf(const Graph* graph, const IntArray& values)
    {
        return namesInRange(graph, values, 0, values.size());
    }

    std::string visitedNamesOf(const Graph* graph, const IntArray& visited)
    {
        std::string text;
        for (int v = 0; v < visited.size(); ++v)
        {
            if (visited.get(v) != StateConst::Visited)
            {
                continue;
            }
            if (!text.empty())
            {
                text += ", ";
            }
            text += nameOf(graph, v);
        }
        return text.empty() ? std::string("none") : text;
    }

    std::string edgesOf(const Graph* graph, const IntArray& edges)
    {
        std::string text;
        for (int i = 0; i < edges.size(); ++i)
        {
            if (i > 0)
            {
                text += ", ";
            }
            text += edgeLabel(graph, edges.get(i));
        }
        return text.empty() ? std::string("none") : text;
    }

    // Adds one "Label: value" row. Rows are separated by a single line break.
    void addRow(std::string* content, const std::string& label, const std::string& value)
    {
        if (!content->empty())
        {
            *content += "\n";
        }
        *content += label + ": " + value;
    }

    std::string representationText(const Graph* graph)
    {
        std::string content = "Adjacency list:\n";
        for (int vertexId = 0; vertexId < graph->vertexCount(); ++vertexId)
        {
            content += nameOf(graph, vertexId) + ": ";
            for (int j = 0; j < graph->adjacencyCount(vertexId); ++j)
            {
                if (j > 0)
                {
                    content += ", ";
                }
                int edgeId = graph->adjacentEdge(vertexId, j);
                content += nameOf(graph, graph->otherEnd(edgeId, vertexId));
            }
            content += "\n";
        }

        content += "\nAdjacency matrix:\n";
        for (int row = 0; row < graph->vertexCount(); ++row)
        {
            content += nameOf(graph, row) + ":";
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
                content += " " + std::to_string(connected);
            }
            content += "\n";
        }

        content += "\nEdge list (endpoints, weight):\n";
        for (int edgeId = 0; edgeId < graph->edgeCount(); ++edgeId)
        {
            const GraphEdge* edge = graph->edgeAt(edgeId);
            content += edgeLabel(graph, edgeId) + " (" + std::to_string(edge->weight) + ")";
            content += (edgeId + 1 < graph->edgeCount()) ? "\n" : "";
        }
        return content;
    }

    std::string algorithmText(int missionIndex, const AlgoState& state, const Graph* graph)
    {
        std::string content;
        addRow(&content, "Current", state.current == kNull ? std::string("none") : nameOf(graph, state.current));
        addRow(&content, "Frontier", namesOf(graph, state.frontier));

        if (missionIndex == MissionTraversal)
        {
            // DFS keeps its live stack in state.stack; BFS never pushes there, so it shows the live queue.
            if (state.stack.size() > 0)
            {
                addRow(&content, "Stack (top last)",
                    namesInRange(graph, state.stack, 0, state.stackTop));
            }
            else
            {
                addRow(&content, "Queue (front first)",
                    namesInRange(graph, state.queue, state.queueHead, state.queue.size()));
            }
            addRow(&content, "Visited", visitedNamesOf(graph, state.visited));
        }

        if (missionIndex == MissionDijkstra || missionIndex == MissionBellmanFord)
        {
            std::string mark = missionIndex == MissionDijkstra ? " (settled)" : " (reached)";
            for (int v = 0; v < state.dist.size(); ++v)
            {
                int distance = state.dist.get(v);
                std::string value = distance >= kInfDist ? std::string("unreached") : std::to_string(distance);
                if (state.visited.get(v) == StateConst::Visited && distance < kInfDist)
                {
                    value += mark;
                }
                addRow(&content, nameOf(graph, v), value);
            }
        }

        if (missionIndex == MissionKahn)
        {
            addRow(&content, "Ready",
                namesInRange(graph, state.queue, state.queueHead, state.queue.size()));
            addRow(&content, "Order so far", namesOf(graph, state.order));
        }

        if (missionIndex == MissionKruskal || missionIndex == MissionPrim)
        {
            addRow(&content, "Accepted", edgesOf(graph, state.acceptedEdges));
        }

        if (missionIndex == MissionBipartite)
        {
            for (int v = 0; v < state.color.size(); ++v)
            {
                int group = state.color.get(v);
                std::string value = group == kNull ? std::string("uncoloured") :
                    (group == 0 ? std::string("group A") : std::string("group B"));
                addRow(&content, nameOf(graph, v), value);
            }
        }

        if (missionIndex == MissionCutVertices)
        {
            std::string discovered;
            for (int v = 0; v < state.dist.size(); ++v)
            {
                int number = state.dist.get(v);
                if (number == kNull)
                {
                    continue;
                }
                if (!discovered.empty())
                {
                    discovered += ", ";
                }
                discovered += nameOf(graph, v) + "=" + std::to_string(number);
            }
            addRow(&content, "Discovery order", discovered.empty() ? std::string("none") : discovered);
            addRow(&content, "Cut districts", namesOf(graph, state.cutVertices));
            addRow(&content, "Weak streets", edgesOf(graph, state.cutEdges));
        }

        if (missionIndex == MissionFlow && graph != nullptr)
        {
            for (int e = 0; e < state.flowPerEdge.size(); ++e)
            {
                const GraphEdge* edge = graph->edgeAt(e);
                if (edge == nullptr)
                {
                    continue;
                }
                std::string value = std::to_string(state.flowPerEdge.get(e)) + " / " +
                    std::to_string(edge->capacity);
                addRow(&content, edgeLabel(graph, e), value);
            }
        }
        return content;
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
    m_content.setLineSpacing(1.15f);
}

void StatePanel::refresh(int missionIndex, const AlgoState& state, const Graph* graph)
{
    std::string content;
    if (missionIndex == MissionRepresentation && graph != nullptr)
    {
        m_panel.setSize(sf::Vector2f(410.f, 450.f));
        m_title.setString("GRAPH REPRESENTATIONS");
        content = representationText(graph);
    }
    else
    {
        m_panel.setSize(sf::Vector2f(410.f, 295.f));
        m_title.setString("ALGORITHM STATE");
        content = algorithmText(missionIndex, state, graph);
    }

    // Line spacing starts at 1.15 and only drops if the text would not fit.
    // Font size never goes below 12, so text is not shrunk into an unreadable block.
    unsigned size = 15;
    float spacing = 1.15f;
    float available = m_panel.getSize().y - 73.f;
    m_content.setString(TextFit::fit(*m_content.getFont(), content, 15, 12, 372.f, available,
        1.15f, &size, &spacing));
    m_content.setCharacterSize(size);
    m_content.setLineSpacing(spacing);
}

void StatePanel::draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_title);
    target.draw(m_content);
}