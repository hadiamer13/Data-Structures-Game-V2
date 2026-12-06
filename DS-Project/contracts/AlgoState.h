#pragma once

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