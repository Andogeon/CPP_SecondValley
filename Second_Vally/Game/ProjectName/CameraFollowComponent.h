#pragma once

#include "UE/ActorComponent.h"
#include "UE/Math/Vector2D.h"

class UCameraFollowComponent final : public UActorComponent
{
public:
	void SetTarget(AActor* _Target);
	void LateUpdate(float _DeltaTime) override;
	void EndPlay() override;

private:
	AActor* __Target = nullptr;
	FVector2D __LastTargetPosition = { 0.0, 0.0 };
	FVector2D __PanStart = { 0.0, 0.0 };
	FVector2D __PanEnd = { 0.0, 0.0 };
	float __PanElapsed = 5.0f;
	static constexpr float __PanDuration = 5.0f;
	bool __bFollowing = false;
};
