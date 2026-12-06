#pragma once

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"
#include "../engine/LevelLoader.h"

class LevelManager
{
public:
    LevelManager();

    ~LevelManager();

    LevelManager(const LevelManager& other) = delete;

    LevelManager& operator=(const LevelManager& other) = delete;

    bool loadAll(const std::string& levelsDir, std::string* errorOut);

    int levelCount() const;

    LevelData* levelAt(int index) const;

    bool isCompleted(int index) const;

    void markCompleted(int index);

    bool isUnlocked(int index) const;

    int completedCount() const;

    void freeAll();

    Graph* graphFor(int index) const;

private:
    bool isValidIndex(int index) const;

    LevelData* m_levels;
    bool* m_completed;
    int m_count;
};
