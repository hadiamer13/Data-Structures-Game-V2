#pragma once

// One step record written by an algorithm into an AlgoEventArray log.
// Field meanings depend on the event type:
//   RELAX:       edge = edge id, value = old dist, aux = new dist, vertex = edge's target
//   CHOOSE:      vertex = chosen vertex
//   PUSH_FLOW:   edge = edge id, value = amount pushed
// Unused fields are set to kNull.
#include "Types.h"

struct AlgoEvent
{
    int type;
    int vertex;
    int edge;
    int other;
    int value;
    int aux;
};

// Event type constants written into AlgoEvent::type.
namespace EventType
{
    inline const int VISIT = 0;
    inline const int CHOOSE = 1;
    inline const int RELAX = 2;
    inline const int SETTLE = 3;
    inline const int PUSH = 4;
    inline const int POP = 5;
    inline const int COLOR = 6;
    inline const int CONFLICT = 7;
    inline const int PASS_START = 8;
    inline const int PASS_END = 9;
    inline const int ACCEPT_EDGE = 10;
    inline const int REJECT_EDGE = 11;
    inline const int UNION = 12;
    inline const int NEG_CYCLE = 13;
    inline const int ORDER_EMIT = 14;
    inline const int CYCLE_FOUND = 15;
    inline const int LOWLINK_UPDATE = 16;
    inline const int CUT_FOUND = 17;
    inline const int AUGMENT_PATH = 18;
    inline const int PUSH_FLOW = 19;
    inline const int MIN_CUT = 20;
    inline const int DONE = 21;
}

// Builds an event with all six fields set. Pass kNull for fields that are not used.
inline AlgoEvent makeEvent(int type, int vertex, int edge, int other, int value, int aux)
{
    AlgoEvent ev;
    ev.type = type;
    ev.vertex = vertex;
    ev.edge = edge;
    ev.other = other;
    ev.value = value;
    ev.aux = aux;
    return ev;
}