#include "./HowToPlay.h"

namespace
{
    const HowToPlayStep kSteps11[] =
    {
        { "The graph", "Districts are vertices and streets are edges.", HighlightKind::Vertex, 0 },
        { "Three views", "The three panels on the right show the same graph as an adjacency list, adjacency matrix and edge list.", HighlightKind::StatePanel, 0 },
        { "Read the views", "Read them to answer questions about neighbours and degrees.", HighlightKind::StatePanel, 0 },
        { "Finish", "Press Run to complete the level after reading.", HighlightKind::Run, 0 }
    };

    const HowToPlayStep kSteps12[] =
    {
        { "Start at the Vault", "The search begins at the Vault.", HighlightKind::Vertex, 0 },
        { "Choices", "Blue districts are the choices to visit next.", HighlightKind::Vertex, HowToTarget::FirstFrontier },
        { "Choose or step", "Click one, or press Step to let BFS pick the next one.", HighlightKind::Step, 0 },
        { "Compare DFS", "Press D to switch to DFS and compare.", HighlightKind::Message, 0 },
        { "Finish", "Visit every district that can be reached.", HighlightKind::Hud, 0 }
    };

    const HowToPlayStep kSteps21[] =
    {
        { "Street costs", "The number on each street is its travel cost.", HighlightKind::Canvas, 0 },
        { "Best known distance", "Each district shows its best known distance so far.", HighlightKind::StatePanel, 0 },
        { "Settle the closest", "Click the blue district with the smallest distance to settle it.", HighlightKind::Vertex, HowToTarget::FirstFrontier },
        { "Settled is final", "Settled districts never change again.", HighlightKind::Message, 0 },
        { "Reach the Airfield", "Reach the Airfield with the smallest total cost.", HighlightKind::Vertex, 5 }
    };

    const HowToPlayStep kSteps22[] =
    {
        { "One street at a time", "Bellman-Ford works one street at a time.", HighlightKind::Canvas, 0 },
        { "Negative streets", "A street can have a negative cost (a bonus).", HighlightKind::Canvas, 0 },
        { "Step through", "Press Step to try to improve the distance through each street.", HighlightKind::Step, 0 },
        { "Negative cycle", "If a loop keeps reducing the cost forever, you have found a negative cycle.", HighlightKind::EventLog, 0 },
        { "Reach the Airfield", "Reach the Airfield cheaply.", HighlightKind::Vertex, 3 }
    };

    const HowToPlayStep kSteps31[] =
    {
        { "Cheapest first", "Connect every district with the cheapest streets.", HighlightKind::Canvas, 0 },
        { "Valid choices", "Blue streets are the cheapest valid choices.", HighlightKind::Canvas, 0 },
        { "Accept one", "Click one to accept it.", HighlightKind::Canvas, 0 },
        { "Loops are rejected", "Red or grey streets that would close a loop are rejected.", HighlightKind::EventLog, 0 },
        { "Enough streets", "Accept exactly enough streets to connect everything.", HighlightKind::Hud, 0 }
    };

    const HowToPlayStep kSteps32[] =
    {
        { "Start from the Vault", "Grow one connected tree from the Vault.", HighlightKind::Vertex, 0 },
        { "Crossing streets", "Blue streets cross from the tree to a new district.", HighlightKind::Canvas, 0 },
        { "Add the cheapest", "Click the cheapest blue street to add its district.", HighlightKind::Canvas, 0 },
        { "Repeat", "Repeat until every district is in the tree.", HighlightKind::StatePanel, 0 }
    };

    const HowToPlayStep kSteps41[] =
    {
        { "Arrows point forward", "Arrows point from one task to the next.", HighlightKind::Canvas, 0 },
        { "Ready districts", "A district is ready only when everything pointing into it is already placed. The queue lists the ready ones.", HighlightKind::StatePanel, 0 },
        { "Place the next", "Press Step to place the next ready district in the order.", HighlightKind::Step, 0 },
        { "Stuck?", "If the order gets stuck, the streets form a loop and no valid schedule exists.", HighlightKind::Message, 0 }
    };

    const HowToPlayStep kSteps42[] =
    {
        { "Two colours", "Give each district one of two colours so that no street joins two of the same colour.", HighlightKind::Canvas, 0 },
        { "Colour one", "Press Step to colour the next district.", HighlightKind::Step, 0 },
        { "Conflicts", "If a street joins two districts with the same colour, the level shows the conflict and the graph is not two-colourable.", HighlightKind::Message, 0 }
    };

    const HowToPlayStep kSteps51[] =
    {
        { "Critical points", "A critical district or street is one whose removal splits the city into more parts.", HighlightKind::Canvas, 0 },
        { "Scan the streets", "Press Step to scan the streets.", HighlightKind::Step, 0 },
        { "Click only if asked", "Click a district or street only if the level asks you to choose.", HighlightKind::Canvas, 0 },
        { "Find them all", "Find every critical district and street.", HighlightKind::EventLog, 0 }
    };

    const HowToPlayStep kSteps52[] =
    {
        { "Capacities", "Each street has a capacity: the most it can carry.", HighlightKind::Canvas, 0 },
        { "Find a route", "Press Step to find a route with spare capacity from the Vault to the Airfield.", HighlightKind::Step, 0 },
        { "Push flow", "Flow goes along that route until one of its streets is full.", HighlightKind::EventLog, 0 },
        { "Minimum cut", "When no route is left, the total flow equals the smallest set of streets that cut the city.", HighlightKind::Message, 0 }
    };

    struct StepList
    {
        const HowToPlayStep* steps;
        int count;
    };

    // Index order matches MissionCatalog: 1.1, 1.2, 2.1, 2.2, 3.1, 3.2, 4.1, 4.2, 5.1, 5.2.
    const StepList kLists[10] =
    {
        { kSteps11, static_cast<int>(sizeof(kSteps11) / sizeof(kSteps11[0])) },
        { kSteps12, static_cast<int>(sizeof(kSteps12) / sizeof(kSteps12[0])) },
        { kSteps21, static_cast<int>(sizeof(kSteps21) / sizeof(kSteps21[0])) },
        { kSteps22, static_cast<int>(sizeof(kSteps22) / sizeof(kSteps22[0])) },
        { kSteps31, static_cast<int>(sizeof(kSteps31) / sizeof(kSteps31[0])) },
        { kSteps32, static_cast<int>(sizeof(kSteps32) / sizeof(kSteps32[0])) },
        { kSteps41, static_cast<int>(sizeof(kSteps41) / sizeof(kSteps41[0])) },
        { kSteps42, static_cast<int>(sizeof(kSteps42) / sizeof(kSteps42[0])) },
        { kSteps51, static_cast<int>(sizeof(kSteps51) / sizeof(kSteps51[0])) },
        { kSteps52, static_cast<int>(sizeof(kSteps52) / sizeof(kSteps52[0])) }
    };
}

int HowToPlay::stepCount(int mission)
{
    if (mission < 0 || mission >= 10)
    {
        return 0;
    }
    return kLists[mission].count;
}

const HowToPlayStep* HowToPlay::stepAt(int mission, int index)
{
    if (mission < 0 || mission >= 10)
    {
        return nullptr;
    }
    if (index < 0 || index >= kLists[mission].count)
    {
        return nullptr;
    }
    return &kLists[mission].steps[index];
}