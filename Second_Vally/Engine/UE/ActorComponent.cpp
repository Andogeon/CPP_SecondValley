#include "pch.h"
#include "ActorComponent.h"
#include "Actor.h"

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
