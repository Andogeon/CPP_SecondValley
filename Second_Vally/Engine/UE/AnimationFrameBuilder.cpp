#include "pch.h"
#include "AnimationFrameBuilder.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

namespace
{
    bool ValidImage(unsigned int W, unsigned int H)
    {
        return W > 0 && H > 0 && W <= 16384 && H <= 16384;
    }
    bool ValidFPS(double FPS)
    {
        return std::isfinite(FPS) && FPS >= 0.1 && FPS <= 240.0;
    }
    bool ValidLayout(unsigned int W, unsigned int H, const AnimationFrames::FGridLayout& L)
    {
        if (!ValidImage(W, H) || L.Columns <= 0 || L.Rows <= 0 || L.Columns > 16384 || L.Rows > 16384 ||
            L.CellWidth <= 0 || L.CellHeight <= 0 || L.CellWidth > 16384 || L.CellHeight > 16384 ||
            L.MarginX < 0 || L.MarginY < 0 || L.SpacingX < 0 || L.SpacingY < 0) return false;
        const auto Right = L.MarginX + static_cast<std::int64_t>(L.Columns - 1) *
            (static_cast<std::int64_t>(L.CellWidth) + L.SpacingX) + L.CellWidth;
        const auto Bottom = L.MarginY + static_cast<std::int64_t>(L.Rows - 1) *
            (static_cast<std::int64_t>(L.CellHeight) + L.SpacingY) + L.CellHeight;
        return Right <= W && Bottom <= H;
    }
    FAnimationFrame Cell(std::int64_t X, std::int64_t Y, int W, int H, double FPS)
    {
        FAnimationFrame Frame;
        Frame.__Source = { static_cast<LONG>(X), static_cast<LONG>(Y), static_cast<LONG>(X + W), static_cast<LONG>(Y + H) };
        Frame.__OriginalSize = { static_cast<double>(W), static_cast<double>(H) };
        Frame.__Pivot = { 0.5, 1.0 };
        Frame.__Duration = 1.0 / FPS;
        return Frame;
    }
}

bool AnimationFrames::ResolveGridLayout(unsigned int W, unsigned int H, const FGridSettings& S,
    FGridLayout& Layout, std::string& Error)
{
    if (!ValidImage(W, H) || S.CellWidth <= 0 || S.CellHeight <= 0 || S.MarginX < 0 || S.MarginY < 0 || S.SpacingX < 0 || S.SpacingY < 0)
    { 
        Error = "Invalid image, cell size, margin or spacing."; 
        return false; 
    }
    
    const auto UsableW = static_cast<std::int64_t>(W) - S.MarginX;
    const auto UsableH = static_cast<std::int64_t>(H) - S.MarginY;
    const auto Columns = UsableW >= S.CellWidth ? 1 + (UsableW - S.CellWidth) /
        (static_cast<std::int64_t>(S.CellWidth) + S.SpacingX) : 0;
    const auto Rows = UsableH >= S.CellHeight ? 1 + (UsableH - S.CellHeight) /
        (static_cast<std::int64_t>(S.CellHeight) + S.SpacingY) : 0;
    
    if (!Columns || !Rows)
    { 
        Error = "No complete grid cell fits in the image."; 
        return false; 
    }
    
    Layout = { static_cast<int>(Columns), static_cast<int>(Rows), S.CellWidth, S.CellHeight,
        S.MarginX, S.MarginY, S.SpacingX, S.SpacingY };
    Error.clear();
    return true;
}

bool AnimationFrames::ResolveCountGridLayout(unsigned int W, unsigned int H, const FCountGridSettings& S,
    FGridLayout& Layout, std::string& Error)
{
    if (!ValidImage(W, H) || S.Columns <= 0 || S.Rows <= 0 ||
        static_cast<unsigned int>(S.Columns) > W || static_cast<unsigned int>(S.Rows) > H)
    { Error = "Grid counts must be positive and no larger than image dimensions."; return false; }
    if (W % S.Columns != 0 || H % S.Rows != 0)
    { Error = "Image dimensions must divide evenly by the grid counts."; return false; }
    Layout = { S.Columns, S.Rows, static_cast<int>(W / S.Columns), static_cast<int>(H / S.Rows), 0, 0, 0, 0 };
    Error.clear();
    return true;
}

bool AnimationFrames::BuildGridRange(unsigned int W, unsigned int H, const FGridLayout& L,
    int StartIndex, int EndIndex, double FPS, std::vector<FAnimationFrame>& Frames, std::string& Error)
{
    if (!ValidLayout(W, H, L) || !ValidFPS(FPS))
    { 
        Error = "Invalid grid layout or FPS (0.1 to 240)."; 
        return false; 
    }
    
    const auto Start = static_cast<std::int64_t>((std::min)(StartIndex, EndIndex));
    const auto End = static_cast<std::int64_t>((std::max)(StartIndex, EndIndex));
    const auto Total = static_cast<std::int64_t>(L.Columns) * L.Rows;
    
    if (Start < 0 || End >= Total || End - Start + 1 > 4096)
    { 
        Error = "Select an inclusive range of 1 to 4096 cells within the grid."; 
        return false; 
    }
    
    std::vector<FAnimationFrame> Result;
    Result.reserve(static_cast<size_t>(End - Start + 1));
    
    const auto StepX = static_cast<std::int64_t>(L.CellWidth) + L.SpacingX;
    const auto StepY = static_cast<std::int64_t>(L.CellHeight) + L.SpacingY;
    
    for (auto Index = Start; Index <= End; ++Index)
        Result.push_back(Cell(L.MarginX + (Index % L.Columns) * StepX,
            L.MarginY + (Index / L.Columns) * StepY, L.CellWidth, L.CellHeight, FPS));
    
    Frames = std::move(Result);
    Error.clear();
    return true;
}

// 텍스처의 가로, 세로, 셋팅, 프레임, 에러 메세지
bool AnimationFrames::BuildGrid(unsigned int W, unsigned int H, const FGridSettings& S,
    std::vector<FAnimationFrame>& Frames, std::string& Error)
{
    FGridLayout Layout;
    
    if (!ResolveGridLayout(W, H, S, Layout, Error)) 
        return false;
    
    const auto Total = static_cast<std::int64_t>(Layout.Columns) * Layout.Rows;
    const auto Count = S.AutoCount ? Total - S.StartCell : S.FrameCount;
    
    if (S.StartCell < 0 || S.StartCell >= Total || Count <= 0 || Count > 4096 || Count > Total - S.StartCell)
    { 
        Error = "Select 1 to 4096 complete cells within the grid."; 
        return false; 
    }
    
    return BuildGridRange(W, H, Layout, S.StartCell, static_cast<int>(S.StartCell + Count - 1), S.FPS, Frames, Error);
}

bool AnimationFrames::BuildCountGrid(unsigned int W, unsigned int H, const FCountGridSettings& S,
    std::vector<FAnimationFrame>& Frames, std::string& Error)
{
    FGridLayout Layout;
    
    if (!ResolveCountGridLayout(W, H, S, Layout, Error)) 
        return false;
    
    if (S.Row < 1 || S.Row > S.Rows || S.StartColumn < 1 || S.StartColumn > S.Columns)
    { 
        Error = "Row and start column are one-based and must be inside the grid."; 
        return false; 
    }
    const int Remaining = S.Columns - S.StartColumn + 1;
    const int Count = S.ToRowEnd ? Remaining : S.FrameCount;
    
    if (Count <= 0 || Count > 4096 || Count > Remaining)
    { 
        Error = "Select 1 to 4096 frames within the requested row."; 
        return false; 
    }
    
    const int Start = (S.Row - 1) * S.Columns + S.StartColumn - 1;
    
    return BuildGridRange(W, H, Layout, Start, Start + Count - 1, S.FPS, Frames, Error);
}

bool AnimationFrames::BuildStrip(unsigned int W, unsigned int H, const FStripSettings& S,
    std::vector<FAnimationFrame>& Frames, std::string& Error)
{
    if (!ValidImage(W, H) || !ValidFPS(S.FPS) || S.CellWidth <= 0 || S.CellHeight <= 0 ||
        S.StartX < 0 || S.StartY < 0 || S.FrameCount <= 0 || S.FrameCount > 4096)
    { 
        Error = "Invalid image, strip coordinates, frame count (1 to 4096) or FPS (0.1 to 240)."; 
        return false; 
    }
    
    std::vector<FAnimationFrame> Result;
    Result.reserve(S.FrameCount);
    
    for (std::int64_t Index = 0; Index < S.FrameCount; ++Index)
    {
        const auto X = S.StartX + Index * static_cast<std::int64_t>(S.StepX);
        const auto Y = S.StartY + Index * static_cast<std::int64_t>(S.StepY);
        
        if (X < 0 || Y < 0 || X + S.CellWidth > W || Y + S.CellHeight > H)
        { 
            Error = "Strip frame " + std::to_string(Index) + " lies outside the image."; 
            return false; 
        }
        
        Result.push_back(Cell(X, Y, S.CellWidth, S.CellHeight, S.FPS));
    }
    Frames = std::move(Result);
    Error.clear();
    return true;
}
