#include "pch.h"

#include "UE/TransformComponent.h"
#include "UE/CameraComponent.h"
#include "MainCamera.h"

AMainCamera::AMainCamera()
{
	bCanEverRender = false;

	AddTag(std::string("MainCamera"));
	__Camera = CreateDefaultSubobject<UCameraComponent>();
}

AMainCamera::AMainCamera(const AMainCamera& _Source)
{
}

AMainCamera::~AMainCamera()
{
}

std::unique_ptr<AActor> AMainCamera::CreatePlayInstance() const
{
	return std::unique_ptr<AActor>(new AMainCamera());
}

void AMainCamera::CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const
{
}

void AMainCamera::Tick(float _DeltaTime)
{
	UTransformComponent* _CameraTransform = __Camera->GetTransform();

	if (__TargetActor == nullptr)
		return;

	_CameraTransform->SetPosition2D(__TargetActor->GetTransform()->GetPosition2D());
}

void AMainCamera::TG_PostUpdateWork(float _DeltaTime)
{
}

void AMainCamera::SetCameraTarget(AActor* _Actor)
{
	if (_Actor == nullptr)
		return;

	__TargetActor = _Actor;
	__Camera->SetOwner(__TargetActor);
}

void AMainCamera::ClearCameraTarget()
{
	__TargetActor = nullptr;
	__Camera->SetOwner(nullptr);
}
