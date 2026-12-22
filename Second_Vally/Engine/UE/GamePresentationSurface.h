#pragma once

#include <windows.h>
#include <utility>
#include <functional>
#include "GamePresentation.h"
#include "ThirdParty/WIL/include/wil/resource.h"

class FGamePresentationSurface final
{
public:
    FGamePresentationSurface() = default;
    ~FGamePresentationSurface() { Release(); }
    FGamePresentationSurface(const FGamePresentationSurface&) = delete;
    FGamePresentationSurface& operator=(const FGamePresentationSurface&) = delete;

    bool Present(HDC Target, HDC Source, int GameWidth, int GameHeight, int ClientWidth, int ClientHeight, bool AspectFit = true,
        const std::function<void(HDC, const FGamePresentation&)>& Overlay = {})
    {
        const auto Fit = FGamePresentation::AspectFit(GameWidth, GameHeight, ClientWidth, ClientHeight);
        if (!Target || !Source || !Fit.IsValid() || !EnsureBuffer(Target, ClientWidth, ClientHeight))
            return false;

        const RECT Bounds{ 0, 0, ClientWidth, ClientHeight };
        if (!FillRect(__DC.get(), &Bounds, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))))
            return false;
        if (AspectFit)
        {
            if (SetStretchBltMode(__DC.get(), COLORONCOLOR) == 0 ||
                !StretchBlt(__DC.get(), Fit.X, Fit.Y, Fit.Width, Fit.Height,
                    Source, 0, 0, GameWidth, GameHeight, SRCCOPY))
                return false;
        }
        else if (!BitBlt(__DC.get(), 0, 0, GameWidth, GameHeight, Source, 0, 0, SRCCOPY))
            return false;

        if (Overlay)
        {
            auto Output = Fit;
            if (!AspectFit)
            {
                Output.X = Output.Y = 0;
                Output.Width = Output.LogicalWidth = GameWidth;
                Output.Height = Output.LogicalHeight = GameHeight;
                Output.Scale = 1.0;
            }
            const int Saved = SaveDC(__DC.get());
            if (Saved)
            {
                IntersectClipRect(__DC.get(), Output.X, Output.Y, Output.X + Output.Width, Output.Y + Output.Height);
                Overlay(__DC.get(), Output);
                RestoreDC(__DC.get(), Saved);
            }
        }

        return BitBlt(Target, 0, 0, ClientWidth, ClientHeight, __DC.get(), 0, 0, SRCCOPY) != FALSE;
    }

    void Release()
    {
        if (__DC && __OldBitmap) SelectObject(__DC.get(), __OldBitmap);
        __OldBitmap = nullptr;
        __Bitmap.reset();
        __DC.reset();
        __Width = __Height = 0;
    }

private:
    bool EnsureBuffer(HDC Reference, int Width, int Height)
    {
        if (__DC && __Width == Width && __Height == Height) return true;
        wil::unique_hdc NewDC(CreateCompatibleDC(Reference));
        if (!NewDC) return false;
        wil::unique_hbitmap NewBitmap(CreateCompatibleBitmap(Reference, Width, Height));
        if (!NewBitmap) return false;
        HGDIOBJ OldBitmap = SelectObject(NewDC.get(), NewBitmap.get());
        if (!OldBitmap || OldBitmap == HGDI_ERROR) return false;

        Release();
        __DC = std::move(NewDC);
        __Bitmap = std::move(NewBitmap);
        __OldBitmap = OldBitmap;
        __Width = Width;
        __Height = Height;
        return true;
    }

    wil::unique_hdc __DC;
    wil::unique_hbitmap __Bitmap;
    HGDIOBJ __OldBitmap = nullptr;
    int __Width = 0;
    int __Height = 0;
};
