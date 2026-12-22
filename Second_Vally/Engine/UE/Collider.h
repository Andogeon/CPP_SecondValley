#pragma once

#include "ActorComponent.h"
#include "Math/Vector2D.h"
#include <array>
#include <cstdint>

class AActor;

class ENGINE_API UCollider : public UActorComponent
{
	friend class CollisionEngineSystem;

public:
	UCollider();
	std::unique_ptr<UActorComponent> CreatePlayInstance() const override;
	void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const override;
	DECLARE_DUPLICATE(UCollider)
	UCollider& operator=(const UCollider&) = delete;
	UCollider(UCollider&&) = delete;
	UCollider& operator=(UCollider&&) = delete;

	uint64_t GetID() const { return __ID; }
	FVector2D GetPosition() const;
	FVector2D GetScale() const;
	double GetRotation() const;
	double GetRotationOffset() const { return __RotationOffset; }
	void SetRotationOffset(double _Rotation) { __RotationOffset = _Rotation; }
	std::array<FVector2D, 2> GetAxes() const;
	std::array<FVector2D, 4> GetCorners() const;
	void SetOffset(const FVector2D& _Offset) { __Offset = _Offset; }
	const FVector2D& GetOffset() const { return __Offset; }
	const FVector2D& GetLocalScale() const { return __Scale; }
	bool UsesActorScale() const { return __bUseActorScale; }
	void SetScale(const FVector2D& _Scale) { __Scale = _Scale; __bUseActorScale = false; }
	void SetUseActorScale(bool _Enabled) { __bUseActorScale = _Enabled; }

	void SetEnabled(bool _Enabled) override { __bEnabled = _Enabled; }
	bool IsEnabled() const override;

	size_t GetCollisionCount() const { return __CollisionCount; }
	bool IsColliding() const { return __CollisionCount != 0; }

protected:
	UCollider(const UCollider& _Other);

private:
	uint64_t __ID;
	FVector2D __Offset = { 0.0, 0.0 };
	FVector2D __Scale = { 100.0, 100.0 };
	double __RotationOffset = 0.0;
	size_t __CollisionCount = 0;
	bool __bEnabled = true;
	bool __bUseActorScale = true;
};