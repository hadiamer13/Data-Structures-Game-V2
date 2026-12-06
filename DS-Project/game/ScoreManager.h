#pragma once

// Heat, mistakes, budgets and stars for one level. Pure C++: no SFML and no algorithm code.
// Integer arithmetic only. The LevelData passed to startLevel is not owned; the caller keeps it alive.
//
// Route levels: heat grows by the absolute travel cost of each traversed edge. The budget is
// heatCapacity = ceil(1.5 * referenceCost) + 2, and the level is exhausted when heat > capacity.
// Selection and representation levels: each wrong choice adds mistakePenalty to heat and one to the
// mistake count. The budget is the level's mistakeBudget (default 7), counted in mistakes, and the
// level is exhausted when mistakes >= budget.

#include "../engine/LevelLoader.h"

class ScoreManager
{
public:
    // Creates a manager with no level loaded.
    ScoreManager();

    // Copying is not allowed, so ownership is never duplicated.
    ScoreManager(const ScoreManager& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    ScoreManager& operator=(const ScoreManager& other) = delete;

    // Resets heat, mistakes and hint use, and reads the budget rules from the level. level may be nullptr.
    void startLevel(const LevelData* level);

    // Adds the absolute value of an edge weight to heat. Ignored on non-route levels.
    void addTravelCost(int edgeWeight);

    // Records one wrong choice: adds the level's mistakePenalty to heat and one to mistakes.
    void addMistake();

    // Records that the player used a hint, which caps the stars at 2.
    void useHint();

    // Returns true when the level's heat or mistake budget has been used up.
    bool isBudgetExhausted() const;

    // Returns the current heat.
    int heat() const;

    // Returns the route heat capacity, or the mistake budget on other levels.
    int heatCapacity() const;

    // Returns the number of recorded mistakes.
    int mistakes() const;

    // Returns the stars (0 to 3) for a finished run. valid is the algorithm's validation result,
    // finalCost is the cost of the player's route (ignored on non-route levels).
    int stars(bool valid, int finalCost) const;

    // Returns the reference (expected) cost of the level.
    int referenceCost() const;

    // Returns the route heat capacity for a reference cost: ceil(1.5 * cost) + 2, in integers.
    static int computeHeatCapacity(int referenceCost);

private:
    // Returns the stars earned on a route level, before the hint cap is applied.
    int routeStars(int finalCost) const;

    // Returns the stars earned on a selection level, before the hint cap is applied.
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