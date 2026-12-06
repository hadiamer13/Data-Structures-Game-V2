#pragma once

#include <string>

#include "../contracts/ActionResult.h"
#include "../contracts/AlgoResult.h"
#include "../contracts/AlgoState.h"
#include "../contracts/Containers.h"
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
    int mistakeBudget() const;
    const std::string& questionPrompt() const;
    int optionCount() const;
    std::string optionLabel(int index) const;

    // Short line saying what to do next.
    std::string goalText() const;

    // The current legal choices, by name, or an empty string when there are none to list.
    std::string legalChoicesText() const;

    // Where to click and where not to click for this mission.
    std::string clickHelpText() const;

    // Fills out with the choices the player may click now. outEdges is true for street missions.
    bool legalChoices(IntArray* out, bool* outEdges) const;

private:
    static const int kOptionSlots = 4;

    bool initializeAlgorithm();
    bool advanceOne();
    void runToEnd();
    bool applyVertexChoice(int vertex);
    bool applyEdgeChoice(int edge);
    bool applyQuestionChoice(int option);
    void prepareQuestion();
    int answerFor(const QuestionData& question) const;
    bool collectLegalChoices(IntArray* out, bool* outEdges) const;
    void autoAdvance();
    bool isIdentificationLevel() const;
    void prepareIdentification();
    bool identifyVertex(int vertex);
    bool identifyEdge(int edge);
    void finishIdentification();
    void addRouteHeat(const IntArray& edges);
    void syncFrontier();
    void finishIfReady();
    void validateResult();
    void finish(bool valid, int reason);
    ActionResult makeActionResult(bool accepted);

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
    bool m_usedAlgorithm;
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
    int m_questionIndex;
    int m_correctOption;
    int m_optionCount;
    std::string m_options[kOptionSlots];
    std::string m_prompt;

    // Identification missions (5.1, 5.2): correct answers from a silent run, and the player's marks so far.
    IntArray m_truthVertices;
    IntArray m_truthEdges;
    IntArray m_foundVertices;
    IntArray m_foundEdges;
    IntArray m_truthFlows;
    int m_truthFlowValue;
    int m_truthCutCapacity;
};