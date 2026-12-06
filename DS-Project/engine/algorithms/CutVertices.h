#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class CutFinder
{
public:
    CutFinder();

    CutFinder(const CutFinder& other) = delete;

    CutFinder& operator=(const CutFinder& other) = delete;

    void init(const Graph* g, AlgoState* state, AlgoEventArray* log);

    bool step();

    void run();

    bool isFinished() const;

    bool isValid() const;

    int discoveryOf(int vertex) const;

    int lowOf(int vertex) const;

    bool isArticulation(int vertex) const;

    bool isBridge(int edgeId) const;

    int articulationCount() const;

    int bridgeCount() const;

    int articulationAt(int index) const;

    int bridgeAt(int index) const;

private:
    bool startNextRoot();

    void discoverVertex(int vertex, int parent, int edge);

    void examineEdge(int u, int edge);

    void finishVertex(int u);

    void markBridge(int edge);

    void markArticulation(int vertex);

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