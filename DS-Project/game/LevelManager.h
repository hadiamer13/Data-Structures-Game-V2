#pragma once

// Owns the ten campaign levels loaded from levels/act1.json to levels/act5.json.
// Level order is 1.1, 1.2, 2.1, ..., 5.2 (index 0 to 9). Completion is kept in memory only.
// Pure C++: no SFML and no gui/ includes.

#include <string>

#include "../contracts/Types.h"
#include "../engine/Graph.h"
#include "../engine/LevelLoader.h"

class LevelManager
{
public:
    // Creates an empty manager. Call loadAll before use.
    LevelManager();

    // Releases every level graph and the bookkeeping arrays.
    ~LevelManager();

    // Copying is not allowed, so ownership is never duplicated.
    LevelManager(const LevelManager& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    LevelManager& operator=(const LevelManager& other) = delete;

    // Loads act1 to act5 from levelsDir, checks ids and route costs, and replaces any earlier load.
    bool loadAll(const std::string& levelsDir, std::string* errorOut);

    // Returns the number of loaded levels (10 after a successful loadAll, 0 before).
    int levelCount() const;

    // Returns the level at index, or nullptr if the index is out of range.
    LevelData* levelAt(int index) const;

    // Returns true if the level at index has been completed in this session.
    bool isCompleted(int index) const;

    // Marks the level at index as completed. Out-of-range indices are ignored.
    void markCompleted(int index);

    // Returns true if the level at index may be played: index 0 always, others after every earlier level.
    bool isUnlocked(int index) const;

    // Returns the number of completed levels.
    int completedCount() const;

    // Releases every level and the completion array, and resets the manager to empty.
    void freeAll();

    // Returns the graph owned by the level at index, or nullptr if the index is invalid.
    Graph* graphFor(int index) const;

private:
    // Returns true if index names a loaded level.
    bool isValidIndex(int index) const;

    LevelData* m_levels;
    bool* m_completed;
    int m_count;
};
