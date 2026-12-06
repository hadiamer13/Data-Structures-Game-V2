#pragma once

#include "../../contracts/AlgoEventArray.h"
#include "../../contracts/AlgoState.h"
#include "../../contracts/Containers.h"
#include "../../contracts/Types.h"
#include "../Graph.h"

class EdmondsKarp
{
public:
    EdmondsKarp();

    ~EdmondsKarp();

    EdmondsKarp(const EdmondsKarp& other) = delete;

    EdmondsKarp& operator=(const EdmondsKarp& other) = delete;

    void init(const Graph* g, int source, int sink, AlgoState* state, AlgoEventArray* log);

    bool step();

    void run();

    bool isFinished() const;

    int flowValue() const;

    int flowOnEdge(int edgeId) const;

    int residualCapacity(int residualIndex) const;

    bool minCutSourceSide(IntArray* outVertices);

    int minCutCapacity() const;

private:
    void buildResidual();

    void pushArc(int tail, int head, int capacity, int origin, int pair);

    void resetSearchArrays();

    bool breadthFirstSearch();

    int bottleneckOnPath() const;

    void augmentPath(int bottleneck);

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
