#include "./LevelManager.h"

#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
#include "../engine/algorithms/BellmanFord.h"
#include "../engine/algorithms/ShortestPath.h"

namespace
{
    // Campaign shape: five acts with two missions each.
    inline const int kLevelCount = 10;
    inline const int kActCount = 5;
    inline const int kMissionsPerAct = 2;

    // Stores a message in *errorOut when the caller asks for it. Always returns false.
    bool setError(std::string* errorOut, const std::string& message)
    {
        if (errorOut != nullptr)
        {
            *errorOut = message;
        }
        return false;
    }

    // Builds the expected level id for an act and mission number, for example "2.2".
    std::string expectedId(int act, int mission)
    {
        return std::to_string(act) + "." + std::to_string(mission);
    }

    // Computes the reference cost of a route level with its own algorithm. Returns false if no route exists.
    bool referenceCost(const LevelData& level, int* outCost)
    {
        IntArray path;
        if (level.algorithm == AlgoName::Dijkstra)
        {
            AlgoState state;
            Dijkstra dijkstra;
            if (!dijkstra.init(level.graph, level.source, &state, nullptr))
            {
                return false;
            }
            dijkstra.run();
            return dijkstra.pathTo(level.target, &path, outCost);
        }
        if (level.algorithm == AlgoName::BellmanFord)
        {
            AlgoState state;
            BellmanFord bellman;
            bellman.init(level.graph, level.source, &state, nullptr);
            bellman.run();
            return bellman.pathTo(level.target, &path, outCost);
        }
        return false;
    }
}

LevelManager::LevelManager()
{
    m_levels = nullptr;
    m_completed = nullptr;
    m_count = 0;
}

LevelManager::~LevelManager()
{
    freeAll();
}

bool LevelManager::loadAll(const std::string& levelsDir, std::string* errorOut)
{
    freeAll();
    LevelLoader loader;
    m_levels = new LevelData[kLevelCount]();
    m_completed = new bool[kLevelCount]();
    m_count = kLevelCount;

    for (int act = 1; act <= kActCount; ++act)
    {
        std::string path = levelsDir + "/act" + std::to_string(act) + ".json";
        LevelData* actLevels = nullptr;
        int actCount = 0;
        if (!loader.loadArrayFromFile(path, &actLevels, &actCount, errorOut))
        {
            freeAll();
            return false;
        }
        if (actCount != kMissionsPerAct)
        {
            loader.freeLevelArray(actLevels, actCount);
            freeAll();
            return setError(errorOut, path + " must hold exactly " + std::to_string(kMissionsPerAct) + " missions");
        }

        for (int mission = 0; mission < kMissionsPerAct; ++mission)
        {
            int index = (act - 1) * kMissionsPerAct + mission;
            std::string wanted = expectedId(act, mission + 1);
            if (actLevels[mission].id != wanted)
            {
                std::string found = actLevels[mission].id;
                loader.freeLevelArray(actLevels, actCount);
                freeAll();
                return setError(errorOut, "level id '" + found + "' in " + path + " should be '" + wanted + "'");
            }

            // Ownership of the graph moves into m_levels. The act array keeps only a null pointer there.
            m_levels[index] = actLevels[mission];
            actLevels[mission].graph = nullptr;

            if (m_levels[index].kind == MissionKind::Route)
            {
                int cost = kNull;
                if (!referenceCost(m_levels[index], &cost) || cost != m_levels[index].expectedCost)
                {
                    loader.freeLevelArray(actLevels, actCount);
                    freeAll();
                    return setError(errorOut, "expectedCost does not match the reference cost for level " + wanted);
                }
            }
        }
        loader.freeLevelArray(actLevels, actCount);
    }
    return true;
}

int LevelManager::levelCount() const
{
    return m_count;
}

LevelData* LevelManager::levelAt(int index) const
{
    if (!isValidIndex(index))
    {
        return nullptr;
    }
    return &m_levels[index];
}

bool LevelManager::isCompleted(int index) const
{
    if (!isValidIndex(index))
    {
        return false;
    }
    return m_completed[index];
}

void LevelManager::markCompleted(int index)
{
    if (!isValidIndex(index))
    {
        return;
    }
    m_completed[index] = true;
}

bool LevelManager::isUnlocked(int index) const
{
    if (!isValidIndex(index))
    {
        return false;
    }
    if (index == 0)
    {
        return true;
    }
    for (int previous = 0; previous < index; ++previous)
    {
        if (!m_completed[previous])
        {
            return false;
        }
    }
    return true;
}

int LevelManager::completedCount() const
{
    int total = 0;
    for (int i = 0; i < m_count; ++i)
    {
        if (m_completed[i])
        {
            ++total;
        }
    }
    return total;
}

void LevelManager::freeAll()
{
    if (m_levels != nullptr)
    {
        for (int i = 0; i < m_count; ++i)
        {
            delete m_levels[i].graph;
            m_levels[i].graph = nullptr;
        }
        delete[] m_levels;
    }
    delete[] m_completed;
    m_levels = nullptr;
    m_completed = nullptr;
    m_count = 0;
}

Graph* LevelManager::graphFor(int index) const
{
    if (!isValidIndex(index))
    {
        return nullptr;
    }
    return m_levels[index].graph;
}

bool LevelManager::isValidIndex(int index) const
{
    return m_levels != nullptr && index >= 0 && index < m_count;
}
