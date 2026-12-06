#pragma once

#include "CoreMinimal.h"


struct ENGINE_API FAnimationFrame
{
    RECT __Source = {};
    FVector2D __OriginalSize = { 0.0, 0.0 };
    FVector2D __TrimOffset = { 0.0, 0.0 };
    FVector2D __Pivot = { 0.5, 0.5 };
    FVector2D __Offset = { 0.0, 0.0 };
    double __Duration = 0.1;
    bool IsValid(unsigned int _TextureWidth, unsigned int _TextureHeight) const;
};
