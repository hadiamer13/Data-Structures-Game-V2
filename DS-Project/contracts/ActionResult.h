#pragma once

// Result of one GameSession::apply call, returned to the GUI.
// The events pointer is NOT owned. It points to the session's log.
#include "Types.h"
#include "AlgoEventArray.h"

struct ActionResult
{
    bool accepted;
    int hudStatus;
    int heat;
    int mistakes;
    int stars;
    AlgoEventArray* events;
};