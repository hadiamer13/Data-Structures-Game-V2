#include "./ResultScreen.h"

#include <string>

#include "../AppContext.h"
#include "../MissionCatalog.h"
#include "../TextFit.h"
#include "../Theme.h"
#include "../UIManager.h"

namespace
{
    std::string vertexList(const IntArray& values, const Graph* graph)
    {
        std::string text;
        for (int i = 0; i < values.size(); ++i)
        {
            if (!text.empty())
            {
                text += " -> ";
            }
            const GraphVertex* vertex = graph == nullptr ? nullptr : graph->vertexAt(values.get(i));
            text += vertex == nullptr ? std::to_string(values.get(i)) : vertex->label;
        }
        return text.empty() ? "No vertices recorded." : text;
    }

    std::string edgeList(const IntArray& values, const Graph* graph)
    {
        std::string text;
        for (int i = 0; i < values.size(); ++i)
        {
            if (!text.empty())
            {
                text += ", ";
            }
            const GraphEdge* edge = graph == nullptr ? nullptr : graph->edgeAt(values.get(i));
            if (edge == nullptr)
            {
                text += std::to_string(values.get(i));
            }
            else
            {
                text += graph->vertexAt(edge->from)->label + "-" +
                    graph->vertexAt(edge->to)->label;
            }
        }
        return text.empty() ? "No edges recorded." : text;
    }

    std::string visitedList(const IntArray& visited, const Graph* graph)
    {
        std::string text;
        for (int i = 0; i < visited.size(); ++i)
        {
            if (visited.get(i) != StateConst::Visited)
            {
                continue;
            }
            if (!text.empty())
            {
                text += " -> ";
            }
            const GraphVertex* vertex = graph == nullptr ? nullptr : graph->vertexAt(i);
            text += vertex == nullptr ? std::to_string(i) : vertex->label;
        }
        return text.empty() ? "No districts were visited." : text;
    }
}

ResultScreen::ResultScreen(AppContext* context)
    : m_context(context)
{
    m_background.setTexture(context->assets->campaignBackground());
    sf::Vector2u size = context->assets->campaignBackground().getSize();
    m_background.setScale(static_cast<float>(Theme::WindowWidth) / size.x,
        static_cast<float>(Theme::WindowHeight) / size.y);
    const MissionInfo* mission = MissionCatalog::missionAt(context->selectedMission);
    const LevelData* level = context->levels == nullptr ? nullptr :
        context->levels->levelAt(context->selectedMission);
    const GameSession* session = context->session;
    const AlgoResult* result = session == nullptr ? nullptr : &session->result();
    const Graph* graph = session == nullptr ? nullptr : session->graph();
    bool cleared = result != nullptr && result->valid;
    std::string id = level == nullptr ? mission->id : level->id;
    std::string title = level == nullptr ? mission->title : level->title;

    m_panel.setSize(sf::Vector2f(900.f, 420.f));
    m_panel.setPosition(190.f, 125.f);
    m_panel.setFillColor(Theme::Panel);
    m_panel.setOutlineColor(Theme::ButtonOutline);
    m_panel.setOutlineThickness(2.f);

    m_title.setFont(context->assets->font());
    m_title.setString(std::string(cleared ? "MISSION CLEARED  |  " : "MISSION FAILED  |  ") + id + " " + title);
    m_title.setCharacterSize(31);
    m_title.setFillColor(Theme::Accent);
    m_title.setOutlineColor(sf::Color(0, 0, 0, 190));
    m_title.setOutlineThickness(2.f);
    m_title.setPosition(245.f, 165.f);

    m_outcome.setFont(context->assets->font());
    m_outcome.setString(session == nullptr ? "No game session is available." : session->message());
    m_outcome.setCharacterSize(20);
    m_outcome.setFillColor(Theme::Current);
    m_outcome.setPosition(245.f, 235.f);

    m_stars.setFont(context->assets->font());
    m_stars.setString("Stars: " + std::to_string(session == nullptr ? 0 : session->stars()) +
        " / 3  |  Heat: " + std::to_string(session == nullptr ? 0 : session->heat()) +
        "  |  Mistakes: " + std::to_string(session == nullptr ? 0 : session->mistakes()));
    m_stars.setCharacterSize(20);
    m_stars.setFillColor(Theme::Text);
    m_stars.setPosition(245.f, 315.f);

    std::string reference = "Result: ";
    if (result != nullptr)
    {
        if (result->negativeCycle)
        {
            reference += "A source-reachable negative cycle was detected.";
        }
        else if (result->order.size() > 0)
        {
            reference += vertexList(result->order, graph);
        }
        else if (level != nullptr && level->kind == MissionKind::Representation)
        {
            reference += "Graph representations reviewed.";
        }
        else if (level != nullptr && level->algorithm == AlgoName::Traversal && session != nullptr)
        {
            reference += "Visited districts: " + visitedList(session->state().visited, graph);
        }
        else if (result->cutVertices.size() > 0 || result->cutEdges.size() > 0)
        {
            reference += "Critical districts: " + vertexList(result->cutVertices, graph) +
                " | Bridges: " + edgeList(result->cutEdges, graph);
        }
        else if (result->flowValue != kNull)
        {
            reference += "Maximum flow " + std::to_string(result->flowValue);
        }
        else if (result->edges.size() > 0)
        {
            reference += edgeList(result->edges, graph);
        }
        else if (result->colors.size() > 0)
        {
            reference += "District groups were validated.";
        }
        else
        {
            reference += "Algorithm result validated.";
        }
        if (result->cost != kNull)
        {
            reference += "  Cost: " + std::to_string(result->cost);
        }
    }
    m_reference.setFont(context->assets->font());
    m_reference.setString(reference);
    m_reference.setCharacterSize(17);
    m_reference.setFillColor(Theme::Muted);
    m_reference.setPosition(245.f, 370.f);

    unsigned glossarySize = 15;
    float glossarySpacing = 1.f;
    std::string glossary = "Stars: 3 is perfect; fewer for extra mistakes or a longer route.\n"
        "Heat: route cost so far plus penalties for wrong choices.\n"
        "Mistakes: wrong clicks made during the level.";
    m_glossary.setFont(context->assets->font());
    m_glossary.setString(TextFit::fit(context->assets->font(), glossary, 15, 9,
        800.f, 70.f, 1.f, &glossarySize, &glossarySpacing));
    m_glossary.setCharacterSize(glossarySize);
    m_glossary.setLineSpacing(glossarySpacing);
    m_glossary.setFillColor(Theme::Muted);
    m_glossary.setPosition(245.f, 410.f);

    m_retry.init(context->assets->font(), "REPLAY LEVEL", sf::Vector2f(560.f, 585.f),
        sf::Vector2f(220.f, 50.f), onRetry, this);
    m_retry.setFrame(&context->assets->buttonFrame());
    m_campaign.init(context->assets->font(), "CAMPAIGN", sf::Vector2f(820.f, 585.f),
        sf::Vector2f(220.f, 50.f), onCampaign, this);
    m_campaign.setFrame(&context->assets->buttonFrame());
}

void ResultScreen::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        onRetry(this);
        return;
    }
    m_retry.handleEvent(event, *m_context->window);
    m_campaign.handleEvent(event, *m_context->window);
}

void ResultScreen::update(float dt)
{
    m_retry.update(dt);
    m_campaign.update(dt);
}

void ResultScreen::draw(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(m_panel);
    window.draw(m_title);
    window.draw(m_outcome);
    window.draw(m_stars);
    window.draw(m_reference);
    window.draw(m_glossary);
    m_retry.draw(window);
    m_campaign.draw(window);
}

void ResultScreen::onRetry(void* context)
{
    ResultScreen* screen = static_cast<ResultScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Level);
}

void ResultScreen::onCampaign(void* context)
{
    ResultScreen* screen = static_cast<ResultScreen*>(context);
    screen->m_context->requestScreen(screen->m_context->uiManager, ScreenId::Campaign);
}