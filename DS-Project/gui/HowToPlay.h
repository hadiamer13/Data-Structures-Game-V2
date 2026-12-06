#pragma once

namespace HighlightKind
{
    inline const int None = 0;
    inline const int Canvas = 1;
    inline const int Vertex = 2;
    inline const int Run = 3;
    inline const int Step = 4;
    inline const int Restart = 5;
    inline const int StatePanel = 6;
    inline const int EventLog = 7;
    inline const int Hud = 8;
    inline const int Message = 9;
}

namespace HowToTarget
{
    inline const int FirstFrontier = -1;
}

struct HowToPlayStep
{
    const char* title;
    const char* body;
    int highlight;
    int target;
};

namespace HowToPlay
{
    int stepCount(int mission);

    const HowToPlayStep* stepAt(int mission, int index);
}