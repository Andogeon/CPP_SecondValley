#include "pch.h"
#include "SpriteResolverComponent.h"
#include "SpriteLibraryComponent.h"
#include "SpriteRendererComponent.h"

USpriteResolverComponent::USpriteResolverComponent()
{
    bCanEverTick = true;
}

void USpriteResolverComponent::SetLibrary(USpriteLibraryComponent* _Library)
{
    __Library = _Library;
    ResolveSpriteToRenderer();
}

void USpriteResolverComponent::SetRenderer(USpriteRendererComponent* _Renderer)
{
    __Renderer = _Renderer;
    ResolveSpriteToRenderer();
}

bool USpriteResolverComponent::SetCategoryAndLabel(const std::string& _Category, const std::string& _Label)
{
    __Category = _Category;
    __Label = _Label;
    return ResolveSpriteToRenderer();
}

bool USpriteResolverComponent::SetLabel(const std::string& _Label)
{
    __Label = _Label;
    return ResolveSpriteToRenderer();
}

bool USpriteResolverComponent::ResolveSpriteToRenderer()
{
    if (!IsEnabled() || !__Renderer) return false;
    auto Sprite = __Library ? __Library->Resolve(__Category, __Label) : nullptr;
    __Renderer->SetSprite(Sprite);
    return Sprite != nullptr;
}

void USpriteResolverComponent::TickComponent(float _DeltaTime)
{
    UNREFERENCED_PARAMETER(_DeltaTime);
    // Resolving never advances time. Refresh even when animation is paused or unchanged.
    ResolveSpriteToRenderer();
}
