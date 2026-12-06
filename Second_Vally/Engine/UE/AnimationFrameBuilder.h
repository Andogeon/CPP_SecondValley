#pragma once

#include "Animation.h"
#include <string>
#include <vector>

// Runtime frame-coordinate construction. No input device, window or Editor dependency.
namespace AnimationFrames
{
    struct FGridSettings
    {
        int CellWidth = 32, CellHeight = 32;
        int MarginX = 0, MarginY = 0, SpacingX = 0, SpacingY = 0;
        int StartCell = 0, FrameCount = 1;
        bool AutoCount = false;
        double FPS = 10.0;
    };
    struct FCountGridSettings
    {
        int Columns = 1, Rows = 1;
        // Row and StartColumn are one-based; BuildGridRange indexes are zero-based.
        int Row = 1, StartColumn = 1, FrameCount = 1;
        bool ToRowEnd = true;
        double FPS = 10.0;
    };
    struct FStripSettings
    {
        int StartX = 0, StartY = 0, CellWidth = 32, CellHeight = 32;
        int StepX = 32, StepY = 0, FrameCount = 1;
        double FPS = 10.0;
    };
    struct FGridLayout
    {
        int Columns = 0, Rows = 0, CellWidth = 0, CellHeight = 0;
        int MarginX = 0, MarginY = 0, SpacingX = 0, SpacingY = 0;
    };

    ENGINE_API bool ResolveGridLayout(unsigned int _Width, unsigned int _Height,
        const FGridSettings& _Settings, FGridLayout& _Layout, std::string& _Error);
    ENGINE_API bool ResolveCountGridLayout(unsigned int _Width, unsigned int _Height,
        const FCountGridSettings& _Settings, FGridLayout& _Layout, std::string& _Error);
    // Inclusive row-major range. Reversed endpoints are normalized to ascending order.
    ENGINE_API bool BuildGridRange(unsigned int _Width, unsigned int _Height, const FGridLayout& _Layout,
        int _StartIndex, int _EndIndex, double _FPS, std::vector<FAnimationFrame>& _Frames, std::string& _Error);
    ENGINE_API bool BuildGrid(unsigned int _Width, unsigned int _Height, const FGridSettings& _Settings,
        std::vector<FAnimationFrame>& _Frames, std::string& _Error);
    ENGINE_API bool BuildCountGrid(unsigned int _Width, unsigned int _Height, const FCountGridSettings& _Settings,
        std::vector<FAnimationFrame>& _Frames, std::string& _Error);
    ENGINE_API bool BuildStrip(unsigned int _Width, unsigned int _Height, const FStripSettings& _Settings,
        std::vector<FAnimationFrame>& _Frames, std::string& _Error);
    // All builders preserve the previous output on failure. Each output frame has a bottom-center pivot.
}
