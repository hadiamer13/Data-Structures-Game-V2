#pragma once

#include "../contracts/AlgoEventArray.h"
#include "../contracts/AlgoState.h"
#include "../engine/Graph.h"

struct MissionInfo
{
    const char* id;
    const char* title;
    const char* algorithm;
    const char* kind;
    const char* objective;
};

namespace DemoContent
{
    const MissionInfo* missionAt(int index);
    int missionCount();
    int actAt(int index);
}

class DemoFixture
{
public:
    DemoFixture();
    bool loadMission(int missionIndex);
    bool advance();
    void reset();
    const Graph& graph() const;
    const AlgoState& state() const;
    const AlgoEventArray& events() const;
    int cursor() const;
    bool complete() const;

private:
    void buildEvents();
    void applyEvent(const AlgoEvent& event);
    bool contains(const IntArray& values, int value) const;
    Graph m_graph;
    AlgoState m_state;
    AlgoEventArray m_events;
    int m_missionIndex;
    int m_cursor;
};
