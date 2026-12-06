#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class BipartiteChecker
{
public:
    BipartiteChecker();

    BipartiteChecker(const BipartiteChecker& other) = delete;

    BipartiteChecker& operator=(const BipartiteChecker& other) = delete;

    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    bool step();

    void run();

    bool isFinished() const;

    bool isBipartite() const;

    int colorOf(int vertex) const;

    int conflictEdge() const;

private:
    void colourVertex(int vertex, int colour);

    bool startNextComponent();

    bool processVertex(int u);

    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntQueue m_queue;
    int m_scanNext;
    int m_conflictEdge;
    bool m_bipartite;
    bool m_finished;
};