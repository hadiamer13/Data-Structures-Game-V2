#pragma once

// Bridges and articulation points by Tarjan's DFS low-link method, as a resumable step machine.
// Only undirected graphs are valid input. Stepping never recurses: the DFS uses an explicit IntStack
// and a per-vertex next-edge cursor. Parent edges are skipped by edge id, so parallel edges count as cycles.

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class CutFinder
{
public:
    // Creates a finder that is finished until init is called.
    CutFinder();

    // Copying is not allowed, so ownership is never duplicated.
    CutFinder(const CutFinder& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    CutFinder& operator=(const CutFinder& other) = delete;

    // Starts the search. A directed graph is invalid input: the run finishes at once and emits nothing.
    // state must not be nullptr. log may be nullptr.
    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);

    // Examines one edge or finishes one vertex. Returns false when all vertices are done.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the search has finished.
    bool isFinished() const;

    // Returns false for directed input, which this algorithm does not accept.
    bool isValid() const;

    // Returns the discovery time of a vertex, or kNull if it was not reached.
    int discoveryOf(int vertex) const;

    // Returns the low-link value of a vertex, or kNull if it was not reached.
    int lowOf(int vertex) const;

    // Returns true if removing the vertex increases the number of components.
    bool isArticulation(int vertex) const;

    // Returns true if removing the edge increases the number of components.
    bool isBridge(int edgeId) const;

    // Returns the number of articulation points found.
    int articulationCount() const;

    // Returns the number of bridges found.
    int bridgeCount() const;

    // Returns the articulation point at position index, or kNull if out of range.
    int articulationAt(int index) const;

    // Returns the bridge edge id at position index, or kNull if out of range.
    int bridgeAt(int index) const;

private:
    // Starts a DFS from the next undiscovered vertex. Returns false if every vertex is discovered.
    bool startNextRoot();

    // Marks a vertex as discovered, records its parent and edge, and pushes it on the stack.
    void discoverVertex(int vertex, int parent, int edge);

    // Examines one edge of u: skips the parent edge, discovers a new vertex, or updates low-link.
    void examineEdge(int u, int edge);

    // Pops a vertex whose edges are all examined, then updates its parent's low-link and checks cuts.
    void finishVertex(int u);

    // Records a bridge once, identified by its edge id.
    void markBridge(int edge);

    // Records an articulation point once.
    void markArticulation(int vertex);

    // Marks the search as finished and emits DONE.
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_disc;
    IntArray m_low;
    IntArray m_parentEdge;
    IntArray m_nextEdge;
    IntArray m_isArticulation;
    IntArray m_isBridgeEdge;
    IntArray m_articulation;
    IntArray m_bridges;
    IntStack m_stack;
    int m_time;
    int m_scanNext;
    int m_rootChildren;
    bool m_valid;
    bool m_finished;
};