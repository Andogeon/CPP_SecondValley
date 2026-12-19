#pragma once

#include "UE/Actor.h"

class AMainCamera final : public AActor
{
public:
	AMainCamera();
	virtual ~AMainCamera();

public:
	virtual void Tick(float _DeltaTime) override;
	virtual void TG_PostUpdateWork(float _DeltaTime) override;

public:
	AActor*		 GetCameraTarget() const { return __TargetActor; }
	void		 SetCameraTarget(AActor* _Actor);
	void		 ClearCameraTarget();

private:
	class UCameraComponent*		__Camera = nullptr;
	AActor*						__TargetActor = nullptr;
};