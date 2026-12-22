#include "pch.h"
#include "AnimationPit.h"

AAnimationPit::AAnimationPit()
{
    GetTransform()->SetPosition2D({ 960.0, 540.0 });
    GetTransform()->SetScale2D({ 220.0, 160.0 });
    bCanEverTick = false;
}

bool AAnimationPit::ContainsBody(const FVector2D& _Center, const FVector2D& _HalfExtent) const
{
    return _Center.X - _HalfExtent.X >= GetTransform()->GetPosition2D().X - GetTransform()->GetScale2D().X * 0.5 &&
        _Center.X + _HalfExtent.X <= GetTransform()->GetPosition2D().X + GetTransform()->GetScale2D().X * 0.5 &&
        _Center.Y - _HalfExtent.Y >= GetTransform()->GetPosition2D().Y - GetTransform()->GetScale2D().Y * 0.5 &&
        _Center.Y + _HalfExtent.Y <= GetTransform()->GetPosition2D().Y + GetTransform()->GetScale2D().Y * 0.5;
}

void AAnimationPit::Render()
{
    HDC DC = GetRenderTarget();
    if (!DC) return;
    const int Saved = SaveDC(DC);
    if (!Saved) return;
    SelectObject(DC, GetStockObject(DC_BRUSH));
    SelectObject(DC, GetStockObject(DC_PEN));
    SetDCBrushColor(DC, RGB(7, 10, 17));
    SetDCPenColor(DC, RGB(220, 160, 65));
    GetRenderView().DrawWorldRectangle(DC, GetTransform()->GetPosition2D(), GetTransform()->GetScale2D(), 0.0);
    SetBkMode(DC, TRANSPARENT);
    SetTextColor(DC, RGB(235, 180, 95));
    const auto Point = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D());
    const wchar_t* Text = TEXT("PIT / FULL BODY INSIDE");
    TextOutW(DC, static_cast<int>(Point.X) - 83, static_cast<int>(Point.Y - GetTransform()->GetScale2D().Y * GetRenderView().PixelsPerUnit * 0.5) - 20, Text, static_cast<int>(wcslen(Text)));
    RestoreDC(DC, Saved);
}
