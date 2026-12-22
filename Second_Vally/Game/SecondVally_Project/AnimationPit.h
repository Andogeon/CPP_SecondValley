#pragma once
#include "UE/Actor.h"

class AAnimationPit final : public AActor
{
    friend class ULevel;
private:
    AAnimationPit();
public:
    bool ContainsBody(const FVector2D& _Center, const FVector2D& _HalfExtent) const;
    void Render() override;
};
