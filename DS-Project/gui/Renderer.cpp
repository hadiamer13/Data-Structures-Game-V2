#include "./Renderer.h"

#include <cmath>

#include "./Theme.h"

Renderer::Renderer()
    : m_graph(nullptr), m_state(nullptr), m_candidateEdges(nullptr),
    m_selectedVertex(-1), m_selectedEdge(-1),
    m_graphMinimum(0.f, 0.f), m_graphOffset(0.f, 0.f), m_graphScale(1.f)
{
    m_canvas = sf::FloatRect(40.f, 120.f, 760.f, 450.f);
}

void Renderer::setCanvas(sf::FloatRect bounds)
{
    m_canvas = bounds;
    updateGraphTransform();
}

void Renderer::setGraph(const Graph* graph, const sf::Font* font)
{
    m_graph = graph;
    m_state = nullptr;
    updateGraphTransform();
    if (graph == nullptr || font == nullptr)
    {
        return;
    }
    int edgeCount = graph->edgeCount();
    if (edgeCount > 32)
    {
        edgeCount = 32;
    }
    for (int i = 0; i < edgeCount; ++i)
    {
        const GraphEdge* edge = graph->edgeAt(i);
        m_edgeLabels[i].setFont(*font);
        m_edgeLabels[i].setString(std::to_string(edge->weight));
        m_edgeLabels[i].setCharacterSize(15);
        m_edgeLabels[i].setFillColor(Theme::Text);
        m_edgeStateLabels[i].setFont(*font);
        m_edgeStateLabels[i].setCharacterSize(11);
        m_edgeStateLabels[i].setFillColor(Theme::Muted);
    }
    int vertexCount = graph->vertexCount();
    if (vertexCount > 32)
    {
        vertexCount = 32;
    }
    for (int i = 0; i < vertexCount; ++i)
    {
        const GraphVertex* vertex = graph->vertexAt(i);
        m_vertexLabels[i].setFont(*font);
        m_vertexLabels[i].setString(vertex->label);
        m_vertexLabels[i].setCharacterSize(15);
        m_vertexLabels[i].setFillColor(sf::Color::Black);
        m_vertexStateLabels[i].setFont(*font);
        m_vertexStateLabels[i].setCharacterSize(10);
        m_vertexStateLabels[i].setFillColor(Theme::Text);
    }
}

void Renderer::setState(const AlgoState* state)
{
    m_state = state;
    for (int i = 0; m_graph != nullptr && i < m_graph->edgeCount() && i < 32; ++i)
    {
        if (m_selectedEdge == i)
        {
            m_edgeStateLabels[i].setString("SELECTED");
            m_edgeStateLabels[i].setFillColor(Theme::Current);
        }
        else if (contains(state == nullptr ? nullptr : &state->acceptedEdges, i))
        {
            m_edgeStateLabels[i].setString("ACCEPTED");
            m_edgeStateLabels[i].setFillColor(Theme::Accepted);
        }
        else if (state != nullptr && state->current == i)
        {
            m_edgeStateLabels[i].setString("CURRENT");
            m_edgeStateLabels[i].setFillColor(Theme::Current);
        }
        else if (contains(m_candidateEdges, i))
        {
            m_edgeStateLabels[i].setString("FRONTIER");
            m_edgeStateLabels[i].setFillColor(Theme::Frontier);
        }
        else
        {
            m_edgeStateLabels[i].setString("EDGE");
            m_edgeStateLabels[i].setFillColor(Theme::Muted);
        }
    }
    for (int i = 0; m_graph != nullptr && i < m_graph->vertexCount() && i < 32; ++i)
    {
        if (m_selectedVertex == i)
        {
            m_vertexStateLabels[i].setString("SELECTED");
            m_vertexStateLabels[i].setFillColor(Theme::Current);
        }
        else if (state != nullptr && state->current == i)
        {
            m_vertexStateLabels[i].setString("CURRENT");
            m_vertexStateLabels[i].setFillColor(Theme::Current);
        }
        else if (state != nullptr && contains(&state->frontier, i))
        {
            m_vertexStateLabels[i].setString("FRONTIER");
            m_vertexStateLabels[i].setFillColor(Theme::Frontier);
        }
        else if (state != nullptr && state->visited.get(i) == 1)
        {
            m_vertexStateLabels[i].setString("VISITED");
            m_vertexStateLabels[i].setFillColor(Theme::Visited);
        }
        else
        {
            m_vertexStateLabels[i].setString("UNUSED");
            m_vertexStateLabels[i].setFillColor(Theme::Muted);
        }
    }
}

void Renderer::setSelection(int vertexId, int edgeId)
{
    m_selectedVertex = vertexId;
    m_selectedEdge = edgeId;
    setState(m_state);
}

void Renderer::setCandidateEdges(const IntArray* edges)
{
    m_candidateEdges = edges;
    setState(m_state);
}

void Renderer::draw(sf::RenderTarget& target) const
{
    sf::RectangleShape board(sf::Vector2f(m_canvas.width, m_canvas.height));
    board.setPosition(m_canvas.left, m_canvas.top);
    board.setFillColor(sf::Color(18, 18, 22, 230));
    board.setOutlineColor(Theme::PanelLine);
    board.setOutlineThickness(2.f);
    target.draw(board);
    if (m_graph == nullptr)
    {
        return;
    }

    for (int i = 0; i < m_graph->edgeCount() && i < 32; ++i)
    {
        const GraphEdge* edge = m_graph->edgeAt(i);
        sf::Vector2f from = vertexPosition(edge->from);
        sf::Vector2f to = vertexPosition(edge->to);

        // Grey is the default. Blue marks a choice the player may click. Green marks an accepted street.
        sf::Color color = Theme::Neutral;
        if (contains(m_candidateEdges, i))
        {
            color = Theme::Frontier;
        }
        if (contains(m_state == nullptr ? nullptr : &m_state->acceptedEdges, i))
        {
            color = Theme::Accepted;
        }
        if (m_state != nullptr && m_state->current == i)
        {
            color = Theme::Current;
        }

        sf::Vertex line[2] = { sf::Vertex(from, color), sf::Vertex(to, color) };
        target.draw(line, 2, sf::Lines);
        if (contains(m_candidateEdges, i))
        {
            // A second line one pixel away makes candidate streets easier to see than grey.
            sf::Vertex thick[2] =
            {
                sf::Vertex(sf::Vector2f(from.x + 1.f, from.y + 1.f), color),
                sf::Vertex(sf::Vector2f(to.x + 1.f, to.y + 1.f), color)
            };
            target.draw(thick, 2, sf::Lines);
        }

        sf::Vector2f middle((from.x + to.x) * 0.5f, (from.y + to.y) * 0.5f);
        m_edgeLabels[i].setPosition(middle.x + 5.f, middle.y - 18.f);
        target.draw(m_edgeLabels[i]);
        m_edgeStateLabels[i].setPosition(middle.x + 5.f, middle.y + 1.f);
        target.draw(m_edgeStateLabels[i]);
        if (edge->directed)
        {
            sf::ConvexShape arrow(3);
            arrow.setPoint(0, sf::Vector2f(0.f, 0.f));
            arrow.setPoint(1, sf::Vector2f(-12.f, -6.f));
            arrow.setPoint(2, sf::Vector2f(-12.f, 6.f));
            arrow.setFillColor(color);
            arrow.setPosition(to.x - (to.x - from.x) * 0.12f,
                to.y - (to.y - from.y) * 0.12f);
            arrow.setRotation(std::atan2(to.y - from.y, to.x - from.x) * 57.29578f);
            target.draw(arrow);
        }
    }

    for (int i = 0; i < m_graph->vertexCount() && i < 32; ++i)
    {
        sf::CircleShape node(23.f);
        node.setOrigin(23.f, 23.f);
        node.setPosition(vertexPosition(i));
        node.setFillColor(Theme::Neutral);
        if (m_state != nullptr && m_state->visited.get(i) == 1)
        {
            node.setFillColor(Theme::Visited);
        }
        if (m_state != nullptr && contains(&m_state->frontier, i))
        {
            node.setFillColor(Theme::Frontier);
        }
        if (m_state != nullptr && m_state->current == i)
        {
            node.setFillColor(Theme::Current);
        }
        node.setOutlineColor(Theme::Text);
        node.setOutlineThickness(2.f);
        target.draw(node);
        sf::FloatRect bounds = m_vertexLabels[i].getLocalBounds();
        m_vertexLabels[i].setOrigin(bounds.left + bounds.width * 0.5f,
            bounds.top + bounds.height * 0.5f);
        m_vertexLabels[i].setPosition(vertexPosition(i));
        target.draw(m_vertexLabels[i]);
        m_vertexStateLabels[i].setPosition(vertexPosition(i).x + 22.f,
            vertexPosition(i).y - 28.f);
        target.draw(m_vertexStateLabels[i]);
    }
}

int Renderer::pickVertex(sf::Vector2f point) const
{
    if (m_graph == nullptr)
    {
        return -1;
    }
    for (int i = 0; i < m_graph->vertexCount() && i < 32; ++i)
    {
        sf::Vector2f position = vertexPosition(i);
        float dx = point.x - position.x;
        float dy = point.y - position.y;
        if (dx * dx + dy * dy <= 30.f * 30.f)
        {
            return i;
        }
    }
    return -1;
}

int Renderer::pickEdge(sf::Vector2f point) const
{
    if (m_graph == nullptr)
    {
        return -1;
    }
    for (int i = 0; i < m_graph->edgeCount() && i < 32; ++i)
    {
        const GraphEdge* edge = m_graph->edgeAt(i);
        sf::Vector2f a = vertexPosition(edge->from);
        sf::Vector2f b = vertexPosition(edge->to);
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float lengthSquared = dx * dx + dy * dy;
        if (lengthSquared == 0.f)
        {
            continue;
        }
        float t = ((point.x - a.x) * dx + (point.y - a.y) * dy) / lengthSquared;
        if (t < 0.f)
        {
            t = 0.f;
        }
        if (t > 1.f)
        {
            t = 1.f;
        }
        float px = a.x + t * dx;
        float py = a.y + t * dy;
        float ex = point.x - px;
        float ey = point.y - py;
        if (ex * ex + ey * ey <= 100.f)
        {
            return i;
        }
    }
    return -1;
}

sf::Vector2f Renderer::vertexPosition(int id) const
{
    const GraphVertex* vertex = m_graph->vertexAt(id);
    return sf::Vector2f(m_graphOffset.x +
        (static_cast<float>(vertex->x) - m_graphMinimum.x) * m_graphScale,
        m_graphOffset.y +
        (static_cast<float>(vertex->y) - m_graphMinimum.y) * m_graphScale);
}

void Renderer::updateGraphTransform()
{
    if (m_graph == nullptr || m_graph->vertexCount() <= 0)
    {
        return;
    }

    float minimumX = static_cast<float>(m_graph->vertexAt(0)->x);
    float maximumX = minimumX;
    float minimumY = static_cast<float>(m_graph->vertexAt(0)->y);
    float maximumY = minimumY;
    for (int i = 1; i < m_graph->vertexCount(); ++i)
    {
        const GraphVertex* vertex = m_graph->vertexAt(i);
        if (vertex->x < minimumX) minimumX = static_cast<float>(vertex->x);
        if (vertex->x > maximumX) maximumX = static_cast<float>(vertex->x);
        if (vertex->y < minimumY) minimumY = static_cast<float>(vertex->y);
        if (vertex->y > maximumY) maximumY = static_cast<float>(vertex->y);
    }

    // Reserve space for node circles, edge labels and status tags.
    const float left = m_canvas.left + 42.f;
    const float right = m_canvas.left + m_canvas.width - 92.f;
    const float top = m_canvas.top + 48.f;
    const float bottom = m_canvas.top + m_canvas.height - 55.f;
    float graphWidth = maximumX - minimumX;
    float graphHeight = maximumY - minimumY;
    float availableWidth = right - left;
    float availableHeight = bottom - top;
    float scaleX = graphWidth > 0.f ? availableWidth / graphWidth : 1.f;
    float scaleY = graphHeight > 0.f ? availableHeight / graphHeight : 1.f;
    m_graphScale = scaleX < scaleY ? scaleX : scaleY;
    if (graphWidth == 0.f && graphHeight == 0.f)
    {
        m_graphScale = 1.f;
    }
    float fittedWidth = graphWidth * m_graphScale;
    float fittedHeight = graphHeight * m_graphScale;
    m_graphMinimum = sf::Vector2f(minimumX, minimumY);
    m_graphOffset = sf::Vector2f(left + (availableWidth - fittedWidth) * 0.5f,
        top + (availableHeight - fittedHeight) * 0.5f);
}

bool Renderer::contains(const IntArray* values, int value) const
{
    if (values == nullptr)
    {
        return false;
    }
    for (int i = 0; i < values->size(); ++i)
    {
        if (values->get(i) == value)
        {
            return true;
        }
    }
    return false;
}