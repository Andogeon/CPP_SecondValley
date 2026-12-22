#include "pch.h"
#include "CameraEngineSystem.h"
#include "CameraComponent.h"
#include "CollisionEngineSystem.h"
#include "LaunchEngineLoop.h"
#include "LevelEngineSystem.h"
#include "PathEngineSystem.h"
#include <algorithm>
#include <cmath>

HRESULT CameraEngineSystem::Initialize()
{
	bCanEverTick = false;
	bCanEverRender = true;
	__TargetSize = { 1920.0, 1080.0 };
	__TransparencySortAxis = PathEngineSystem::GetInstance()->GetTransparencySortAxis();
	IRenderable::SetRenderView({});
	return S_OK;
}

void CameraEngineSystem::Deinitialize()
{
	IRenderable::SetRenderView({});
}

void CameraEngineSystem::Tick(float _DeltaTime)
{
}

void CameraEngineSystem::TG_PostUpdateWork(float _DeltaTime)
{
}

void CameraEngineSystem::SetTargetSize(const FVector2D& _Size)
{
	if (std::isfinite(_Size.X) && std::isfinite(_Size.Y) && _Size.X > 0.0 && _Size.Y > 0.0)
		__TargetSize = _Size;
}

void CameraEngineSystem::SetTransparencySortAxis(const FVector& _Axis)
{
	if (std::isfinite(_Axis.X) && std::isfinite(_Axis.Y) && std::isfinite(_Axis.Z) &&
		(_Axis.X != 0.0 || _Axis.Y != 0.0 || _Axis.Z != 0.0))
		__TransparencySortAxis = _Axis;
}

FVector2D CameraEngineSystem::GetTargetSize() const
{
	const POINT Resolution = FEngineLoop::GetInstance()->GetResolution();
	return Resolution.x > 0 && Resolution.y > 0 ? FVector2D(Resolution.x, Resolution.y) : __TargetSize;
}

std::vector<UCameraComponent*> CameraEngineSystem::GetActiveCameras() const
{
	std::vector<UCameraComponent*> Cameras;
	ULevel* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
	if (Level == nullptr || !Level->IsActive())
		return Cameras;
	for (size_t Group = 0; Group < static_cast<size_t>(EActorGroup::Count); ++Group)
		for (const auto& Actor : Level->GetActors(static_cast<EActorGroup>(Group)))
		{
			if (!Actor->IsEnabled())
				continue;
			for (const auto& Component : Actor->GetComponents())
				if (auto* Camera = dynamic_cast<UCameraComponent*>(Component.get()); Camera != nullptr && Camera->IsEnabled())
					Cameras.push_back(Camera);
		}
	return Cameras;
}

UCameraComponent* CameraEngineSystem::GetMainCamera() const
{
	for (UCameraComponent* Camera : GetActiveCameras())
		if (Camera->GetActor()->HasTag("MainCamera"))
			return Camera;
	return nullptr;
}

void CameraEngineSystem::Render()
{
	ULevel* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
	HDC DC = GetRenderTarget();
	if (Level == nullptr || !Level->IsActive() || DC == nullptr)
		return;
	auto Cameras = GetActiveCameras();
	std::stable_sort(Cameras.begin(), Cameras.end(), [](const UCameraComponent* _Left, const UCameraComponent* _Right)
		{
			return _Left->GetDepth() < _Right->GetDepth();
		});
	for (UCameraComponent* Camera : Cameras)
	{
		FSceneView View;
		if (!Camera->TryGetView(GetTargetSize(), View))
			continue;
		const int Saved = SaveDC(DC);
		if (Saved == 0)
			continue;
		struct FRestoreView
		{
			HDC DC;
			int Saved;
			FSceneView Previous;
			~FRestoreView() { IRenderable::SetRenderView(Previous); RestoreDC(DC, Saved); }
		} Restore{ DC, Saved, GetRenderView() };
		IntersectClipRect(DC, View.PixelRect.left, View.PixelRect.top, View.PixelRect.right, View.PixelRect.bottom);
		if (Camera->ClearsBackground())
		{
			HBRUSH Brush = CreateSolidBrush(Camera->GetBackgroundColor());
			if (Brush != nullptr)
			{
				FillRect(DC, &View.PixelRect, Brush);
				DeleteObject(Brush);
			}
		}
		SetRenderView(View);
		Level->Render();
		CollisionEngineSystem::GetInstance()->Render();
	}
}
