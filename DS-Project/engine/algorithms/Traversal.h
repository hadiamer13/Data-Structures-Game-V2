#pragma once

// Graph traversal: BFS and DFS as resumable step machines, plus free functions for
// connected components and undirected cycle detection.
// Stepping code never recurses. Progress lives in member variables and in the AlgoState arrays.
// The queue and stack shown to the GUI are stored in AlgoState with a head or top counter.

#include "../Graph.h"
#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"

// Breadth-first search from one source. One step dequeues a vertex or examines one of its edges.
class BfsTraversal
{
public:
    // Creates a search that is finished until init is called.
    BfsTraversal();

    // Copying is not allowed, so ownership is never duplicated.
    BfsTraversal(const BfsTraversal& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    BfsTraversal& operator=(const BfsTraversal& other) = delete;

    // Starts a search from source. state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    // Performs one step. Returns false when there is nothing left to do.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the search has finished.
    bool isFinished() const;

    // Returns the number of vertices reached, including the source.
    int reachableCount() const;

    // Returns the BFS level (edge count from the source), or kNull if the vertex was not reached.
    int levelOf(int vertex) const;

    // Returns the BFS parent of a vertex, or kNull for the source or an unreached vertex.
    int parentOf(int vertex) const;

    // Returns the index of the first live entry in state->queue. Entries before it were already dequeued.
    int queueHead() const;

    // Returns the number of queued vertices still waiting to be dequeued.
    int candidateCount() const;

    // Returns the queued vertex at position i among the waiting ones (0 is the front). Returns false if out of range.
    bool candidateAt(int i, int* outId) const;

    // Fills out with the only legal choice for a selection mission: the queue front. Returns false if the queue is empty.
    bool bestChoices(IntArray* out) const;

    // Accepts vertex as the next dequeued vertex if it is the queue front. Returns false if it is not legal.
    bool applyChoice(int vertex);

private:
    // Dequeues the next vertex and emits POP. Emits DONE and returns false if the queue is empty.
    bool popNext();

    // Examines the next edge of the current vertex and discovers its neighbour if unvisited.
    void examineEdge();

    // Dequeues the front vertex and makes it the current vertex, the same way popNext does.
    void dequeueFront();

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
    // Creates a search that is finished until init is called.
    DfsTraversal();

    // Copying is not allowed, so ownership is never duplicated.
    DfsTraversal(const DfsTraversal& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    DfsTraversal& operator=(const DfsTraversal& other) = delete;

    // Starts a search from source. state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    // Performs one step. Returns false when there is nothing left to do.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the search has finished.
    bool isFinished() const;

    // Returns the discovery number of a vertex (order of first visit), or kNull if not reached.
    int discoveryOf(int vertex) const;

    // Returns the DFS parent of a vertex, or kNull for the source or an unreached vertex.
    int parentOf(int vertex) const;

    // Returns the unvisited neighbours available from the top of the DFS stack.
    int candidateCount() const;

    // Returns the i-th available neighbour in adjacency-list order.
    bool candidateAt(int i, int* outId) const;

    // Copies every currently available DFS neighbour to out.
    bool bestChoices(IntArray* out) const;

    // Visits a legal neighbour selected by the player.
    bool applyChoice(int vertex);

private:
    // Pushes a vertex onto the stack stored in state->stack.
    void pushStack(int vertex);

    // Pops the top vertex, emits POP, and updates state->current.
    void popVertex(int vertex);

    // Examines the next edge of vertex u and discovers its neighbour if unvisited.
    void examineEdge(int u);

    // Marks the search as finished and emits DONE.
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

// Returns true if an undirected graph contains a cycle. Uses DFS with parent-edge tracking.
// Parallel edges and self loops count as cycles. Emits CYCLE_FOUND to log at the first cycle.
// Only meaningful for undirected graphs. log may be nullptr.
bool hasUndirectedCycle(const Graph* g, AlgoEventArray* log = nullptr);
