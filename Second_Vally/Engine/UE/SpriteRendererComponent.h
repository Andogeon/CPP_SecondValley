#pragma once

#include "CoreMinimal.h"
#include "ActorComponent.h"
#include "Math/Vector2D.h"
#include "Texture.h"
#include <memory>
#include <utility>
#include <vector>

class Sprite;

struct FSpriteWorldGeometry
{
    FVector2D Center = { 0.0, 0.0 };
    FVector2D Size = { 0.0, 0.0 };
    double Rotation = 0.0;
    bool FlipX = false;
};

class ENGINE_API USpriteRendererComponent final : public UActorComponent
{
public:
    USpriteRendererComponent();
    std::unique_ptr<UActorComponent> CreatePlayInstance() const override;
    void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const override;
    DECLARE_DUPLICATE(USpriteRendererComponent)
    void SetSprite(std::shared_ptr<const Sprite> _Sprite) { __Sprite = std::move(_Sprite); }
    const std::shared_ptr<const Sprite>& GetSprite() const { return __Sprite; }
    bool SetPixelScale(double _Scale);
    double GetPixelScale() const { return __PixelScale; }
    bool SetPivot(const FVector2D& _Pivot);
    bool OverridesPivot() const { return __OverridePivot; }
    const FVector2D& GetPivot() const { return __Pivot; }
    void UseFramePivot() { __OverridePivot = false; }
    bool SetWorldOffset(const FVector2D& _Offset);
    const FVector2D& GetWorldOffset() const { return __WorldOffset; }
    bool SetRotationOffset(double _Degrees);
    double GetRotationOffset() const { return __RotationOffset; }
    void SetSortingOrder(int _Order) { __SortingOrder = _Order; }
    int GetSortingOrder() const { return __SortingOrder; }
    void SetTint(COLORREF _Tint) { __Tint = _Tint; }
    COLORREF GetTint() const { return __Tint; }
    bool SetOpacity(float _Opacity);
    float GetOpacity() const { return __Opacity; }
    void SetFlipX(bool _Flip) { __FlipX = _Flip; }
    bool GetFlipX() const { return __FlipX; }
    void SetColorRemap(const std::vector<FTextureColorRemap>& _Remap) { __ColorRemap = _Remap; }
    const std::vector<FTextureColorRemap>& GetColorRemap() const { return __ColorRemap; }
    bool SetRenderMode(ESpriteRenderMode _Mode);
    ESpriteRenderMode GetRenderMode() const { return __RenderMode; }
    void SetColorKey(COLORREF _Color) { __ColorKey = _Color & 0x00FFFFFFu; __UseColorKey = true; }
    void ClearColorKey() { __UseColorKey = false; }
    bool UsesColorKey() const { return __UseColorKey; }
    COLORREF GetColorKey() const { return __ColorKey; }
    bool TryGetWorldGeometry(FSpriteWorldGeometry& _Geometry) const;
    bool Render() const;

private:
    USpriteRendererComponent(const USpriteRendererComponent&) = default;

    std::shared_ptr<const Sprite> __Sprite;
    std::vector<FTextureColorRemap> __ColorRemap;
    double __PixelScale = 1.0;
    double __RotationOffset = 0.0;
    FVector2D __Pivot = { 0.5, 0.5 };
    FVector2D __WorldOffset = { 0.0, 0.0 };
    COLORREF __Tint = RGB(255, 255, 255);
    float __Opacity = 1.0f;
    ESpriteRenderMode __RenderMode = ESpriteRenderMode::GdiPlus;
    COLORREF __ColorKey = RGB(255, 0, 255);
    bool __UseColorKey = false;
    int __SortingOrder = 0;
    bool __OverridePivot = false;
    bool __FlipX = false;
};
