#pragma once

// Dijkstra's single-source shortest paths as a resumable step machine.
// Uses lazy deletion: stale heap entries are skipped when popped.
// Rejects negative weights at init. Zero-weight edges are allowed.
// Records the edge used to reach each vertex, so the route's exact edge IDs are known.
// Completes by itself once every reachable vertex has been settled.

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoResult.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"
#include "../MinHeap.h"

class Dijkstra
{
public:
    Dijkstra();
    Dijkstra(const Dijkstra& other) = delete;
    Dijkstra& operator=(const Dijkstra& other) = delete;

    bool init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);
    bool step();
    void run();
    bool isFinished() const;
    int distanceTo(int vertex) const;
    int parentOf(int vertex) const;
    bool isSettled(int vertex) const;

    // Fills outVertices with the route from the source to target, and outCost with its cost.
    bool pathTo(int target, IntArray* outVertices, int* outCost);

    // Fills outEdges with the edge IDs of that route, in order from the source.
    bool pathEdgesTo(int target, IntArray* outEdges) const;

    int candidateCount() const;
    bool candidateAt(int i, int* outId) const;
    bool bestChoices(IntArray* out) const;

    // Settles the chosen vertex if it is one of the best choices. Returns false if it is not legal.
    bool applyChoice(int vertex);

    int lastReason() const;

private:
    bool isValidVertex(int vertex) const;
    bool isCandidate(int vertex) const;
    void relaxEdgesOf(int u);
    void settleVertex(int u);
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    MinHeap m_heap;
    IntArray m_parentEdge;
    int m_reason;
    bool m_finished;
};