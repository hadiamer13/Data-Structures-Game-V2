#pragma once

#include "../engine/LevelLoader.h"

class ScoreManager
{
public:
    ScoreManager();

    ScoreManager(const ScoreManager& other) = delete;

    ScoreManager& operator=(const ScoreManager& other) = delete;

    void startLevel(const LevelData* level);

    void addTravelCost(int edgeWeight);

    void addMistake();

    void useHint();

    bool isBudgetExhausted() const;

    int heat() const;

    int heatCapacity() const;

    int mistakes() const;

    int stars(bool valid, int finalCost) const;

    int referenceCost() const;

    static int computeHeatCapacity(int referenceCost);

private:
    int routeStars(int finalCost) const;

    int selectionStars() const;

    const LevelData* m_level;
    int m_heat;
    int m_mistakes;
    int m_referenceCost;
    int m_penalty;
    int m_budget;
    bool m_isRoute;
    bool m_hintUsed;
};