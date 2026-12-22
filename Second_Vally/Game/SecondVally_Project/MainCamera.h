#pragma once

#include "UE/Actor.h"

class AMainCamera final : public AActor
{
	friend class ULevel;

private:
	AMainCamera();
	AMainCamera(const AMainCamera& _Source);
	
public:
	DECLARE_DUPLICATE(AMainCamera)
	virtual ~AMainCamera();

public:
	virtual void				Tick(float _DeltaTime) override;
	virtual void				TG_PostUpdateWork(float _DeltaTime) override;

public:
	std::unique_ptr<AActor>		CreatePlayInstance() const override;
	void						CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const override;

public:
	AActor*						GetCameraTarget() const { return __TargetActor; }
	void						SetCameraTarget(AActor* _Actor);
	void						ClearCameraTarget();

private:
	class UCameraComponent*		__Camera = nullptr;
	AActor*						__TargetActor = nullptr;
};