#include "pch.h"
#include "SceneView.h"
#include <cmath>
#include <limits>
#include <numbers>

FVector2D FSceneView::WorldToClientVector(const FVector2D& _Vector) const
{
	if (!bValid)
		return _Vector;
	const double Radians = std::remainder(Rotation, 360.0) * std::numbers::pi / 180.0;
	const double Cos = std::cos(Radians), Sin = std::sin(Radians);
	return FVector2D(Cos * _Vector.X + Sin * _Vector.Y,
		-Sin * _Vector.X + Cos * _Vector.Y) * PixelsPerUnit;
}

FVector2D FSceneView::WorldToClientPoint(const FVector2D& _Point) const
{
	if (!bValid)
		return _Point;
	return WorldToClientVector(_Point - Center) + FVector2D(
		(PixelRect.left + PixelRect.right) * 0.5, (PixelRect.top + PixelRect.bottom) * 0.5);
}

FVector2D FSceneView::ClientToWorldPoint(const FVector2D& _Point) const
{
	if (!bValid)
		return _Point;
	const FVector2D Local = (_Point - FVector2D(
		(PixelRect.left + PixelRect.right) * 0.5, (PixelRect.top + PixelRect.bottom) * 0.5)) / PixelsPerUnit;
	const double Radians = std::remainder(Rotation, 360.0) * std::numbers::pi / 180.0;
	const double Cos = std::cos(Radians), Sin = std::sin(Radians);
	return Center + FVector2D(Cos * Local.X - Sin * Local.Y, Sin * Local.X + Cos * Local.Y);
}

FVector2D FSceneView::WorldToScreenPoint(const FVector2D& _Point) const
{
	const FVector2D Client = WorldToClientPoint(_Point);
	return FVector2D(Client.X, TargetSize.Y - Client.Y);
}

FVector2D FSceneView::ScreenToWorldPoint(const FVector2D& _Point) const
{
	return ClientToWorldPoint(FVector2D(_Point.X, TargetSize.Y - _Point.Y));
}

bool FSceneView::ContainsClientPoint(const FVector2D& _Point) const
{
	return bValid && _Point.X >= PixelRect.left && _Point.X < PixelRect.right
		&& _Point.Y >= PixelRect.top && _Point.Y < PixelRect.bottom;
}

bool FSceneView::IncludesLayer(uint8_t _Layer) const
{
	return _Layer < 32 && (CullingMask & (uint32_t{1} << _Layer)) != 0;
}

void FSceneView::DrawWorldRectangle(HDC _DC, const FVector2D& _Position, const FVector2D& _Scale, double _Rotation) const
{
	const double Radians = std::remainder(_Rotation, 360.0) * std::numbers::pi / 180.0;
	const double Cos = std::cos(Radians), Sin = std::sin(Radians);
	const FVector2D Corners[] = {
		{ -_Scale.X * 0.5, -_Scale.Y * 0.5 }, { _Scale.X * 0.5, -_Scale.Y * 0.5 },
		{ _Scale.X * 0.5, _Scale.Y * 0.5 }, { -_Scale.X * 0.5, _Scale.Y * 0.5 } };
	POINT Points[4];
	for (size_t Index = 0; Index < 4; ++Index)
	{
		const FVector2D Local = Corners[Index];
		const FVector2D Screen = WorldToClientPoint(_Position + FVector2D(
			Cos * Local.X - Sin * Local.Y, Sin * Local.X + Cos * Local.Y));
		if (!std::isfinite(Screen.X) || !std::isfinite(Screen.Y)
			|| Screen.X < (std::numeric_limits<LONG>::min)() || Screen.X > (std::numeric_limits<LONG>::max)()
			|| Screen.Y < (std::numeric_limits<LONG>::min)() || Screen.Y > (std::numeric_limits<LONG>::max)())
			return;
		Points[Index] = { static_cast<LONG>(Screen.X), static_cast<LONG>(Screen.Y) };
	}
	Polygon(_DC, Points, 4);
}
