#pragma once

#include "ActorComponent.h"
#include <string>

class USpriteLibraryComponent;
class USpriteRendererComponent;

class ENGINE_API USpriteResolverComponent final : public UActorComponent
{
public:
    USpriteResolverComponent();
    std::unique_ptr<UActorComponent> CreatePlayInstance() const override;
    void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const override;
    DECLARE_DUPLICATE(USpriteResolverComponent)
    void SetLibrary(USpriteLibraryComponent* _Library);
    void SetRenderer(USpriteRendererComponent* _Renderer);
    USpriteLibraryComponent* GetLibrary() const { return __Library; }
    USpriteRendererComponent* GetRenderer() const { return __Renderer; }
    bool SetCategoryAndLabel(const std::string& _Category, const std::string& _Label);
    bool SetLabel(const std::string& _Label);
    const std::string& GetCategory() const { return __Category; }
    const std::string& GetLabel() const { return __Label; }
    bool ResolveSpriteToRenderer();
    void TickComponent(float _DeltaTime) override;
    void RemapDuplicateReferences(const UActorComponent& _Source) override;

private:
    USpriteResolverComponent(const USpriteResolverComponent& _Other);

    // Non-owning bindings to components with the same actor lifetime.
    USpriteLibraryComponent* __Library = nullptr;
    USpriteRendererComponent* __Renderer = nullptr;
    std::string __Category;
    std::string __Label;
};
