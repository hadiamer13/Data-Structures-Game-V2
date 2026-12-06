#pragma once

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

    bool pathTo(int target, IntArray* outVertices, int* outCost);

    bool pathEdgesTo(int target, IntArray* outEdges) const;

    int candidateCount() const;
    bool candidateAt(int i, int* outId) const;
    bool bestChoices(IntArray* out) const;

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