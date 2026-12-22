#pragma once

#include "UE/Actor.h"

class UCameraComponent;
class UCameraFollowComponent;

class ACameraRig final : public AActor
{
	friend class ULevel;

private:
	ACameraRig();

public:
	void SetTarget(AActor* _Target);
	UCameraComponent* GetCamera() const { return __Camera; }

private:
	UCameraComponent* __Camera = nullptr;
	UCameraFollowComponent* __Follow = nullptr;
};
