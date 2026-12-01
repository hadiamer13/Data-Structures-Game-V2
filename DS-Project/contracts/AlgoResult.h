#pragma once

// Final output of an algorithm run, checked by Validator.
#include "Types.h"
#include "Containers.h"

// Reason codes explaining an algorithm result.
namespace Reason
{
    inline const int None = 0;
    inline const int Ok = 1;
    inline const int Disconnected = 2;
    inline const int NegativeEdge = 3;
    inline const int NegativeCycle = 4;
    inline const int NotDag = 5;
    inline const int NotBipartite = 6;
    inline const int InvalidInput = 7;
}

struct AlgoResult
{
    int cost;
    IntArray edges;
    IntArray order;
    IntArray colors;
    IntArray cutVertices;
    IntArray cutEdges;
    int flowValue;
    bool valid;
    bool negativeCycle;
    int reason;
};

// Clears all arrays and resets scalar fields to kNull, false, or Reason::None.
inline void resetResult(AlgoResult* r)
{
    r->cost = kNull;
    r->edges.clear();
    r->order.clear();
    r->colors.clear();
    r->cutVertices.clear();
    r->cutEdges.clear();
    r->flowValue = kNull;
    r->valid = false;
    r->negativeCycle = false;
    r->reason = Reason::None;
}