#include "./EventText.h"

namespace
{
    std::string vertexName(const Graph* graph, int id)
    {
        const GraphVertex* vertex = graph == nullptr ? nullptr : graph->vertexAt(id);
        return vertex == nullptr ? std::to_string(id) : vertex->label;
    }

    std::string edgeName(const Graph* graph, int id)
    {
        if (graph == nullptr || graph->edgeAt(id) == nullptr)
        {
            return std::to_string(id);
        }
        const GraphEdge* edge = graph->edgeAt(id);
        return vertexName(graph, edge->from) + " - " + vertexName(graph, edge->to);
    }
}

std::string describeEventText(const AlgoEvent& event, const Graph* graph)
{
    if (event.type == EventType::VISIT)
    {
        return "Visit " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::CHOOSE)
    {
        return "Choose " + (event.edge == kNull ? vertexName(graph, event.vertex) : edgeName(graph, event.edge));
    }
    if (event.type == EventType::RELAX)
    {
        return "Relax " + edgeName(graph, event.edge) + ": " + std::to_string(event.value) +
            " -> " + std::to_string(event.aux);
    }
    if (event.type == EventType::SETTLE)
    {
        return "Settle " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::PUSH)
    {
        return "Push " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::POP)
    {
        return "Pop " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::COLOR)
    {
        return "Colour " + vertexName(graph, event.vertex) + " with " + std::to_string(event.value);
    }
    if (event.type == EventType::CONFLICT)
    {
        return "Colour conflict on edge " + edgeName(graph, event.edge);
    }
    if (event.type == EventType::ACCEPT_EDGE)
    {
        return "Accept edge " + edgeName(graph, event.edge);
    }
    if (event.type == EventType::REJECT_EDGE)
    {
        return "Reject edge " + edgeName(graph, event.edge);
    }
    if (event.type == EventType::UNION)
    {
        return "Union components containing " + vertexName(graph, event.vertex) + " and " +
            vertexName(graph, event.other);
    }
    if (event.type == EventType::NEG_CYCLE)
    {
        return "Reachable negative cycle detected";
    }
    if (event.type == EventType::CYCLE_FOUND)
    {
        return "Cycle found";
    }
    if (event.type == EventType::LOWLINK_UPDATE)
    {
        return "Update low-link value for " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::CUT_FOUND)
    {
        if (event.edge != kNull)
        {
            return "Bridge found: " + edgeName(graph, event.edge);
        }
        return "Articulation point found: " + vertexName(graph, event.vertex);
    }
    if (event.type == EventType::PASS_START)
    {
        return "Start pass " + std::to_string(event.value);
    }
    if (event.type == EventType::PASS_END)
    {
        return "End pass " + std::to_string(event.value);
    }
    if (event.type == EventType::PUSH_FLOW)
    {
        return "Push flow " + std::to_string(event.value) + " on " + edgeName(graph, event.edge);
    }
    if (event.type == EventType::AUGMENT_PATH)
    {
        return "Augment path " + vertexName(graph, event.vertex) + " to " +
            vertexName(graph, event.other) + ", bottleneck " + std::to_string(event.value);
    }
    if (event.type == EventType::MIN_CUT)
    {
        return "Demo minimum-cut capacity: " + std::to_string(event.value);
    }
    if (event.type == EventType::ORDER_EMIT)
    {
        return "Emit " + vertexName(graph, event.vertex) + " in the order";
    }
    if (event.type == EventType::DONE)
    {
        return "Demo playback complete";
    }
    return "Algorithm event " + std::to_string(event.type);
}
