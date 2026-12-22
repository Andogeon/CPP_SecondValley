#include "pch.h"
#include "CameraRig.h"
#include "CameraFollowComponent.h"
#include "UE/CameraComponent.h"
#include "UE/TransformComponent.h"

ACameraRig::ACameraRig()
{
	bCanEverRender = false;
	bCanEverTick = false;
	AddTag(std::string("MainCamera"));
	__Camera = CreateDefaultSubobject<UCameraComponent>();
	__Follow = CreateDefaultSubobject<UCameraFollowComponent>();
}

void ACameraRig::SetTarget(AActor* _Target)
{
	__Follow->SetTarget(_Target);
}
