#pragma once

struct Point
{
    int x;
    int y;
};

struct IntPair
{
    int first;
    int second;
};

inline const int kNull = -1;

inline const int kInfDist = 1000000000;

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

namespace MissionKind
{
    inline const int Representation = 0;
    inline const int Selection = 1;
    inline const int Route = 2;
    inline const int Order = 3;
    inline const int Assign = 4;
    inline const int Flow = 5;
}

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

namespace HudStatus
{
    inline const int Playing = 0;
    inline const int Won = 1;
    inline const int Lost = 2;
}

namespace StateConst
{
    inline const int Unvisited = 0;
    inline const int Visited = 1;
    inline const int Unset = -1;
}