#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoResult.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"
#include "../MinHeap.h"
#include "../Sorting.h"
#include "../UnionFind.h"

class KruskalMst
{
public:
    KruskalMst();

    KruskalMst(const KruskalMst& other) = delete;

    KruskalMst& operator=(const KruskalMst& other) = delete;

    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);

    bool step();

    void run();

    bool isFinished() const;

    int totalWeight() const;

    int acceptedCount() const;

    int acceptedEdgeAt(int index) const;

    bool isForest() const;

    int candidateCount() const;

    int nextCandidateEdge() const;

    bool bestChoices(IntArray* out) const;

    bool applyChoice(int edge);

    int lastReason() const;

private:
    bool joinsDifferentSets(int position) const;

    void moveSortedEntry(int from, int to);

    void acceptEdge(int edge, int from, int to, int weight);

    void rejectEdge(int edge, int from, int to);

    void considerCursorEdge();

    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_sortedWeights;
    IntArray m_sortedEdges;
    IntArray m_accepted;
    mutable UnionFind m_components;
    int m_cursor;
    int m_total;
    int m_reason;
    bool m_forest;
    bool m_finished;
};

class PrimMst
{
public:
    PrimMst();

    PrimMst(const PrimMst& other) = delete;

    PrimMst& operator=(const PrimMst& other) = delete;

    void init(const Graph* g, int start, AlgoState* state, AlgoEventArray* log);

    bool step();

    void run();

    bool isFinished() const;

    int totalWeight() const;

    int acceptedCount() const;

    int acceptedEdgeAt(int index) const;

    bool isForest() const;

    int candidateCount() const;

    bool bestChoices(IntArray* out) const;

    bool applyChoice(int edge);

    int lastReason() const;

private:
    bool isInTree(int vertex) const;

    bool isCrossing(int edge) const;

    void startTree(int vertex);

    void pushIncident(int vertex);

    int nextUntouchedVertex();

    void acceptEntry(int entry, int key);

    void acceptEdgeById(int edge);

    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    MinHeap m_heap;
    IntArray m_inTree;
    IntArray m_entryEdge;
    IntArray m_entryFrom;
    IntArray m_entryTo;
    IntArray m_accepted;
    int m_trees;
    int m_scanNext;
    int m_total;
    int m_reason;
    bool m_forest;
    bool m_finished;
};