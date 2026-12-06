#pragma once
#include "UE/Actor.h"
#include "AnimationPreviewCycle.h"
#include <array>
#include <memory>
#include <string>

class UAnimatorComponent;
class USpriteLibraryComponent;
class USpriteResolverComponent;
class USpriteRendererComponent;
struct FFarmerAppearanceAssets;

class ACustomizableFarmer final : public AActor
{
    friend class ULevel;
private:
    ACustomizableFarmer();
public:
    bool Configure(bool _Controlled = true);
    bool SetAppearance(size_t _Shirt, size_t _Pants, size_t _Hair, size_t _Hat, size_t _Skin = 0);
    void SetColorVariant(size_t _Variant);
    void Tick(float _DeltaTime) override;
    void Render() override;
    UAnimatorComponent* GetAnimator() const { return __Animator; }
    USpriteLibraryComponent* GetSpriteLibrary() const { return __Library; }
    const std::array<USpriteRendererComponent*, 6>& GetSpriteRenderers() const { return __Renderers; }
    const std::array<size_t, 5>& GetAppearance() const { return __Appearance; }
private:
    UAnimatorComponent* __Animator = nullptr;
    USpriteLibraryComponent* __Library = nullptr;
    std::array<USpriteRendererComponent*, 6> __Renderers{};
    std::array<USpriteResolverComponent*, 6> __Resolvers{};
    std::shared_ptr<const FFarmerAppearanceAssets> __Assets;
    std::array<size_t, 5> __Appearance{};
    size_t __ColorVariant = 0;
    std::string __Direction = "down";
    bool __Controlled = true;
    FAnimationPreviewCycle __PreviewCycle;
};
