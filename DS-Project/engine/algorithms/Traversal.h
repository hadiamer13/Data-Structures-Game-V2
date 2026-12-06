#pragma once

// Graph traversal: BFS and DFS as resumable step machines, plus free functions for
// connected components and undirected cycle detection.
// Stepping code never recurses. Progress lives in member variables and in the AlgoState arrays.
// Click-to-play: a legal BFS click visits the queue front and expands it at once.
// A legal DFS click discovers one neighbour, and dead ends are popped automatically.
// Both finish by themselves once every reachable district has been processed.

#include "../Graph.h"
#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"

// Breadth-first search from one source. One step dequeues a vertex or examines one of its edges.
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

// Depth-first search from one source. One step examines one edge or pops one vertex.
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

// Returns the number of connected components of an undirected graph. Uses BFS internally.
int countComponents(const Graph* g);

// Returns true if an undirected graph contains a cycle. Emits CYCLE_FOUND to log at the first cycle.
bool hasUndirectedCycle(const Graph* g, AlgoEventArray* log = nullptr);