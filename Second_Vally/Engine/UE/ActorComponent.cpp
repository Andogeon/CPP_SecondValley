#include "pch.h"
#include "ActorComponent.h"
#include "Actor.h"
#include "PlayCloneContext.h"
#include <typeinfo>

UActorComponent::UActorComponent(const UActorComponent& _Source)
    : UObject(_Source), __bEnabled(_Source.__bEnabled)
{
}

void UActorComponent::RemapDuplicateReferences(const UActorComponent& _Source)
{
}

void UActorComponent::TickComponent(float _DeltaTime)
{
}

void UActorComponent::BeginPlay()
{
}

void UActorComponent::EndPlay()
{
}

void UActorComponent::InitializeComponent()
{
}

AActor* UActorComponent::GetActor() const
{
    return dynamic_cast<AActor*>(GetOwner());
}

UTransformComponent* UActorComponent::GetTransform()
{
    AActor* Actor = GetActor();
    return Actor != nullptr ? Actor->GetTransform() : nullptr;
}

const UTransformComponent* UActorComponent::GetTransform() const
{
    const AActor* Actor = GetActor();
    return Actor != nullptr ? Actor->GetTransform() : nullptr;
}

void UActorComponent::LateUpdate(float _DeltaTime)
{
}

std::unique_ptr<UActorComponent> UActorComponent::CreatePlayInstance() const
{
    return nullptr;
}

void UActorComponent::CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const
{
    CopyObjectStateTo(_Target);
    _Target.__Owner = _Context.Remap(__Owner);
    _Target.__bEnabled = __bEnabled;
}
