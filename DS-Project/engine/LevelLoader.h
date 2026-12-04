#pragma once

// Loads levels from JSON text or files into LevelData with owned Graphs.
// Single-level loading expects a JSON object. Array loading (act files) expects a JSON array of level objects.
// Name-to-kind and name-to-algorithm mapping happens here, so the rest of the engine uses int constants.

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"

// One loaded level. The graph pointer is owned and must be released with LevelLoader::freeLevel
// or LevelLoader::freeLevelArray.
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
    // Parses one level object from JSON text into out. On failure returns false, fills *errorOut
    // (if not null), and leaves out->graph as nullptr.
    bool loadFromText(const std::string& jsonText, LevelData* out, std::string* errorOut);

    // Reads the file at path and parses one level object. Returns false if the file cannot be read.
    bool loadFromFile(const std::string& path, LevelData* out, std::string* errorOut);

    // Deletes the graph owned by the level and sets level->graph to nullptr.
    void freeLevel(LevelData* level);

    // Parses a JSON array of level objects. On success *outLevels is a new[] array of *outCount levels.
    // The caller releases it with freeLevelArray.
    bool loadArrayFromText(const std::string& jsonText, LevelData** outLevels, int* outCount, std::string* errorOut);

    // Reads the file at path and parses it as a JSON array of level objects.
    bool loadArrayFromFile(const std::string& path, LevelData** outLevels, int* outCount, std::string* errorOut);

    // Deletes every graph in the array (nullptr graphs are skipped) and then the array itself.
    void freeLevelArray(LevelData* levels, int count);
};