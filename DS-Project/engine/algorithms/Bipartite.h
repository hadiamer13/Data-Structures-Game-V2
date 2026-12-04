#pragma once

// Bipartite check by BFS two-colouring, as a resumable step machine.
// Colours are stored in AlgoState::color (0, 1, or kNull for uncoloured).
// Disconnected graphs are handled by starting a new BFS from each uncoloured vertex.
// Only undirected graphs are valid input. A directed graph is reported as not bipartite.

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class BipartiteChecker
{
public:
    // Creates a checker that is finished until init is called.
    BipartiteChecker();

    // Copying is not allowed, so ownership is never duplicated.
    BipartiteChecker(const BipartiteChecker& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    BipartiteChecker& operator=(const BipartiteChecker& other) = delete;

    // Starts the check. Colours the source first if it is a valid vertex; otherwise the
    // scan starts at vertex 0. state must not be nullptr. log may be nullptr.
    void init(const Graph* g, int source, AlgoState* state, AlgoEventArray* log);

    // Colours the neighbours of one queued vertex, or starts the next component.
    // Returns false when the check has finished.
    bool step();

    // Calls step until it returns false.
    void run();

    // Returns true once the check has finished.
    bool isFinished() const;

    // Returns true if no edge joins two vertices of the same colour.
    bool isBipartite() const;

    // Returns the colour (0 or 1) of a vertex, or kNull if it is uncoloured.
    int colorOf(int vertex) const;

    // Returns the edge that proved the graph is not bipartite, or kNull if there is none.
    int conflictEdge() const;

private:
    // Colours a vertex and queues it for processing. Emits COLOR.
    void colourVertex(int vertex, int colour);

    // Starts a BFS from the next uncoloured vertex. Returns false if every vertex is coloured.
    bool startNextComponent();

    // Colours or checks each neighbour of u. Returns false if a conflict was found.
    bool processVertex(int u);

    // Marks the check as finished and emits DONE.
    void finish();

    const Graph* m_graph;
    AlgoState* m_state;
    AlgoEventArray* m_log;
    IntQueue m_queue;
    int m_scanNext;
    int m_conflictEdge;
    bool m_bipartite;
    bool m_finished;
};