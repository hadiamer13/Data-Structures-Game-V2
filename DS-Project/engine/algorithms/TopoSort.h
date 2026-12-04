#pragma once

// Kahn's topological sort as a resumable step machine.
// Each step removes one vertex with indegree 0 from the queue and releases its out-edges.
// Stepping code never recurses. Progress lives in member variables.

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class KahnTopoSort
{
public:
    // Creates a sort that is finished until init is called.
    KahnTopoSort();

    // Copying is not allowed, so ownership is never duplicated.
    KahnTopoSort(const KahnTopoSort& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    KahnTopoSort& operator=(const KahnTopoSort& other) = delete;

    // Starts the sort. state must not be nullptr. log may be nullptr.
    // An undirected graph is invalid input: the run finishes at once, emits nothing,
    // and reports hasCycle() == true with orderCount() == 0.
    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);

    // Processes one vertex from the queue. Returns false when the sort has finished.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the sort has finished.
    bool isFinished() const;

    // Returns true if the graph has a directed cycle or the input was invalid. Valid after finishing.
    bool hasCycle() const;

    // Returns the number of vertices placed in the topological order.
    int orderCount() const;

    // Returns the vertex at position index in the order, or kNull if out of range.
    int orderAt(int index) const;

private:
    // Marks the run finished, reports a cycle if vertices are left, and emits DONE.
    void finish();

    // Decreases the indegree of each target of u's out-edges and queues those that reach zero.
    void releaseOutEdges(int u);

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntArray m_indegree;
    IntArray m_order;
    IntQueue m_queue;
    bool m_finished;
    bool m_cycle;
};