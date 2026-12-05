#pragma once

struct MissionInfo
{
    const char* id;
    const char* title;
    const char* algorithm;
    const char* kind;
    const char* objective;
};

namespace MissionCatalog
{
    const MissionInfo* missionAt(int index);
    int missionCount();
    int actAt(int index);
}
