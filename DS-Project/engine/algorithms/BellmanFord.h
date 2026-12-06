#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoResult.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class BellmanFord
{
public:
    BellmanFord();
    BellmanFord(const BellmanFord& other) = delete;
    BellmanFord& operator=(const BellmanFord& other) = delete;

    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);
    bool step();
    void run();
    bool isFinished() const;
    int currentPass() const;
    bool hasNegativeCycle() const;
    int distanceTo(int vertex) const;
    int parentOf(int vertex) const;

    bool pathTo(int target, IntArray* outVertices, int* outCost);

    bool pathEdgesTo(int target, IntArray* outEdges);

    int lastReason() const;

private:
    int edgeOfArc(int arc) const;
    bool isReversedArc(int arc) const;
    void relaxArc(int arc);
    void endPass();
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_parentEdge;
    int m_pass;
    int m_arc;
    int m_arcCount;
    int m_reason;
    bool m_changed;
    bool m_negCycle;
    bool m_finished;
};