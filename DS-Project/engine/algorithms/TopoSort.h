#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class KahnTopoSort
{
public:
    KahnTopoSort();
    KahnTopoSort(const KahnTopoSort& other) = delete;
    KahnTopoSort& operator=(const KahnTopoSort& other) = delete;

    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);
    bool step();
    void run();
    bool isFinished() const;
    bool hasCycle() const;
    int orderCount() const;
    int orderAt(int index) const;

    bool bestChoices(IntArray* out) const;

    bool applyChoice(int vertex);

private:
    void finish();
    void processFront();
    void releaseOutEdges(int u);
    void enqueueReady(int vertex);
    bool readyEmpty() const;

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_indegree;
    bool m_finished;
    bool m_cycle;
};