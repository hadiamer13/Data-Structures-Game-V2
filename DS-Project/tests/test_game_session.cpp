#include "../third_party/doctest/doctest.h"

#include <string>

#include "../contracts/ActionResult.h"
#include "../contracts/PlayerAction.h"
#include "../contracts/Types.h"
#include "../game/GameSession.h"
#include "../game/LevelManager.h"

namespace
{
    inline const int kMissionCount = 10;

    const char* const kLevelIds[kMissionCount] =
    {
        "1.1", "1.2", "2.1", "2.2", "3.1", "3.2", "4.1", "4.2", "5.1", "5.2"
    };

    bool loadCampaign(LevelManager* levels)
    {
        std::string error;
        return levels->loadAll("levels", &error);
    }

    PlayerAction makeAction(int kind, int vertex, int edge, int choice)
    {
        PlayerAction action;
        action.kind = kind;
        action.vertex = vertex;
        action.edge = edge;
        action.choice = choice;
        return action;
    }

    ActionResult clickVertex(GameSession* session, int vertex)
    {
        return session->apply(makeAction(ActionKind::SelectVertex, vertex, kNull, vertex));
    }

    ActionResult clickEdge(GameSession* session, int edge)
    {
        return session->apply(makeAction(ActionKind::SelectEdge, kNull, edge, edge));
    }

    ActionResult runMission(GameSession* session)
    {
        return session->apply(makeAction(ActionKind::Run, kNull, kNull, kNull));
    }

    bool answerWith(GameSession* session, const std::string& label)
    {
        for (int i = 0; i < session->optionCount(); ++i)
        {
            if (session->optionLabel(i) == label)
            {
                session->apply(makeAction(ActionKind::Choose, kNull, kNull, i));
                return true;
            }
        }
        return false;
    }
}

TEST_CASE("GameSession: the campaign loads with the ten expected level ids")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    CHECK(levels.levelCount() == kMissionCount);
    for (int i = 0; i < kMissionCount; ++i)
    {
        CAPTURE(i);
        LevelData* level = levels.levelAt(i);
        REQUIRE(level != nullptr);
        CHECK(level->id == std::string(kLevelIds[i]));
    }
}

TEST_CASE("GameSession: every mission starts with a goal and no finished state")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    for (int i = 0; i < kMissionCount; ++i)
    {
        CAPTURE(i);
        CHECK(session.startLevel(i) == true);
        CHECK(session.level() != nullptr);
        CHECK(session.finished() == false);
        CHECK(session.goalText().empty() == false);
    }
}

TEST_CASE("GameSession: missions 1.2 to 5.2 reach a won result when run to the end")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    for (int i = 1; i < kMissionCount; ++i)
    {
        CAPTURE(i);
        REQUIRE(session.startLevel(i));
        ActionResult result = runMission(&session);
        CHECK(session.finished() == true);
        CHECK(result.hudStatus == HudStatus::Won);
    }
}

TEST_CASE("GameSession: mission 1.1 answers unlock the next level and award stars")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(0));
    CHECK(levels.isUnlocked(1) == false);
    CHECK(session.optionCount() == 4);

    CHECK(answerWith(&session, "3"));
    CHECK(session.questionPrompt().find("Question 2 of 5") != std::string::npos);

    CHECK(answerWith(&session, "4"));
    CHECK(session.mistakes() == 1);

    CHECK(answerWith(&session, "2"));
    CHECK(answerWith(&session, "6"));
    CHECK(answerWith(&session, "No"));
    CHECK(answerWith(&session, "Yes"));

    CHECK(session.finished() == true);
    CHECK(session.stars() == 2);
    CHECK(levels.isCompleted(0) == true);
    CHECK(levels.isUnlocked(1) == true);
}

TEST_CASE("GameSession: BFS on mission 1.2 accepts legal clicks and rejects others")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(1));
    CHECK(session.traversalMode() == 0);

    CHECK(clickVertex(&session, 3).accepted == false);
    CHECK(session.mistakes() == 1);
    CHECK(clickVertex(&session, 0).accepted == true);
    CHECK(clickVertex(&session, 1).accepted == true);
    CHECK(clickVertex(&session, 2).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.stars() == 2);
    CHECK(session.message().find("Components: 2") != std::string::npos);
}

TEST_CASE("GameSession: DFS on mission 1.2 starts from the first unvisited neighbour")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(1));
    CHECK(session.setDepthFirst(true) == true);
    CHECK(session.traversalMode() == 1);

    CHECK(clickVertex(&session, 2).accepted == false);
    CHECK(clickVertex(&session, 1).accepted == true);
}

TEST_CASE("GameSession: Dijkstra on mission 2.1 gives cost 9 and route heat 9")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(2));

    CHECK(clickVertex(&session, 0).accepted == true);
    CHECK(clickVertex(&session, 1).accepted == true);
    CHECK(clickVertex(&session, 3).accepted == false);
    CHECK(clickVertex(&session, 2).accepted == true);
    CHECK(clickVertex(&session, 3).accepted == true);
    CHECK(clickVertex(&session, 5).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.finalCost() == 9);
    CHECK(session.heat() == 9);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: Bellman-Ford on mission 2.2 finds cost 10 and heat 14 with Run")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(3));

    ActionResult result = runMission(&session);
    CHECK(session.finished() == true);
    CHECK(session.finalCost() == 10);
    CHECK(session.heat() == 14);
    CHECK(result.hudStatus == HudStatus::Won);
}

TEST_CASE("GameSession: Kruskal on mission 3.1 builds the tree of weight 9 from legal clicks")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(4));

    CHECK(clickEdge(&session, 0).accepted == false);
    CHECK(session.mistakes() == 1);
    CHECK(clickEdge(&session, 3).accepted == true);
    CHECK(clickEdge(&session, 0).accepted == true);
    CHECK(clickEdge(&session, 1).accepted == true);
    CHECK(clickEdge(&session, 6).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.finalCost() == 9);
    CHECK(session.result().edges.size() == 4);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: Kahn on mission 4.1 produces a valid order from legal clicks")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(6));

    CHECK(clickVertex(&session, 4).accepted == false);
    CHECK(clickVertex(&session, 0).accepted == true);
    CHECK(clickVertex(&session, 2).accepted == true);
    CHECK(clickVertex(&session, 1).accepted == true);
    CHECK(clickVertex(&session, 5).accepted == true);
    CHECK(clickVertex(&session, 3).accepted == true);
    CHECK(clickVertex(&session, 4).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.result().order.size() == 6);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: bipartite check on mission 4.2 reports the conflict")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(7));

    ActionResult result = runMission(&session);
    CHECK(session.finished() == true);
    CHECK(result.hudStatus == HudStatus::Won);
    CHECK(session.result().reason == Reason::NotBipartite);
}

TEST_CASE("GameSession: marking critical points on mission 5.1 by clicking")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(8));

    CHECK(clickVertex(&session, 0).accepted == false);
    CHECK(clickVertex(&session, 2).accepted == true);
    CHECK(clickEdge(&session, 6).accepted == true);
    CHECK(clickVertex(&session, 4).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.mistakes() == 1);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: running mission 5.1 caps the result at one star")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(8));

    ActionResult result = runMission(&session);
    CHECK(session.finished() == true);
    CHECK(result.hudStatus == HudStatus::Won);
    CHECK(session.stars() == 1);
}

TEST_CASE("GameSession: marking the minimum cut on mission 5.2 by clicking")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(9));

    CHECK(clickEdge(&session, 0).accepted == true);
    CHECK(clickEdge(&session, 1).accepted == false);
    CHECK(clickEdge(&session, 5).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.result().flowValue == 19);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: Restart clears mistakes and keeps the same level")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(1));

    clickVertex(&session, 3);
    CHECK(session.mistakes() == 1);

    session.apply(makeAction(ActionKind::Restart, kNull, kNull, kNull));
    CHECK(session.mistakes() == 0);
    CHECK(session.finished() == false);
    CHECK(session.levelIndex() == 1);
}

TEST_CASE("GameSession: a hint caps a clean run at two stars")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(1));

    CHECK(session.apply(makeAction(ActionKind::Hint, kNull, kNull, kNull)).accepted == true);
    CHECK(clickVertex(&session, 0).accepted == true);
    CHECK(clickVertex(&session, 1).accepted == true);
    CHECK(clickVertex(&session, 2).accepted == true);

    CHECK(session.finished() == true);
    CHECK(session.mistakes() == 0);
    CHECK(session.stars() == 2);
}

TEST_CASE("GameSession: input after a finished level is ignored and costs nothing")
{
    LevelManager levels;
    REQUIRE(loadCampaign(&levels));
    GameSession session(&levels);
    REQUIRE(session.startLevel(1));

    CHECK(clickVertex(&session, 0).accepted == true);
    CHECK(clickVertex(&session, 1).accepted == true);
    CHECK(clickVertex(&session, 2).accepted == true);
    REQUIRE(session.finished() == true);
    CHECK(session.stars() == 3);

    CHECK(clickVertex(&session, 0).accepted == false);
    CHECK(session.mistakes() == 0);
    CHECK(session.stars() == 3);
}