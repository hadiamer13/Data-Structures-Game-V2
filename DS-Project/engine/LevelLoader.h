#pragma once

// Loads one level from JSON text or a file into a LevelData with an owned Graph.
// Mapping of names to kinds and algorithms is done here, so the rest of the engine uses int constants.

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"

// One loaded level. The graph pointer is owned and must be released with LevelLoader::freeLevel.
struct LevelData
{
    std::string id;
    std::string title;
    int kind;
    int algorithm;
    int source;
    int target;
    int mistakePenalty;
    int expectedCost;
    bool directed;
    Graph* graph;
};

class LevelLoader
{
public:
    // Parses JSON text into out. On failure returns false, sets *errorOut (if not null),
    // and leaves out->graph as nullptr.
    bool loadFromText(const std::string& jsonText, LevelData* out, std::string* errorOut);

    // Reads the file at path and calls loadFromText. Returns false with an error if the file cannot be read.
    bool loadFromFile(const std::string& path, LevelData* out, std::string* errorOut);

    // Deletes the graph owned by the level and sets level->graph to nullptr.
    void freeLevel(LevelData* level);
};