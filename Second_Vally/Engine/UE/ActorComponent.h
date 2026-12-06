#pragma once
#include "Object.h"

class AActor;
class UTransformComponent;

class ENGINE_API UActorComponent : public UObject
{
public:
	UActorComponent() = default;
	virtual ~UActorComponent() = default;

public:
	void Tick(float _DeltaTime) override { TickComponent(_DeltaTime); }
	void TG_PostUpdateWork(float _DeltaTime) override { LateUpdate(_DeltaTime); }
	virtual void TickComponent(float _DeltaTime);
	virtual void BeginPlay();
	virtual void EndPlay();	
	virtual void InitializeComponent();
	virtual void LateUpdate(float _DeltaTime);
	AActor* GetActor() const;
	virtual bool IsEnabled() const { return __bEnabled; }
	virtual void SetEnabled(bool _Enabled) { __bEnabled = _Enabled; }
	UTransformComponent* GetTransform();
	const UTransformComponent* GetTransform() const;

	FORCEINLINE UObject* GetOwner() const { return __Owner; }
	FORCEINLINE void SetOwner(UObject* NewOwner) { __Owner = NewOwner; }

private:
	UObject* __Owner = nullptr;
	bool __bEnabled = true;
};

