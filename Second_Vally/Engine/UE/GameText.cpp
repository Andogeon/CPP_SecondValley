#include "pch.h"
#include "GameText.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace
{
    struct FTextCommand
    {
        std::wstring Text;
        FVector2D Anchor{ 0.0, 0.0 };
        FVector2D Offset{ 0.0, 0.0 };
        FVector2D Size{ 0.0, 0.0 };
        RECT Clip{};
        COLORREF Color = RGB(255, 255, 255);
        UINT Flags = 0;
    };

    bool GDeferredText = false;
    std::vector<FTextCommand> GTextCommands;

    LONG Pixel(double Value)
    {
        return static_cast<LONG>(std::clamp(std::round(Value), -10000000.0, 10000000.0));
    }

    void DrawCommand(HDC DC, const FTextCommand& Command, double X, double Y, double Scale)
    {
        SetTextColor(DC, Command.Color);
        if (Command.Size.X > 0.0 && Command.Size.Y > 0.0)
        {
            RECT Rect{ Pixel(X), Pixel(Y), Pixel(X + Command.Size.X * Scale), Pixel(Y + Command.Size.Y * Scale) };
            DrawTextW(DC, Command.Text.c_str(), static_cast<int>(Command.Text.size()), &Rect, Command.Flags);
        }
        else
            TextOutW(DC, Pixel(X), Pixel(Y), Command.Text.c_str(), static_cast<int>(Command.Text.size()));
    }
}

void FGameText::BeginFrame(bool _Deferred)
{
    GTextCommands.clear();
    GDeferredText = _Deferred;
}

void FGameText::Draw(HDC _DC, std::wstring_view _Text, const FVector2D& _Anchor,
    const FVector2D& _Offset, const FVector2D& _Size, UINT _Flags)
{
    if (!_DC || _Text.empty() || !std::isfinite(_Anchor.X) || !std::isfinite(_Anchor.Y)
        || !std::isfinite(_Offset.X) || !std::isfinite(_Offset.Y)
        || !std::isfinite(_Size.X) || !std::isfinite(_Size.Y)) return;
    FTextCommand Command;
    Command.Text.assign(_Text);
    Command.Anchor = _Anchor;
    Command.Offset = _Offset;
    Command.Size = _Size;
    Command.Color = GetTextColor(_DC);
    Command.Flags = _Flags;
    if (GetClipBox(_DC, &Command.Clip) == ERROR) return;
    if (GDeferredText)
        GTextCommands.push_back(std::move(Command));
    else
        DrawCommand(_DC, Command, _Anchor.X + _Offset.X, _Anchor.Y + _Offset.Y, 1.0);
}

void FGameText::Draw(HDC _DC, std::string_view _Text, const FVector2D& _Anchor,
    const FVector2D& _Offset, const FVector2D& _Size, UINT _Flags)
{
    const int Count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, _Text.data(), static_cast<int>(_Text.size()), nullptr, 0);
    if (Count <= 0) return;
    std::wstring Text(static_cast<size_t>(Count), wchar_t{});
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, _Text.data(), static_cast<int>(_Text.size()), Text.data(), Count);
    Draw(_DC, std::wstring_view(Text), _Anchor, _Offset, _Size, _Flags);
}

void FGameText::Render(HDC _DC, const FGamePresentation& _Presentation)
{
    if (!_DC || !_Presentation.IsValid() || GTextCommands.empty()) return;
    const double TextScale = (std::max)(_Presentation.Scale, double(MinimumFontHeight) / LogicalFontHeight);
    const int FontHeight = (std::max)(MinimumFontHeight, static_cast<int>(std::lround(LogicalFontHeight * TextScale)));
    HFONT Font = CreateFontW(-FontHeight, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, TEXT("Malgun Gothic"));
    if (!Font) return;
    const int Saved = SaveDC(_DC);
    if (!Saved) { DeleteObject(Font); return; }
    SelectObject(_DC, Font);
    SetBkMode(_DC, TRANSPARENT);
    for (const auto& Command : GTextCommands)
    {
        double X = 0.0, Y = 0.0, Left = 0.0, Top = 0.0, Right = 0.0, Bottom = 0.0;
        _Presentation.GameToClientPoint(Command.Anchor.X, Command.Anchor.Y, X, Y);
        _Presentation.GameToClientPoint(Command.Clip.left, Command.Clip.top, Left, Top);
        _Presentation.GameToClientPoint(Command.Clip.right, Command.Clip.bottom, Right, Bottom);
        const int ClipSaved = SaveDC(_DC);
        if (!ClipSaved) continue;
        IntersectClipRect(_DC, Pixel(Left), Pixel(Top), Pixel(Right), Pixel(Bottom));
        DrawCommand(_DC, Command, X + Command.Offset.X * TextScale, Y + Command.Offset.Y * TextScale, TextScale);
        RestoreDC(_DC, ClipSaved);
    }
    RestoreDC(_DC, Saved);
    DeleteObject(Font);
}