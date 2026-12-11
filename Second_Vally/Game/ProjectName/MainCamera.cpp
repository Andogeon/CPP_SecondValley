#include "pch.h"
#include "UE/CameraComponent.h"
#include "MainCamera.h"

AMainCamera::AMainCamera()
{
	bCanEverRender = false;

	AddTag(std::string("MainCamera"));
	__Camera = CreateDefaultSubobject<UCameraComponent>();
}

AMainCamera::~AMainCamera()
{
}

void AMainCamera::SetCameraTarget(AActor* _Actor)
{
	if (_Actor == nullptr)
		return;

	__TargetActor = _Actor;
}
