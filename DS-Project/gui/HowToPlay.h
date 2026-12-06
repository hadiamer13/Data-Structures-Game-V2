#pragma once

// GUI-only "How to play" step data. Plain C++ with no SFML types.
// Highlight kinds name on-screen elements; the GUI resolves them to rectangles.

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

// Target values used with HighlightKind::Vertex.
namespace HowToTarget
{
    // Highlight the first district in the current frontier (falls back to the canvas if empty).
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
    // Returns the number of steps for a mission index (0 to 9), or 0 if the mission has none.
    int stepCount(int mission);

    // Returns the step at index, or nullptr if either index is out of range.
    const HowToPlayStep* stepAt(int mission, int index);
}