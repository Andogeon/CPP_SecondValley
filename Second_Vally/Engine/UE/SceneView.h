#pragma once

#include "CoreMinimal.h"
#include <cstdint>

struct ENGINE_API FSceneView
{
	FVector2D Center = { 0.0, 0.0 };
	FVector2D TargetSize = { 0.0, 0.0 };
	RECT PixelRect = {};
	double Rotation = 0.0;
	double PixelsPerUnit = 1.0;
	uint32_t CullingMask = ~uint32_t{0};
	bool bValid = false;

	FVector2D WorldToClientPoint(const FVector2D& _Point) const;
	FVector2D ClientToWorldPoint(const FVector2D& _Point) const;
	FVector2D WorldToClientVector(const FVector2D& _Vector) const;
	FVector2D WorldToScreenPoint(const FVector2D& _Point) const;
	FVector2D ScreenToWorldPoint(const FVector2D& _Point) const;
	bool ContainsClientPoint(const FVector2D& _Point) const;
	bool IncludesLayer(uint8_t _Layer) const;
	void DrawWorldRectangle(HDC _DC, const FVector2D& _Position, const FVector2D& _Scale, double _Rotation) const;
};
