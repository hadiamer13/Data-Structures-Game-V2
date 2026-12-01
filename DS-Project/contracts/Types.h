#pragma once

// Shared plain-data types and int constants for the whole project.
// Frozen contract: do not rename or reorder values.

// Integer point used for fixed vertex coordinates from the level file.
struct Point
{
    int x;
    int y;
};

// Own replacement for std::pair.
struct IntPair
{
    int first;
    int second;
};

// "No value" sentinel for ids, parents and indices.
inline const int kNull = -1;

// Distance used for unreached vertices.
inline const int kInfDist = 1000000000;

// Algorithm identifiers.
namespace AlgoName
{
    inline const int Traversal = 0;
    inline const int Dijkstra = 1;
    inline const int BellmanFord = 2;
    inline const int Kruskal = 3;
    inline const int Prim = 4;
    inline const int Kahn = 5;
    inline const int Bipartite = 6;
    inline const int CutVertices = 7;
    inline const int EdmondsKarp = 8;
}

// Kinds of campaign missions.
namespace MissionKind
{
    inline const int Representation = 0;
    inline const int Selection = 1;
    inline const int Route = 2;
    inline const int Order = 3;
    inline const int Assign = 4;
    inline const int Flow = 5;
}

// Kinds of player actions sent to GameSession.
namespace ActionKind
{
    inline const int Choose = 0;
    inline const int Step = 1;
    inline const int Run = 2;
    inline const int Restart = 3;
    inline const int SelectVertex = 4;
    inline const int SelectEdge = 5;
    inline const int Hint = 6;
}

// Level outcome status shown in the HUD.
namespace HudStatus
{
    inline const int Playing = 0;
    inline const int Won = 1;
    inline const int Lost = 2;
}

// General state constants.
namespace StateConst
{
    inline const int Unvisited = 0;
    inline const int Visited = 1;
    inline const int Unset = -1;
}