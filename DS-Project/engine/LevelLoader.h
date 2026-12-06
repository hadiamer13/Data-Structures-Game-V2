#pragma once

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"

inline const int kDefaultMistakeBudget = 7;

inline const int kMaxQuestions = 8;

namespace QuestionType
{
    inline const int Degree = 0;
    inline const int EdgeCount = 1;
    inline const int HasEdge = 2;
}

struct QuestionData
{
    std::string prompt;
    int type;
    int vertex;
    int other;
};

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