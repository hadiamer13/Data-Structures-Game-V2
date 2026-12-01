#pragma once

// One player input, sent from the GUI to GameSession::apply.
// kind is an ActionKind value from Types.h.
// choice is the chosen vertex, edge or colour id. Unused fields are kNull.
#include "Types.h"

struct PlayerAction
{
    int kind;
    int vertex;
    int edge;
    int choice;
};