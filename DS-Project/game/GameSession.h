#pragma once

#include <string>

#include "../contracts/ActionResult.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/PlayerAction.h"
#include "../engine/algorithms/BellmanFord.h"
#include "../engine/algorithms/Bipartite.h"
#include "../engine/algorithms/CutVertices.h"
#include "../engine/algorithms/MaxFlow.h"
#include "../engine/algorithms/ShortestPath.h"
#include "../engine/algorithms/SpanningTree.h"
#include "../engine/algorithms/TopoSort.h"
#include "../engine/algorithms/Traversal.h"
#include "../engine/algorithms/Validator.h"
#include "./LevelManager.h"
#include "./ScoreManager.h"

class GameSession
{
public:
    explicit GameSession(LevelManager* levels);

    bool startLevel(int levelIndex);
    ActionResult apply(const PlayerAction& action);
    bool setDepthFirst(bool enabled);

    const LevelData* level() const;
    const Graph* graph() const;
    const AlgoState& state() const;
    const AlgoResult& result() const;
    const std::string& message() const;
    int levelIndex() const;
    int traversalMode() const;
    int finalCost() const;
    int stars() const;
    int heat() const;
    int mistakes() const;
    bool finished() const;

private:
    bool initializeAlgorithm();
    bool advanceOne();
    void runToEnd();
    bool applyVertexChoice(int vertex);
    bool applyEdgeChoice(int edge);
    void syncFrontier();
    void finishIfReady();
    void validateResult();
    void finish(bool valid, int reason);
    void copyValues(const IntArray& source, IntArray* destination);
    bool contains(const IntArray& values, int value) const;
    ActionResult makeActionResult(bool accepted);
    ActionResult makeActionResult(bool accepted) const;

    LevelManager* m_levels;
    LevelData* m_level;
    int m_levelIndex;
    bool m_depthFirst;
    bool m_finished;
    bool m_valid;
    int m_hudStatus;
    int m_finalCost;
    int m_stars;
    int m_representationStep;
    int m_componentCount;
    bool m_hasCycle;
    AlgoState m_state;
    AlgoEventArray m_events;
    AlgoResult m_result;
    ScoreManager m_score;
    Validator m_validator;
    BfsTraversal m_bfs;
    DfsTraversal m_dfs;
    Dijkstra m_dijkstra;
    BellmanFord m_bellmanFord;
    KruskalMst m_kruskal;
    PrimMst m_prim;
    KahnTopoSort m_topological;
    BipartiteChecker m_bipartite;
    CutFinder m_cutFinder;
    EdmondsKarp m_maxFlow;
    std::string m_message;
};
