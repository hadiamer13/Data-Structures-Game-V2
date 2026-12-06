#pragma once

#include "../../contracts/AlgoResult.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class Validator
{
public:
    Validator();

    bool checkTraversal(const Graph* g, const IntArray* visited, const IntArray* parent, int source);

    bool checkPath(const Graph* g, const IntArray* path, int cost, int source, int target);

    bool checkMst(const Graph* g, const IntArray* edges, int totalWeight, bool isForest);

    bool checkMstAgreement(int kruskalWeight, int primWeight);

    bool checkTopoOrder(const Graph* g, const IntArray* order);

    bool checkBipartite(const Graph* g, const IntArray* colors);

    bool checkBipartiteConflict(const Graph* g, const IntArray* colors, int conflictEdge);

    bool checkCutVertices(const Graph* g, const IntArray* articulation, const IntArray* bridges);

    bool checkMaxFlow(const Graph* g, const IntArray* flowPerEdge, int flowValue, int minCutCapacity,
        int source, int sink);

    int lastReason() const;

private:
    bool fail(int reason);

    bool pass();

    int m_reason;
};
