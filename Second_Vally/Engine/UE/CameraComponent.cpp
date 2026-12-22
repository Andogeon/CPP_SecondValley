#include "pch.h"
#include "CameraComponent.h"
#include "PlayCloneContext.h"
#include "CameraEngineSystem.h"
#include "TransformComponent.h"
#include "Actor.h"
#include <cmath>
#include <limits>

UCameraComponent::UCameraComponent()
{
	bCanEverTick = false;
}

void UCameraComponent::InitializeComponent()
{
	if (AActor* Actor = GetActor(); Actor != nullptr && GetTransform() == nullptr)
		Actor->AddComponent<UTransformComponent>();
}

UTransformComponent* UCameraComponent::GetTransform() const
{
	AActor* Actor = GetActor();
	return Actor != nullptr ? Actor->GetComponent<UTransformComponent>() : nullptr;
}

UCameraComponent* UCameraComponent::GetMain()
{
	return CameraEngineSystem::GetInstance()->GetMainCamera();
}

bool UCameraComponent::SetOrthographicSize(double _HalfHeight)
{
	if (!std::isfinite(_HalfHeight) || _HalfHeight <= 0.000001)
		return false;
	__OrthographicSize = _HalfHeight;
	return true;
}

bool UCameraComponent::SetViewport(const FCameraViewport& _Viewport)
{
	if (!std::isfinite(_Viewport.X) || !std::isfinite(_Viewport.Y)
		|| !std::isfinite(_Viewport.Width) || !std::isfinite(_Viewport.Height)
		|| _Viewport.X < 0.0 || _Viewport.Y < 0.0 || _Viewport.Width <= 0.0 || _Viewport.Height <= 0.0
		|| _Viewport.X + _Viewport.Width > 1.0 || _Viewport.Y + _Viewport.Height > 1.0)
		return false;
	__Viewport = _Viewport;
	return true;
}

void UCameraComponent::SetDepth(double _Depth)
{
	if (std::isfinite(_Depth))
		__Depth = _Depth;
}

bool UCameraComponent::TryGetView(const FVector2D& _TargetSize, FSceneView& _View) const
{
	_View = {};
	UTransformComponent* Transform = GetTransform();
	if (Transform == nullptr || !std::isfinite(_TargetSize.X) || !std::isfinite(_TargetSize.Y)
		|| _TargetSize.X <= 0.0 || _TargetSize.Y <= 0.0
		|| _TargetSize.X > (std::numeric_limits<LONG>::max)() / 2 || _TargetSize.Y > (std::numeric_limits<LONG>::max)() / 2)
		return false;
	FSceneView View;
	View.Center = Transform->GetPosition2D();
	View.Rotation = Transform->GetRotationZ();
	if (!std::isfinite(View.Center.X) || !std::isfinite(View.Center.Y) || !std::isfinite(View.Rotation))
		return false;
	View.TargetSize = _TargetSize;
	View.PixelRect = {
		static_cast<LONG>(std::lround(__Viewport.X * _TargetSize.X)),
		static_cast<LONG>(std::lround((1.0 - __Viewport.Y - __Viewport.Height) * _TargetSize.Y)),
		static_cast<LONG>(std::lround((__Viewport.X + __Viewport.Width) * _TargetSize.X)),
		static_cast<LONG>(std::lround((1.0 - __Viewport.Y) * _TargetSize.Y)) };
	if (View.PixelRect.right <= View.PixelRect.left || View.PixelRect.bottom <= View.PixelRect.top)
		return false;
	View.PixelsPerUnit = ((View.PixelRect.bottom - View.PixelRect.top) * 0.5) / __OrthographicSize;
	if (!std::isfinite(View.PixelsPerUnit) || View.PixelsPerUnit <= 0.0)
		return false;
	View.CullingMask = __CullingMask;
	View.bValid = true;
	_View = View;
	return true;
}

FVector2D UCameraComponent::WorldToScreenPoint(const FVector2D& _WorldPoint) const
{
	FSceneView View;
	if (!TryGetView(CameraEngineSystem::GetInstance()->GetTargetSize(), View))
		return FVector2D(0.0, 0.0);
	return View.WorldToScreenPoint(_WorldPoint);
}

FVector2D UCameraComponent::ScreenToWorldPoint(const FVector2D& _ScreenPoint) const
{
	FSceneView View;
	if (!TryGetView(CameraEngineSystem::GetInstance()->GetTargetSize(), View))
		return FVector2D(0.0, 0.0);
	return View.ScreenToWorldPoint(_ScreenPoint);
}

std::unique_ptr<UActorComponent> UCameraComponent::CreatePlayInstance() const
{
	return std::make_unique<UCameraComponent>();
}

void UCameraComponent::CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const
{
	UActorComponent::CopyPlayStateTo(_Target, _Context);
	auto& Target = dynamic_cast<UCameraComponent&>(_Target);
	Target.__OrthographicSize = __OrthographicSize;
	Target.__Viewport = __Viewport;
	Target.__Depth = __Depth;
	Target.__CullingMask = __CullingMask;
	Target.__BackgroundColor = __BackgroundColor;
	Target.__bClearBackground = __bClearBackground;
}
