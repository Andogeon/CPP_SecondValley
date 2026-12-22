#include "pch.h"
#include "SpriteResolverComponent.h"
#include "PlayCloneContext.h"
#include "Actor.h"
#include "SpriteLibraryComponent.h"
#include "SpriteRendererComponent.h"

USpriteResolverComponent::USpriteResolverComponent()
{
    bCanEverTick = true;
}

USpriteResolverComponent::USpriteResolverComponent(const USpriteResolverComponent& _Other)
    : UActorComponent(_Other)
    , __Category(_Other.__Category)
    , __Label(_Other.__Label)
{
}

void USpriteResolverComponent::RemapDuplicateReferences(const UActorComponent& _Source)
{
    __Library = nullptr;
    __Renderer = nullptr;
    const auto* Source = dynamic_cast<const USpriteResolverComponent*>(&_Source);
    AActor* Actor = GetActor();
    if (Source == nullptr || Actor == nullptr || Source->GetActor() == nullptr) return;
    __Library = Actor->GetDuplicatedComponent(*Source->GetActor(), Source->__Library);
    __Renderer = Actor->GetDuplicatedComponent(*Source->GetActor(), Source->__Renderer);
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

std::unique_ptr<UActorComponent> USpriteResolverComponent::CreatePlayInstance() const
{
    return std::make_unique<USpriteResolverComponent>();
}

void USpriteResolverComponent::CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const
{
    UActorComponent::CopyPlayStateTo(_Target, _Context);
    auto& Target = dynamic_cast<USpriteResolverComponent&>(_Target);
    Target.__Category = __Category;
    Target.__Label = __Label;
    Target.__Library = _Context.Remap(__Library);
    Target.__Renderer = _Context.Remap(__Renderer);
}
