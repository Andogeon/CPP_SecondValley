#include "pch.h"
#include "CameraFollowComponent.h"
#include "UE/Actor.h"
#include "UE/CameraComponent.h"
#include "UE/CameraEngineSystem.h"
#include "UE/TransformComponent.h"
#include "UE/InputEngineSystem.h"
#include "UE/LaunchEngineLoop.h"
#include "UE/LevelEngineSystem.h"
#include <algorithm>
#include <cmath>

void UCameraFollowComponent::SetTarget(AActor* _Target)
{
	__Target = _Target;
	__bFollowing = _Target != nullptr;
	__PanElapsed = __PanDuration;
	if (_Target == nullptr)
		return;
	__LastTargetPosition = _Target->GetTransform()->GetPosition2D();
	if (AActor* Actor = GetActor())
		if (auto* Transform = Actor->GetComponent<UTransformComponent>())
			Transform->SetPosition2D(__LastTargetPosition);
}

void UCameraFollowComponent::EndPlay()
{
	SetTarget(nullptr);
}

void UCameraFollowComponent::LateUpdate(float _DeltaTime)
{
	AActor* Actor = GetActor();
	if (Actor == nullptr)
		return;
	auto* Transform = Actor->GetComponent<UTransformComponent>();
	auto* Camera = Actor->GetComponent<UCameraComponent>();
	if (Transform == nullptr || Camera == nullptr)
		return;
	ULevel* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
	if (__Target != nullptr && (Level == nullptr || !Level->ContainsActor(__Target) || !__Target->IsEnabled()))
		SetTarget(nullptr);
	const bool bTargetMoved = __Target != nullptr &&
		(__Target->GetTransform()->GetPosition2D() - __LastTargetPosition).SizeSquared() > 0.000001;
	const float DeltaTime = std::isfinite(_DeltaTime) ? (std::max)(_DeltaTime, 0.0f) : 0.0f;
	InputEngineSystem* Input = InputEngineSystem::GetInstance();
	const bool bAcceptInput = Camera == UCameraComponent::GetMain()
		&& GetForegroundWindow() == FEngineLoop::GetInstance()->GetHandle();
	const auto IsDown = [Input, bAcceptInput](EKey _Key)
	{
		return bAcceptInput && (Input->IsKeyPressed(_Key) || Input->IsKeyRepeat(_Key));
	};
	FSceneView View;
	FVector2D MousePosition;
	const bool bPointRequested = IsDown(EKey::SpaceBar) && Input->IsKeyPressed(EKey::RightMouseButton)
		&& Input->GetMousePosition(MousePosition)
		&& Camera->TryGetView(CameraEngineSystem::GetInstance()->GetTargetSize(), View)
		&& View.ContainsClientPoint(MousePosition);
	const FVector2D PanDirection(
		(IsDown(EKey::Numpad6) ? 1.0 : 0.0) - (IsDown(EKey::Numpad4) ? 1.0 : 0.0),
		(IsDown(EKey::Numpad2) ? 1.0 : 0.0) - (IsDown(EKey::Numpad8) ? 1.0 : 0.0));
	if (bPointRequested)
	{
		__bFollowing = false;
		__PanStart = Transform->GetPosition2D();
		__PanEnd = View.ClientToWorldPoint(MousePosition);
		__PanElapsed = 0.0f;
	}
	else if (PanDirection.SizeSquared() > 0.0)
	{
		__bFollowing = false;
		__PanElapsed = __PanDuration;
		Transform->SetPosition2D(Transform->GetPosition2D() + PanDirection * (500.0 * DeltaTime));
	}
	else if (bTargetMoved)
		__bFollowing = true;

	if (__bFollowing && __Target != nullptr)
	{
		Transform->SetPosition2D(__Target->GetTransform()->GetPosition2D());
		__PanElapsed = __PanDuration;
	}
	else if (__PanElapsed < __PanDuration)
	{
		__PanElapsed = (std::min)(__PanElapsed + DeltaTime, __PanDuration);
		Transform->SetPosition2D(__PanStart + (__PanEnd - __PanStart) * (__PanElapsed / __PanDuration));
	}
	if (__Target != nullptr)
		__LastTargetPosition = __Target->GetTransform()->GetPosition2D();
}
