#pragma once

// Minimum spanning forest by Kruskal and by Prim, as resumable step machines.
// Both accept only undirected input. Directed input is reported as Reason::InvalidInput.
// Disconnected graphs produce a minimum spanning forest, one tree per component.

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
    // Creates a builder that is finished until init is called.
    KruskalMst();

    // Copying is not allowed, so ownership is never duplicated.
    KruskalMst(const KruskalMst& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    KruskalMst& operator=(const KruskalMst& other) = delete;

    // Sorts the edges by weight. Directed input finishes at once with Reason::InvalidInput.
    // state must not be nullptr. log may be nullptr.
    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);

    // Considers one edge in sorted order. Returns false when every edge has been considered.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the algorithm has finished.
    bool isFinished() const;

    // Returns the total weight of the accepted edges.
    int totalWeight() const;

    // Returns the number of accepted edges.
    int acceptedCount() const;

    // Returns the accepted edge id at position index, or kNull if out of range.
    int acceptedEdgeAt(int index) const;

    // Returns true if the graph is disconnected, so the result is a forest. Valid after finishing.
    bool isForest() const;

    // Returns the number of edges not yet considered.
    int candidateCount() const;

    // Returns the edge id at the cursor, or kNull when no edges remain.
    int nextCandidateEdge() const;

    // Fills out with the unconsidered edges that join different components and have the smallest weight.
    // Ties are all valid. Returns false if no such edge exists.
    bool bestChoices(IntArray* out) const;

    // Returns the reason code of the last init call.
    int lastReason() const;

private:
    // Returns true if the edge at a sorted position joins two different components.
    bool joinsDifferentSets(int position) const;

    // Records an accepted edge and emits ACCEPT_EDGE.
    void acceptEdge(int edge, int from, int to, int weight);

    // Records a rejected edge and emits REJECT_EDGE.
    void rejectEdge(int edge, int from, int to);

    // Marks the algorithm as finished, sets isForest, and emits DONE.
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
    // Creates a builder that is finished until init is called.
    PrimMst();

    // Copying is not allowed, so ownership is never duplicated.
    PrimMst(const PrimMst& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    PrimMst& operator=(const PrimMst& other) = delete;

    // Starts the first tree at start. Directed or invalid input finishes at once with Reason::InvalidInput.
    // state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int start, AlgoState* state, AlgoEventArray* log);

    // Accepts the cheapest crossing edge, or starts a new tree when the current one is complete.
    // Returns false when every vertex has been placed in a tree.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the algorithm has finished.
    bool isFinished() const;

    // Returns the total weight of the accepted edges.
    int totalWeight() const;

    // Returns the number of accepted edges.
    int acceptedCount() const;

    // Returns the accepted edge id at position index, or kNull if out of range.
    int acceptedEdgeAt(int index) const;

    // Returns true if the graph is disconnected, so the result is a forest. Valid after finishing.
    bool isForest() const;

    // Returns the number of crossing edges: edges with exactly one endpoint in the tree.
    int candidateCount() const;

    // Fills out with the crossing edges that have the smallest weight. Ties are all valid.
    // Returns false if there are no crossing edges.
    bool bestChoices(IntArray* out) const;

    // Returns the reason code of the last init call.
    int lastReason() const;

private:
    // Returns true if the vertex is already in a tree.
    bool isInTree(int vertex) const;

    // Starts a tree at a vertex that is not in any tree yet.
    void startTree(int vertex);

    // Pushes every edge from a vertex that leads outside the tree onto the heap.
    void pushIncident(int vertex);

    // Returns the first vertex not yet in any tree, or kNull if every vertex is placed.
    int nextUntouchedVertex();

    // Records the accepted crossing edge for a heap entry and emits ACCEPT_EDGE.
    void acceptEntry(int entry, int key);

    // Marks the algorithm as finished, sets isForest, and emits DONE.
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