#pragma once

// Bellman-Ford single-source shortest paths as a resumable step machine.
// One step relaxes one arc. A pass is one sweep over every arc. Passes 1 to V-1 relax distances,
// and pass V only checks for a negative cycle. Negative weights are allowed and are never changed here.
// Records the edge used to reach each vertex, so the route's exact edge IDs are known.
// Only vertices reached from the source are relaxed, so an unreachable negative cycle is never reported.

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

    // Fills outVertices with the path from the source to target and outCost with its cost.
    bool pathTo(int target, IntArray* outVertices, int* outCost);

    // Fills outEdges with the edge IDs of that path, in order from the source.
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