#pragma once

// Read-only picture of an algorithm's progress, used by the GUI.
// Holds only public fields. Arrays are cleared with resetState.
#include "Types.h"
#include "Containers.h"

struct AlgoState
{
    IntArray queue;
    IntArray stack;
    IntArray visited;
    IntArray dist;
    IntArray parent;
    IntArray color;
    IntArray frontier;
    IntArray acceptedEdges;
    IntArray flowPerEdge;
    int current;
    int phase;
    int algorithm;
};

// Clears all arrays and sets current, phase and algorithm to kNull.
inline void resetState(AlgoState* s)
{
    s->queue.clear();
    s->stack.clear();
    s->visited.clear();
    s->dist.clear();
    s->parent.clear();
    s->color.clear();
    s->frontier.clear();
    s->acceptedEdges.clear();
    s->flowPerEdge.clear();
    s->current = kNull;
    s->phase = kNull;
    s->algorithm = kNull;
}