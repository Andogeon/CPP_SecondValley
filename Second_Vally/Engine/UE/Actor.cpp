#include "pch.h"
#include "Actor.h"
//#include "EmptyActor.h"
#include "Material.h"
#include "PlayCloneContext.h"
#include <stdexcept>
#include <typeinfo>
#include "Texture.h"
#include "SpriteRendererComponent.h"
#include <algorithm>
#include <cmath>
#include <limits>

AActor::AActor()
{
    CreateDefaultSubobject<UTransformComponent>();
}

AActor::AActor(const AActor& _Source)
    : UObject(_Source), IRenderable(_Source), __Layer(_Source.__Layer), __SortingLayer(_Source.__SortingLayer),
    __bEnabled(_Source.__bEnabled), __bGameplayTickEnabled(_Source.__bGameplayTickEnabled),
    __Material(_Source.__Material), __BaseSize(_Source.__BaseSize),
    __bOverrideBaseSize(_Source.__bOverrideBaseSize)
{
    __Components.reserve(_Source.__Components.size());
    for (const auto& SourceComponent : _Source.__Components)
    {
        std::unique_ptr<UActorComponent> Component(SourceComponent->Duplicate());
        if (!Component) throw std::runtime_error("Component Duplicate returned null.");
        if (typeid(*Component) != typeid(*SourceComponent))
            throw std::logic_error("Component Duplicate must preserve its concrete type.");
        Component->SetOwner(this);
        __Components.push_back(std::move(Component));
    }
    __Transform = GetDuplicatedComponent(_Source, _Source.__Transform);
    if (__Transform == nullptr) throw std::runtime_error("Actor Duplicate is missing its Transform.");
    for (size_t Index = 0; Index < __Components.size(); ++Index)
        __Components[Index]->RemapDuplicateReferences(*_Source.__Components[Index]);
}

void AActor::Render()
{
    RenderMaterial();
}

void AActor::SetMaterial(std::shared_ptr<Material> _Material)
{
    __Material = std::move(_Material);
}

bool AActor::SetBaseSize2D(const FVector2D& _Size)
{
    if (!std::isfinite(_Size.X) || !std::isfinite(_Size.Y) || _Size.X < 0.0 || _Size.Y < 0.0)
        return false;
    __BaseSize = _Size;
    __bOverrideBaseSize = true;
    return true;
}

FVector2D AActor::GetBaseSize2D() const
{
    if (!__bOverrideBaseSize && __Material)
        if (const auto SourceTexture = __Material->GetTexture())
            return FVector2D(SourceTexture->GetWidth(), SourceTexture->GetHeight());
    return __BaseSize;
}

FVector2D AActor::GetSize2D() const
{
    const FVector2D BaseSize = GetBaseSize2D();
    const FVector2D Scale = GetTransform()->GetScale2D();
    return FVector2D(BaseSize.X * std::abs(Scale.X), BaseSize.Y * std::abs(Scale.Y));
}

bool AActor::RenderMaterial() const
{
    return RenderMaterial(FVector2D(0.0, 0.0));
}

bool AActor::RenderMaterial(const FVector2D& _WorldOffset) const
{
    if (!__Material || GetSize2D().X <= 0 || GetSize2D().Y <= 0) return false;
    const FSceneView& View = GetRenderView();
    const FVector2D RenderPosition = View.WorldToClientPoint(GetTransform()->GetPosition2D() + _WorldOffset);
    const FVector2D RenderScale = GetSize2D() * View.PixelsPerUnit;
    const double Bounds[] = { RenderPosition.X - RenderScale.X * 0.5, RenderPosition.Y - RenderScale.Y * 0.5,
        RenderPosition.X + RenderScale.X * 0.5, RenderPosition.Y + RenderScale.Y * 0.5 };
    for (double Bound : Bounds)
        if (!std::isfinite(Bound) || Bound < (std::numeric_limits<LONG>::min)() ||
            Bound >(std::numeric_limits<LONG>::max)()) return false;
    const RECT Destination = { static_cast<LONG>(Bounds[0]), static_cast<LONG>(Bounds[1]),
        static_cast<LONG>(Bounds[2]), static_cast<LONG>(Bounds[3]) };
    const FVector2D Scale = GetTransform()->GetScale2D();
    const double Rotation = GetTransform()->GetRotationZ() - View.Rotation + (Scale.Y < 0.0 ? 180.0 : 0.0);
    return __Material->Draw(GetRenderTarget(), Destination, Rotation, (Scale.X < 0.0) != (Scale.Y < 0.0));
}

void AActor::Tick(float _DeltaTime)
{
}

void AActor::TG_PostUpdateWork(float _DeltaTime)
{
}

void AActor::PreInitializeComponents()
{
}

void AActor::PostInitializeComponents()
{
}

void AActor::BeginPlay()
{
}

void AActor::EndPlay()
{
}

void AActor::Destroy()
{
}

void AActor::Destroyed()
{
}

void AActor::OnCollisionEnter(UCollider* _Other)
{
}

void AActor::OnCollisionStay(UCollider* _Other)
{
}

void AActor::OnCollisionExit(UCollider* _Other)
{
}

void AActor::InitializeComponents()
{
    if (__bComponentsInitialized) return;
    for (size_t Index = 0; Index < __Components.size(); ++Index)
        __Components[Index]->InitializeComponent();
    __bComponentsInitialized = true;
}

void AActor::BeginPlayComponents()
{
    if (__bComponentsBegun) return;
    __bComponentsBegun = true;
    const size_t Count = __Components.size();
    for (size_t Index = 0; Index < Count; ++Index)
        __Components[Index]->BeginPlay();
}

void AActor::EndPlayComponents()
{
    if (!__bComponentsBegun) return;
    __bComponentsBegun = false;
    for (size_t Index = __Components.size(); Index > 0; --Index)
        __Components[Index - 1]->EndPlay();
}

void AActor::TickComponents(float _DeltaTime)
{
    const size_t Count = __Components.size();
    for (size_t Index = 0; Index < Count; ++Index)
        if (__Components[Index]->IsEnabled() && __Components[Index]->IsTickable())
            __Components[Index]->Tick(_DeltaTime);
}

void AActor::LateUpdateComponents(float _DeltaTime)
{
    const size_t Count = __Components.size();
    for (size_t Index = 0; Index < Count; ++Index)
        if (__Components[Index]->IsEnabled() && __Components[Index]->IsTickable())
            __Components[Index]->TG_PostUpdateWork(_DeltaTime);
}

void AActor::RenderComponents()
{
    std::vector<USpriteRendererComponent*> Renderers;
    for (const auto& Component : __Components)
        if (auto* Renderer = dynamic_cast<USpriteRendererComponent*>(Component.get()); Renderer && Renderer->IsEnabled())
            Renderers.push_back(Renderer);
    std::stable_sort(Renderers.begin(), Renderers.end(), [](const auto* _A, const auto* _B)
        {
            return _A->GetSortingOrder() < _B->GetSortingOrder();
        });
    for (auto* Renderer : Renderers) Renderer->Render();
}

std::unique_ptr<AActor> AActor::CreatePlayInstance() const
{
    return nullptr;
}

void AActor::CreatePlayComponents(AActor& _Target, FPlayCloneContext& _Context) const
{
    _Target.__bComponentsInitialized = false;
    _Target.__bComponentsBegun = false;
    _Target.__Transform = nullptr;
    _Target.__Components.clear();
    for (const auto& Source : __Components)
    {
        auto Clone = Source->CreatePlayInstance();
        if (!Clone || typeid(*Source) != typeid(*Clone))
            throw std::runtime_error(std::string("Component does not support Play cloning: ") + typeid(*Source).name());
        Clone->SetOwner(&_Target);
        _Context.Add(Source.get(), Clone.get());
        _Target.__Components.push_back(std::move(Clone));
    }
}

void AActor::CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const
{
    CopyObjectStateTo(_Target);
    _Target.bCanEverRender = bCanEverRender;
    _Target.__Transform = _Context.Remap(__Transform);
    _Target.__bComponentsInitialized = __bComponentsInitialized;
    _Target.__bComponentsBegun = __bComponentsBegun;
    _Target.__Layer = __Layer;
    _Target.__SortingLayer = __SortingLayer;
    _Target.__bEnabled = __bEnabled;
    _Target.__bGameplayTickEnabled = __bGameplayTickEnabled;
    _Target.__Material = _Context.CloneMaterial(__Material);
    _Target.__BaseSize = __BaseSize;
    _Target.__bOverrideBaseSize = __bOverrideBaseSize;
}
