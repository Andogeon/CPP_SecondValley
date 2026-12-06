#include "pch.h"
#include "TransformComponent.h"

#include <cmath>

UTransformComponent::UTransformComponent()
{
    bCanEverTick = false;
}

void UTransformComponent::SetPosition(const FVector& _Position)
{
    if (std::isfinite(_Position.X) && std::isfinite(_Position.Y) && std::isfinite(_Position.Z))
        __Position = _Position;
}

void UTransformComponent::SetScale(const FVector& _Scale)
{
    if (std::isfinite(_Scale.X) && std::isfinite(_Scale.Y) && std::isfinite(_Scale.Z))
        __Scale = _Scale;
}

void UTransformComponent::SetRotation(const FVector& _Rotation)
{
    if (std::isfinite(_Rotation.X) && std::isfinite(_Rotation.Y) && std::isfinite(_Rotation.Z))
        __Rotation = _Rotation;
}

void UTransformComponent::SetPosition2D(const FVector2D& _Position)
{
    SetPosition(FVector(_Position.X, _Position.Y, __Position.Z));
}

void UTransformComponent::SetScale2D(const FVector2D& _Scale)
{
    SetScale(FVector(_Scale.X, _Scale.Y, __Scale.Z));
}

void UTransformComponent::SetRotationZ(double _Degrees)
{
    SetRotation(FVector(__Rotation.X, __Rotation.Y, _Degrees));
}
