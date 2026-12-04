#include "../game/ScoreManager.h"

#include "../contracts/Types.h"
#include "../contracts/Util.h"

namespace
{
    // Mistake allowance on non-route levels, in units of mistakePenalty.
    inline const int kSelectionAllowance = 3;

    // Highest star count allowed when the player used a hint.
    inline const int kHintStarCap = 2;

    // A two-star route must satisfy kRatioDenominator * cost <= kRatioNumerator * reference,
    // which is cost <= 1.25 x reference written in integers.
    inline const int kRatioNumerator = 5;
    inline const int kRatioDenominator = 4;
}

ScoreManager::ScoreManager()
{
    m_level = nullptr;
    m_heat = 0;
    m_mistakes = 0;
    m_referenceCost = 0;
    m_penalty = 0;
    m_budget = 0;
    m_isRoute = false;
    m_hintUsed = false;
}

void ScoreManager::startLevel(const LevelData* level)
{
    m_level = level;
    m_heat = 0;
    m_mistakes = 0;
    m_hintUsed = false;

    if (level == nullptr)
    {
        m_isRoute = false;
        m_referenceCost = 0;
        m_penalty = 0;
        m_budget = 0;
        return;
    }

    m_isRoute = level->kind == MissionKind::Route;
    m_referenceCost = level->expectedCost;
    m_penalty = level->mistakePenalty;
    if (m_isRoute)
    {
        m_budget = computeHeatCapacity(m_referenceCost);
    }
    else
    {
        m_budget = kSelectionAllowance * m_penalty;
    }
}

void ScoreManager::addTravelCost(int edgeWeight)
{
    if (!m_isRoute)
    {
        return;
    }
    // Negative weights are used by Bellman-Ford, but gameplay heat always uses the magnitude.
    m_heat = m_heat + absI(edgeWeight);
}

void ScoreManager::addMistake()
{
    if (m_level == nullptr)
    {
        return;
    }
    m_mistakes = m_mistakes + 1;
    m_heat = m_heat + m_penalty;
}

void ScoreManager::useHint()
{
    m_hintUsed = true;
}

bool ScoreManager::isBudgetExhausted() const
{
    if (m_isRoute)
    {
        return m_heat > m_budget;
    }
    return m_heat >= m_budget;
}

int ScoreManager::heat() const
{
    return m_heat;
}

int ScoreManager::heatCapacity() const
{
    return m_budget;
}

int ScoreManager::mistakes() const
{
    return m_mistakes;
}

int ScoreManager::stars(bool valid, int finalCost) const
{
    if (!valid || isBudgetExhausted())
    {
        return 0;
    }

    int earned = 0;
    if (m_isRoute)
    {
        earned = routeStars(finalCost);
    }
    else
    {
        earned = selectionStars();
    }

    if (m_hintUsed)
    {
        earned = minI(earned, kHintStarCap);
    }
    return earned;
}

int ScoreManager::referenceCost() const
{
    return m_referenceCost;
}

int ScoreManager::computeHeatCapacity(int referenceCost)
{
    return (3 * referenceCost + 1) / 2 + 2;
}

int ScoreManager::routeStars(int finalCost) const
{
    if (m_mistakes == 0 && finalCost == m_referenceCost)
    {
        return 3;
    }
    if (m_mistakes <= 1 && kRatioDenominator * finalCost <= kRatioNumerator * m_referenceCost)
    {
        return 2;
    }
    return 1;
}

int ScoreManager::selectionStars() const
{
    if (m_mistakes == 0)
    {
        return 3;
    }
    if (m_mistakes == 1)
    {
        return 2;
    }
    return 1;
}