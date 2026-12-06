#pragma once

// Read-only picture of an algorithm's progress, used by the GUI.
// Holds only public fields. Arrays are cleared with resetState.
//
// queue:  stored entries. Live entries are queue[queueHead .. size).
// stack:  stored entries. Live entries are stack[0 .. stackTop).
// Entries outside the live range are history and must not be shown as current.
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
    IntArray order;
    IntArray cutVertices;
    IntArray cutEdges;
    int queueHead;
    int stackTop;
    int current;
    int phase;
    int algorithm;
};

// Clears all arrays and sets the live counts, current, phase and algorithm to their empty values.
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
    s->order.clear();
    s->cutVertices.clear();
    s->cutEdges.clear();
    s->queueHead = 0;
    s->stackTop = 0;
    s->current = kNull;
    s->phase = kNull;
    s->algorithm = kNull;
}