#pragma once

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