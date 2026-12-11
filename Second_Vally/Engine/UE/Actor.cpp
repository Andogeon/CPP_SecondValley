#include "pch.h"
#include "Actor.h"
#include "Material.h"
#include "SpriteRendererComponent.h"
#include <algorithm>
#include <cmath>
#include <limits>

AActor::AActor()
{
    CreateDefaultSubobject<UTransformComponent>();
}

void AActor::Render()
{
    RenderMaterial();
}

void AActor::SetMaterial(std::shared_ptr<Material> _Material)
{
    __Material = std::move(_Material);
}

bool AActor::RenderMaterial() const
{
    return RenderMaterial(FVector2D(0.0, 0.0));
}

bool AActor::RenderMaterial(const FVector2D& _WorldOffset) const
{
    if (!__Material || GetTransform()->GetScale2D().X <= 0 || GetTransform()->GetScale2D().Y <= 0) 
        return false;
    
    const FSceneView& View = GetRenderView();
    
    const FVector2D RenderPosition = View.WorldToClientPoint(GetTransform()->GetPosition2D() + _WorldOffset);
    const FVector2D RenderScale = GetTransform()->GetScale2D() * View.PixelsPerUnit;
    
    const double Bounds[] = { RenderPosition.X - RenderScale.X * 0.5, RenderPosition.Y - RenderScale.Y * 0.5,
        RenderPosition.X + RenderScale.X * 0.5, RenderPosition.Y + RenderScale.Y * 0.5 };
    
    for (double Bound : Bounds)
        if (!std::isfinite(Bound) || Bound < (std::numeric_limits<LONG>::min)() || Bound > (std::numeric_limits<LONG>::max)()) 
            return false;
    
    const RECT Destination = { static_cast<LONG>(Bounds[0]), static_cast<LONG>(Bounds[1]),
        static_cast<LONG>(Bounds[2]), static_cast<LONG>(Bounds[3]) };
    
    return __Material->Draw(GetRenderTarget(), Destination, GetTransform()->GetRotationZ() - View.Rotation);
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
	if (__bComponentsInitialized) 
        return;
	
    for (size_t Index = 0; Index < __Components.size(); ++Index)
		__Components[Index]->InitializeComponent();
	
    __bComponentsInitialized = true;
}

void AActor::BeginPlayComponents()
{
	if (__bComponentsBegun) 
        return;
	
    __bComponentsBegun = true;
	
    const size_t Count = __Components.size();
	
    for (size_t Index = 0; Index < Count; ++Index)
		__Components[Index]->BeginPlay();
}

void AActor::EndPlayComponents()
{
	if (!__bComponentsBegun) 
        return;
	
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
    
    for (auto* Renderer : Renderers) 
        Renderer->Render();
}
