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
    void draw(sf::RenderTarget& target) const;
    int pickVertex(sf::Vector2f point) const;
    int pickEdge(sf::Vector2f point) const;

private:
    sf::Vector2f vertexPosition(int id) const;
    void updateGraphTransform();
    bool contains(const IntArray* values, int value) const;
    sf::FloatRect m_canvas;
    const Graph* m_graph;
    const AlgoState* m_state;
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
