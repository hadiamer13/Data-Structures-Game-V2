#pragma once

#include <string>

#include "../contracts/AlgoEvent.h"
#include "../engine/Graph.h"

std::string describeEventText(const AlgoEvent& event, const Graph* graph);
