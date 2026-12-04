#pragma once

// Bellman-Ford single-source shortest paths as a resumable step machine.
// One step relaxes one arc. A pass is one sweep over every arc. Passes 1 to V-1 relax distances,
// and pass V only checks for a negative cycle. Negative weights are allowed and are never changed here.
// Undirected input is treated as two arcs per edge, so any negative undirected edge forms a negative cycle.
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
    // Creates a search that is finished until init is called.
    BellmanFord();

    // Copying is not allowed, so ownership is never duplicated.
    BellmanFord(const BellmanFord& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    BellmanFord& operator=(const BellmanFord& other) = delete;

    // Starts the search from source. An invalid source finishes at once with Reason::InvalidInput.
    // state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    // Relaxes one arc. Returns false when the search has finished.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the search has finished.
    bool isFinished() const;

    // Returns the current pass: 1 to V-1 while relaxing, V for the negative-cycle check pass.
    int currentPass() const;

    // Returns true if a negative cycle is reachable from the source.
    bool hasNegativeCycle() const;

    // Returns the shortest known distance to a vertex, or kInfDist if it is unreached or invalid.
    int distanceTo(int vertex) const;

    // Returns the parent of a vertex on its shortest path, or kNull if there is none.
    int parentOf(int vertex) const;

    // Fills outVertices with the path from the source to target and outCost with its cost.
    // Returns false if the target is invalid or unreachable, or if a negative cycle is reachable.
    bool pathTo(int target, IntArray* outVertices, int* outCost);

    // Returns the reason code: Reason::Ok, Reason::InvalidInput, or Reason::NegativeCycle.
    int lastReason() const;

private:
    // Returns the edge id used by an arc. Directed graphs have one arc per edge.
    int edgeOfArc(int arc) const;

    // Returns true if an arc runs against its edge direction (undirected graphs only).
    bool isReversedArc(int arc) const;

    // Tries to relax one arc. On the check pass a successful relaxation reports a negative cycle.
    void relaxArc(int arc);

    // Closes the current pass and either starts the next one or finishes the search.
    void endPass();

    // Marks the search as finished and emits DONE.
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    int m_pass;
    int m_arc;
    int m_arcCount;
    int m_reason;
    bool m_changed;
    bool m_negCycle;
    bool m_finished;
};