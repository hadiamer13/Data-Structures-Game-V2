#pragma once

// Independent result checks. Validator works only on plain data (the graph, id arrays, weights and flows).
// It never includes or reads algorithm objects. Each check returns true when the result is valid.
// On failure lastReason() gives a Reason constant from AlgoResult.h.

#include "../../contracts/AlgoResult.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class Validator
{
public:
    // Creates a validator with reason Reason::None.
    Validator();

    // Checks that every visited vertex reaches the source through parent links that are real edges.
    bool checkTraversal(const Graph* g, const IntArray* visited, const IntArray* parent, int source);

    // Checks that path runs from source to target along edges, and that cost equals the sum of the
    // cheapest edge weight between each consecutive pair.
    bool checkPath(const Graph* g, const IntArray* path, int cost, int source, int target);

    // Checks an edge set as a spanning tree (connected graph) or spanning forest, with the given total weight.
    bool checkMst(const Graph* g, const IntArray* edges, int totalWeight, bool isForest);

    // Checks that two MST weights (Kruskal and Prim) agree.
    bool checkMstAgreement(int kruskalWeight, int primWeight);

    // Checks that the order lists each vertex once and that every directed edge goes forward in it.
    bool checkTopoOrder(const Graph* g, const IntArray* order);

    // Checks that colours are 0 or 1 and that no edge joins two vertices of the same colour.
    bool checkBipartite(const Graph* g, const IntArray* colors);

    // Checks that the reported conflict edge joins two vertices with the same colour.
    bool checkBipartiteConflict(const Graph* g, const IntArray* colors, int conflictEdge);

    // Checks that each reported bridge and articulation point increases the component count when removed.
    bool checkCutVertices(const Graph* g, const IntArray* articulation, const IntArray* bridges);

    // Checks capacity limits, conservation at non-terminal vertices, and flowValue == minCutCapacity.
    bool checkMaxFlow(const Graph* g, const IntArray* flowPerEdge, int flowValue, int minCutCapacity,
        int source, int sink);

    // Returns the reason of the last check (Reason::Ok after a pass).
    int lastReason() const;

private:
    // Records a failure reason and returns false.
    bool fail(int reason);

    // Records success and returns true.
    bool pass();

    int m_reason;
};

