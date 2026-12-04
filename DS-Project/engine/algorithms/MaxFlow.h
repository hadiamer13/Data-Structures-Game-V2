#pragma once

// Edmonds-Karp maximum flow as a resumable step machine.
// The residual graph is built inside this class from the directed input graph.
// Each original edge e becomes two arcs: the forward arc at index 2e and the reverse arc at 2e+1.
// The reverse arc starts with capacity 0 and holds the flow pushed through edge e.
// Stepping code never recurses.

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class EdmondsKarp
{
public:
    // Creates a solver that is finished until init is called.
    EdmondsKarp();

    // Frees the adjacency lists of the residual graph.
    ~EdmondsKarp();

    // Copying is not allowed, so ownership is never duplicated.
    EdmondsKarp(const EdmondsKarp& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    EdmondsKarp& operator=(const EdmondsKarp& other) = delete;

    // Starts the solver. The graph must be directed with non-negative capacities.
    // Invalid input finishes at once with flow 0. g and state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int source, int sink, AlgoState* state, AlgoEventArray* log);

    // Runs one breadth-first search and, if the sink is reached, augments along the path found.
    // Returns false when no augmenting path remains and the solver has finished.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the solver has finished.
    bool isFinished() const;

    // Returns the total flow pushed from source to sink.
    int flowValue() const;

    // Returns the flow on original edge edgeId, or 0 if the id is unknown.
    int flowOnEdge(int edgeId) const;

    // Returns the residual capacity of arc residualIndex, or kNull if out of range (debugging helper).
    int residualCapacity(int residualIndex) const;

    // Fills outVertices with the vertices reachable from the source in the final residual graph.
    // Returns false if the solver has not finished or the input was invalid.
    bool minCutSourceSide(IntArray* outVertices);

    // Returns the sum of capacities of original edges from the source side to the sink side.
    // Returns 0 for invalid input or when source equals sink.
    int minCutCapacity() const;

private:
    // Clears the residual arrays and builds forward and reverse arcs for every edge.
    void buildResidual();

    // Appends one arc to the arc arrays and to the adjacency list of its tail vertex.
    void pushArc(int tail, int head, int capacity, int origin, int pair);

    // Resets visited, parent and parent-arc entries before a breadth-first search.
    void resetSearchArrays();

    // Breadth-first search over arcs with positive residual capacity. Returns true if the sink is reached.
    bool breadthFirstSearch();

    // Returns the smallest residual capacity on the path found by the last search.
    int bottleneckOnPath() const;

    // Pushes bottleneck units along the path found by the last search and emits the path events.
    void augmentPath(int bottleneck);

    // Marks the solver as finished and emits MIN_CUT and DONE.
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_arcTo;
    IntArray m_arcCap;
    IntArray m_arcOrigin;
    IntArray m_arcPair;
    IntArray m_parentArc;
    IntArray* m_adjacency;
    IntQueue m_queue;
    int m_source;
    int m_sink;
    int m_vertexCount;
    int m_flowValue;
    bool m_valid;
    bool m_finished;
};

