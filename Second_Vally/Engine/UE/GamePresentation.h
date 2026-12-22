#pragma once

#include <algorithm>
#include <cmath>

struct FGamePresentation final
{
    int LogicalWidth = 0;
    int LogicalHeight = 0;
    int X = 0;
    int Y = 0;
    int Width = 0;
    int Height = 0;
    double Scale = 0.0;

    bool IsValid() const
    {
        return LogicalWidth > 0 && LogicalHeight > 0 && Width > 0 && Height > 0
            && std::isfinite(Scale) && Scale > 0.0;
    }

    static FGamePresentation AspectFit(int GameWidth, int GameHeight, int ClientWidth, int ClientHeight)
    {
        FGamePresentation Result;
        if (GameWidth <= 0 || GameHeight <= 0 || ClientWidth <= 0 || ClientHeight <= 0) return Result;
        Result.LogicalWidth = GameWidth;
        Result.LogicalHeight = GameHeight;
        Result.Scale = (std::min)(static_cast<double>(ClientWidth) / GameWidth,
            static_cast<double>(ClientHeight) / GameHeight);
        Result.Width = (std::clamp)(static_cast<int>(std::lround(GameWidth * Result.Scale)), 1, ClientWidth);
        Result.Height = (std::clamp)(static_cast<int>(std::lround(GameHeight * Result.Scale)), 1, ClientHeight);
        Result.X = (ClientWidth - Result.Width) / 2;
        Result.Y = (ClientHeight - Result.Height) / 2;
        return Result;
    }

    bool ClientToGamePoint(double ClientX, double ClientY, double& GameX, double& GameY) const
    {
        if (!IsValid() || !std::isfinite(ClientX) || !std::isfinite(ClientY)
            || ClientX < X || ClientY < Y || ClientX >= static_cast<double>(X) + Width
            || ClientY >= static_cast<double>(Y) + Height) return false;
        GameX = (ClientX - X) * LogicalWidth / Width;
        GameY = (ClientY - Y) * LogicalHeight / Height;
        return true;
    }

    bool GameToClientPoint(double GameX, double GameY, double& ClientX, double& ClientY) const
    {
        if (!IsValid() || !std::isfinite(GameX) || !std::isfinite(GameY)) return false;
        ClientX = X + GameX * Width / LogicalWidth;
        ClientY = Y + GameY * Height / LogicalHeight;
        return true;
    }
};