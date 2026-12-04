#include "..\third_party\doctest\doctest.h"

#include "../contracts/Types.h"
#include "../engine/LevelLoader.h"
#include "../game/ScoreManager.h"

namespace
{
    // Builds a level with the fields ScoreManager reads. The graph is not used and stays nullptr.
    LevelData makeLevel(int kind, int expectedCost, int penalty)
    {
        LevelData level;
        level.id = "test";
        level.title = "test";
        level.kind = kind;
        level.algorithm = AlgoName::Dijkstra;
        level.source = 0;
        level.target = 0;
        level.mistakePenalty = penalty;
        level.expectedCost = expectedCost;
        level.directed = true;
        level.graph = nullptr;
        return level;
    }
}

TEST_CASE("ScoreManager: heat capacity is ceil(1.5 x cost) + 2 in integers")
{
    CHECK(ScoreManager::computeHeatCapacity(7) == 13);
    CHECK(ScoreManager::computeHeatCapacity(0) == 2);
    CHECK(ScoreManager::computeHeatCapacity(4) == 8);
}

TEST_CASE("ScoreManager: route at reference cost with no mistakes earns 3 stars")
{
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    CHECK(sm.referenceCost() == 7);
    CHECK(sm.heatCapacity() == 13);
    CHECK(sm.stars(true, 7) == 3);
}

TEST_CASE("ScoreManager: route cost 8 against reference 7 earns 2 stars even with no mistakes")
{
    // 4 * 8 = 32 <= 5 * 7 = 35, so the 2-star cost rule holds. The cost is not optimal, so not 3.
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    CHECK(sm.stars(true, 8) == 2);
}

TEST_CASE("ScoreManager: route cost 8 with one mistake earns 2 stars, with two mistakes only 1")
{
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    sm.addMistake();
    CHECK(sm.stars(true, 8) == 2);

    sm.addMistake();
    CHECK(sm.stars(true, 8) == 1);
}

TEST_CASE("ScoreManager: route cost 9 against reference 7 is outside the 2-star ratio and earns 1 star")
{
    // 4 * 9 = 36 > 5 * 7 = 35.
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    CHECK(sm.stars(true, 9) == 1);
}

TEST_CASE("ScoreManager: invalid result earns 0 stars")
{
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    CHECK(sm.stars(false, 7) == 0);
}

TEST_CASE("ScoreManager: route heat above capacity exhausts the budget and earns 0 stars")
{
    // Capacity for reference 7 is 13. Heat exactly 13 is still within budget.
    LevelData level = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    sm.addTravelCost(13);
    CHECK(sm.heat() == 13);
    CHECK(sm.isBudgetExhausted() == false);

    sm.addTravelCost(1);
    CHECK(sm.heat() == 14);
    CHECK(sm.isBudgetExhausted() == true);
    CHECK(sm.stars(true, 7) == 0);
}

TEST_CASE("ScoreManager: negative edge adds its absolute weight to route heat")
{
    LevelData level = makeLevel(MissionKind::Route, 10, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    sm.addTravelCost(-4);
    CHECK(sm.heat() == 4);
}

TEST_CASE("ScoreManager: selection mistakes add mistakePenalty and exhaust at three mistakes")
{
    LevelData level = makeLevel(MissionKind::Selection, 0, 1);
    ScoreManager sm;
    sm.startLevel(&level);

    CHECK(sm.heatCapacity() == 3);

    sm.addMistake();
    sm.addMistake();
    CHECK(sm.mistakes() == 2);
    CHECK(sm.heat() == 2);
    CHECK(sm.isBudgetExhausted() == false);
    CHECK(sm.stars(true, 0) == 1);

    sm.addMistake();
    CHECK(sm.mistakes() == 3);
    CHECK(sm.heat() == 3);
    CHECK(sm.isBudgetExhausted() == true);
    CHECK(sm.stars(true, 0) == 0);
}

TEST_CASE("ScoreManager: selection mistakes scale with mistakePenalty")
{
    // Penalty 2 gives a budget of 6, so the third mistake exhausts it.
    LevelData level = makeLevel(MissionKind::Selection, 0, 2);
    ScoreManager sm;
    sm.startLevel(&level);

    sm.addMistake();
    sm.addMistake();
    CHECK(sm.heat() == 4);
    CHECK(sm.isBudgetExhausted() == false);

    sm.addMistake();
    CHECK(sm.heat() == 6);
    CHECK(sm.isBudgetExhausted() == true);
}

TEST_CASE("ScoreManager: selection level without mistakes earns 3 stars, one mistake earns 2")
{
    LevelData level = makeLevel(MissionKind::Selection, 0, 1);
    ScoreManager sm;
    sm.startLevel(&level);
    CHECK(sm.stars(true, 0) == 3);

    sm.addMistake();
    CHECK(sm.stars(true, 0) == 2);
}

TEST_CASE("ScoreManager: a hint caps a perfect run at 2 stars")
{
    LevelData route = makeLevel(MissionKind::Route, 7, 1);
    ScoreManager routeSm;
    routeSm.startLevel(&route);
    routeSm.useHint();
    CHECK(routeSm.stars(true, 7) == 2);

    LevelData selection = makeLevel(MissionKind::Selection, 0, 1);
    ScoreManager selectionSm;
    selectionSm.startLevel(&selection);
    selectionSm.useHint();
    CHECK(selectionSm.stars(true, 0) == 2);
}

TEST_CASE("ScoreManager: startLevel resets heat, mistakes and hint use")
{
    LevelData level = makeLevel(MissionKind::Selection, 0, 1);
    ScoreManager sm;
    sm.startLevel(&level);
    sm.addMistake();
    sm.useHint();

    sm.startLevel(&level);
    CHECK(sm.mistakes() == 0);
    CHECK(sm.heat() == 0);
    CHECK(sm.stars(true, 0) == 3);
}