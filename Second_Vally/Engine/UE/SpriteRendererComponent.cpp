#include "pch.h"
#include "SpriteRendererComponent.h"
#include "Sprite.h"
#include "Texture.h"
#include "Actor.h"
#include <cmath>
#include <limits>
#include <numbers>

USpriteRendererComponent::USpriteRendererComponent()
{
    bCanEverTick = false;
}

bool USpriteRendererComponent::SetPixelScale(double _Scale)
{
    if (!std::isfinite(_Scale) || _Scale <= 0.0) return false;
    __PixelScale = _Scale;
    return true;
}

bool USpriteRendererComponent::SetPivot(const FVector2D& _Pivot)
{
    if (!std::isfinite(_Pivot.X) || !std::isfinite(_Pivot.Y)) return false;
    __Pivot = _Pivot;
    __OverridePivot = true;
    return true;
}

bool USpriteRendererComponent::SetWorldOffset(const FVector2D& _Offset)
{
    if (!std::isfinite(_Offset.X) || !std::isfinite(_Offset.Y)) return false;
    __WorldOffset = _Offset;
    return true;
}

bool USpriteRendererComponent::SetOpacity(float _Opacity)
{
    if (!std::isfinite(_Opacity) || _Opacity < 0.0f || _Opacity > 1.0f) return false;
    __Opacity = _Opacity;
    return true;
}

bool USpriteRendererComponent::SetRotationOffset(double _Degrees)
{
    if (!std::isfinite(_Degrees)) return false;
    __RotationOffset = std::remainder(_Degrees, 360.0);
    return true;
}

bool USpriteRendererComponent::SetRenderMode(ESpriteRenderMode _Mode)
{
    if (_Mode != ESpriteRenderMode::GdiPlus && _Mode != ESpriteRenderMode::AlphaBlend) return false;
    __RenderMode = _Mode;
    return true;
}

bool USpriteRendererComponent::Render() const
{
    const AActor* Actor = GetActor();
    
    if (!IsEnabled() || !Actor || !Actor->IsEnabled() || !__Sprite) 
        return false;
    
    const auto Texture = __Sprite->GetTexture();
    
    if (!Texture) 
        return false;
    
    const auto& Frame = __Sprite->GetFrame();
    const auto& View = Actor->GetRenderView();
    
    /*if (!std::isfinite(Actor->GetTransform()->GetRotationZ()) || !std::isfinite(View.Rotation) ||
        !std::isfinite(View.PixelsPerUnit) || View.PixelsPerUnit <= 0.0)
        return false;*/

    if (!View.bValid || !std::isfinite(Actor->GetTransform()->GetRotationZ()) || !std::isfinite(View.Rotation) || 
        !std::isfinite(View.PixelsPerUnit) || View.PixelsPerUnit <= 0.0) 
        return false;

    const FVector2D Size(Frame.__Source.right - Frame.__Source.left, Frame.__Source.bottom - Frame.__Source.top);
    const FVector2D Pivot = __OverridePivot ? __Pivot : Frame.__Pivot;
    
    FVector2D Local = (Frame.__TrimOffset + Size * 0.5 + Frame.__Offset -
        FVector2D(Frame.__OriginalSize.X * Pivot.X, Frame.__OriginalSize.Y * Pivot.Y)) * __PixelScale;
    
    const bool FlipX = __FlipX != __Sprite->GetFlipX();
    
    // Sprite import direction and instance flip compose around the same pivot.
    if (FlipX) 
        Local.X = -Local.X;
    
    // Sprite-facing correction stays on the renderer; movement/aim/Collider keep Actor rotation.
    const double Rotation = std::remainder(Actor->GetTransform()->GetRotationZ(), 360.0) + __RotationOffset;
    const double Angle = Rotation * std::numbers::pi / 180.0;
    
    const FVector2D World = Actor->GetTransform()->GetPosition2D() + __WorldOffset + FVector2D(
        Local.X * std::cos(Angle) - Local.Y * std::sin(Angle),
        Local.X * std::sin(Angle) + Local.Y * std::cos(Angle));
    
    const auto Center = View.WorldToClientPoint(World);
    const auto Extent = Size * (__PixelScale * View.PixelsPerUnit * 0.5);
    
    const double Bounds[] = { Center.X - Extent.X, Center.Y - Extent.Y, Center.X + Extent.X, Center.Y + Extent.Y };
    for (double Bound : Bounds)
        if (!std::isfinite(Bound) || Bound < (std::numeric_limits<LONG>::min)() + 1.0 ||
            Bound > (std::numeric_limits<LONG>::max)() - 1.0) return false;
    
    const RECT Destination{ static_cast<LONG>(std::lround(Bounds[0])), static_cast<LONG>(std::lround(Bounds[1])),
        static_cast<LONG>(std::lround(Bounds[2])), static_cast<LONG>(std::lround(Bounds[3])) };
    
    return Texture->DrawRegion(Actor->GetRenderTarget(), Frame.__Source, Destination,
        Rotation - View.Rotation, __Tint, __Opacity, FlipX, __ColorRemap, __RenderMode, __UseColorKey, __ColorKey);
}
