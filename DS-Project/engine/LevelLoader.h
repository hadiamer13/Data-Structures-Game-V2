#pragma once

// Loads levels from JSON text or files into LevelData with owned Graphs.
// Single-level loading expects a JSON object. Array loading (act files) expects a JSON array of level objects.
// Name-to-kind and name-to-algorithm mapping happens here, so the rest of the engine uses int constants.

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"

// Wrong choices a level allows before it is lost, unless the level sets "mistakeBudget".
inline const int kDefaultMistakeBudget = 7;

// Largest number of questions one level can hold.
inline const int kMaxQuestions = 8;

// Question kinds used by representation levels.
namespace QuestionType
{
    inline const int Degree = 0;
    inline const int EdgeCount = 1;
    inline const int HasEdge = 2;
}

// One question. Its answer is computed from the loaded graph and is never stored in the file.
struct QuestionData
{
    std::string prompt;
    int type;
    int vertex;
    int other;
};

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
    int mistakeBudget;
    QuestionData questions[kMaxQuestions];
    int questionCount;
    bool directed;
    Graph* graph;
};

class LevelLoader
{
public:
    bool loadFromText(const std::string& jsonText, LevelData* out, std::string* errorOut);
    bool loadFromFile(const std::string& path, LevelData* out, std::string* errorOut);
    void freeLevel(LevelData* level);
    bool loadArrayFromText(const std::string& jsonText, LevelData** outLevels, int* outCount, std::string* errorOut);
    bool loadArrayFromFile(const std::string& path, LevelData** outLevels, int* outCount, std::string* errorOut);
    void freeLevelArray(LevelData* levels, int count);
};