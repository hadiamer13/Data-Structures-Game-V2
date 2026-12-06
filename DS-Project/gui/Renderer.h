#pragma once

#include <SFML/Graphics.hpp>

#include "../engine/Graph.h"
#include "../contracts/AlgoState.h"

class Renderer
{
public:
    Renderer();
    void setCanvas(sf::FloatRect bounds);
    void setGraph(const Graph* graph, const sf::Font* font);
    void setState(const AlgoState* state);
    void setSelection(int vertexId, int edgeId);
    void setCandidateEdges(const IntArray* edges);
    void draw(sf::RenderTarget& target) const;
    int pickVertex(sf::Vector2f point) const;
    int pickEdge(sf::Vector2f point) const;

    // Returns the screen position of a vertex's centre. The current graph must contain the vertex.
    sf::Vector2f vertexScreenPosition(int id) const
    {
        return vertexPosition(id);
    }

    // Returns the drawing canvas rectangle.
    sf::FloatRect canvasBounds() const
    {
        return m_canvas;
    }

private:
    sf::Vector2f vertexPosition(int id) const;
    void updateGraphTransform();
    bool contains(const IntArray* values, int value) const;
    sf::FloatRect m_canvas;
    const Graph* m_graph;
    const AlgoState* m_state;
    const IntArray* m_candidateEdges;
    mutable sf::Text m_edgeLabels[32];
    mutable sf::Text m_edgeStateLabels[32];
    mutable sf::Text m_vertexLabels[32];
    mutable sf::Text m_vertexStateLabels[32];
    int m_selectedVertex;
    int m_selectedEdge;
    sf::Vector2f m_graphMinimum;
    sf::Vector2f m_graphOffset;
    float m_graphScale;
};