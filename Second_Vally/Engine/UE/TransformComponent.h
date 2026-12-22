#pragma once

#include "ActorComponent.h"
#include "Math/Vector.h"
#include "Math/Vector2D.h"

// One Transform per Actor. XYZ values are stored independently.
// Position.Z is draw depth: larger values are drawn later in this 2D engine.
class ENGINE_API UTransformComponent final : public UActorComponent
{
public:
    UTransformComponent();
    std::unique_ptr<UActorComponent> CreatePlayInstance() const override;
    void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const override;
    DECLARE_DUPLICATE(UTransformComponent)
    UTransformComponent& operator=(const UTransformComponent&) = delete;
    UTransformComponent(UTransformComponent&&) = delete;
    UTransformComponent& operator=(UTransformComponent&&) = delete;

    const FVector& GetPosition() const { return __Position; }
    const FVector& GetScale() const { return __Scale; }
    const FVector& GetRotation() const { return __Rotation; }
    void SetPosition(const FVector& _Position);
    void SetScale(const FVector& _Scale);
    void SetRotation(const FVector& _Rotation);

    // XY movement/collision must preserve depth instead of rebuilding XYZ with Z=0.
    FVector2D GetPosition2D() const { return FVector2D(__Position.X, __Position.Y); }
    FVector2D GetScale2D() const { return FVector2D(__Scale.X, __Scale.Y); }
    double GetRotationZ() const { return __Rotation.Z; }
    void SetPosition2D(const FVector2D& _Position);
    void SetScale2D(const FVector2D& _Scale);
    void SetRotationZ(double _Degrees);

private:
    UTransformComponent(const UTransformComponent&) = default;

    FVector __Position = { 0.0, 0.0, 0.0 };
    FVector __Scale = { 1.0, 1.0, 1.0 };
    // Euler angles in degrees. The current 2D renderer consumes only Rotation.Z.
    FVector __Rotation = { 0.0, 0.0, 0.0 };
};
