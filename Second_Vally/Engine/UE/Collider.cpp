#include "pch.h"
#include "Collider.h"
#include "PlayCloneContext.h"
#include <typeinfo>
#include "Actor.h"

#include <atomic>
#include <cmath>
#include <numbers>

namespace
{
	std::atomic<uint64_t> GNextColliderID{ 1 };
}

UCollider::UCollider()
	: __ID(GNextColliderID.fetch_add(1, std::memory_order_relaxed))
{
	bCanEverTick = false;
}

UCollider::UCollider(const UCollider& _Other)
	: UActorComponent(_Other)
	, __ID(GNextColliderID.fetch_add(1, std::memory_order_relaxed))
	, __Offset(_Other.__Offset)
	, __Scale(_Other.__Scale)
	, __RotationOffset(_Other.__RotationOffset)
	, __CollisionCount(0)
	, __bEnabled(_Other.__bEnabled)
	, __bUseActorScale(_Other.__bUseActorScale)
{
}

FVector2D UCollider::GetPosition() const
{
	const UTransformComponent* Transform = GetTransform();
	if (Transform == nullptr)
		return __Offset;

	const double Radian = std::remainder(Transform->GetRotationZ(), 360.0) * std::numbers::pi / 180.0;
	const double Cos = std::cos(Radian);
	const double Sin = std::sin(Radian);
	const FVector2D Scale = Transform->GetScale2D();
	const FVector2D Offset(__Offset.X * Scale.X, __Offset.Y * Scale.Y);
	return Transform->GetPosition2D() + FVector2D(Cos * Offset.X - Sin * Offset.Y,
		Sin * Offset.X + Cos * Offset.Y);
}

FVector2D UCollider::GetScale() const
{
	const UTransformComponent* Transform = GetTransform();
	if (__bUseActorScale && GetActor() != nullptr) return GetActor()->GetSize2D();
	if (Transform == nullptr) return __Scale;
	const FVector2D Scale = Transform->GetScale2D();
	return FVector2D(std::abs(__Scale.X * Scale.X), std::abs(__Scale.Y * Scale.Y));
}

double UCollider::GetRotation() const
{
	const UTransformComponent* Transform = GetTransform();
	return (Transform != nullptr ? Transform->GetRotationZ() : 0.0) + __RotationOffset;
}

std::array<FVector2D, 2> UCollider::GetAxes() const
{
	const double Radian = std::remainder(GetRotation(), 360.0) * std::numbers::pi / 180.0;
	const double Cos = std::cos(Radian);
	const double Sin = std::sin(Radian);
	return { FVector2D(Cos, Sin), FVector2D(-Sin, Cos) };
}

std::array<FVector2D, 4> UCollider::GetCorners() const
{
	const FVector2D Center = GetPosition();
	const FVector2D Scale = GetScale();
	const auto Axes = GetAxes();
	const FVector2D X = Axes[0] * (Scale.X * 0.5);
	const FVector2D Y = Axes[1] * (Scale.Y * 0.5);
	return { Center - X - Y, Center + X - Y, Center + X + Y, Center - X + Y };
}

bool UCollider::IsEnabled() const
{
	const AActor* Actor = GetActor();
	return __bEnabled && Actor != nullptr && Actor->IsEnabled();
}

std::unique_ptr<UActorComponent> UCollider::CreatePlayInstance() const
{
	if (typeid(*this) != typeid(UCollider)) return nullptr;
	return std::make_unique<UCollider>();
}

void UCollider::CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const
{
	UActorComponent::CopyPlayStateTo(_Target, _Context);
	auto& Target = dynamic_cast<UCollider&>(_Target);
	Target.__Offset = __Offset;
	Target.__Scale = __Scale;
	Target.__RotationOffset = __RotationOffset;
	Target.__bEnabled = __bEnabled;
	Target.__bUseActorScale = __bUseActorScale;
	Target.__CollisionCount = 0;
}