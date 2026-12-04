#pragma once

// Dijkstra's single-source shortest paths as a resumable step machine.
// Uses lazy deletion: the heap may hold stale entries, which are skipped when popped.
// Rejects negative weights at init. Zero-weight edges are allowed.
// Settled flags are stored in AlgoState::visited (StateConst::Visited means settled).
// Selection candidates are computed from distances and settled flags, not from heap contents.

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
    // Creates a search that is finished until init is called.
    Dijkstra();

    // Copying is not allowed, so ownership is never duplicated.
    Dijkstra(const Dijkstra& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    Dijkstra& operator=(const Dijkstra& other) = delete;

    // Starts the search from source. Returns false if the source is invalid (Reason::InvalidInput)
    // or if any edge has a negative weight (Reason::NegativeEdge). state must not be nullptr.
    // log may be nullptr.
    bool init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    // Settles one vertex and relaxes its out-edges. Returns false when no work is left.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the search has finished.
    bool isFinished() const;

    // Returns the shortest known distance to a vertex, or kInfDist if it is unreached or invalid.
    int distanceTo(int vertex) const;

    // Returns the parent of a vertex on its shortest path, or kNull if there is none.
    int parentOf(int vertex) const;

    // Returns true if the vertex has been settled, meaning its distance is final.
    bool isSettled(int vertex) const;

    // Fills outVertices with the path from the source to target and outCost with its cost.
    // Returns false if the target is invalid or unreachable.
    bool pathTo(int target, IntArray* outVertices, int* outCost);

    // Returns the number of unsettled vertices with a finite tentative distance.
    int candidateCount() const;

    // Returns the i-th candidate vertex (in vertex id order). Returns false if i is out of range.
    bool candidateAt(int i, int* outId) const;

    // Fills out with every candidate whose tentative distance equals the minimum. Ties are all valid.
    // Returns false if there are no candidates.
    bool bestChoices(IntArray* out) const;

    // Returns the reason code of the last init call (Reason::Ok after a successful init).
    int lastReason() const;

private:
    // Returns true if vertex is a valid id in the current graph.
    bool isValidVertex(int vertex) const;

    // Returns true if the vertex is unsettled and has a finite tentative distance.
    bool isCandidate(int vertex) const;

    // Relaxes every out-edge of u, pushing improved entries onto the heap.
    void relaxEdgesOf(int u);

    // Marks the search as finished and emits DONE.
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    MinHeap m_heap;
    int m_reason;
    bool m_finished;
};