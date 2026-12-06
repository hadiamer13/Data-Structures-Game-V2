#pragma once

#include "../Graph.h"
#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"

class BfsTraversal
{
public:
    BfsTraversal();
    BfsTraversal(const BfsTraversal& other) = delete;
    BfsTraversal& operator=(const BfsTraversal& other) = delete;

    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);
    bool step();
    void run();
    bool isFinished() const;
    int reachableCount() const;
    int levelOf(int vertex) const;
    int parentOf(int vertex) const;
    int queueHead() const;
    int candidateCount() const;
    bool candidateAt(int i, int* outId) const;
    bool bestChoices(IntArray* out) const;
    bool applyChoice(int vertex);

private:
    bool popNext();
    void examineEdge();
    void dequeueFront();
    void finishTraversal();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    int m_head;
    int m_current;
    int m_edgeCursor;
    int m_reachable;
    bool m_finished;
};

class DfsTraversal
{
public:
    DfsTraversal();
    DfsTraversal(const DfsTraversal& other) = delete;
    DfsTraversal& operator=(const DfsTraversal& other) = delete;

    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);
    bool step();
    void run();
    bool isFinished() const;
    int discoveryOf(int vertex) const;
    int parentOf(int vertex) const;
    int candidateCount() const;
    bool candidateAt(int i, int* outId) const;
    bool bestChoices(IntArray* out) const;
    bool applyChoice(int vertex);

private:
    void pushStack(int vertex);
    void popVertex(int vertex);
    void examineEdge(int u);
    void settleExhausted();
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_nextEdge;
    IntArray m_discovery;
    int m_stackTop;
    int m_discoveryCounter;
    bool m_finished;
};

int countComponents(const Graph* g);

bool hasUndirectedCycle(const Graph* g, AlgoEventArray* log = nullptr);