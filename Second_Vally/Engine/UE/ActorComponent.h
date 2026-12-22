#pragma once
#include "Object.h"

class FPlayCloneContext;
class AActor;
#include <memory>
class UTransformComponent;

class ENGINE_API UActorComponent : public UObject
{
public:
	UActorComponent() = default;
	virtual std::unique_ptr<UActorComponent> CreatePlayInstance() const;
	virtual void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const;
	virtual ~UActorComponent() = default;
	UActorComponent& operator=(const UActorComponent&) = delete;
	UActorComponent(UActorComponent&&) = delete;
	UActorComponent& operator=(UActorComponent&&) = delete;
	[[nodiscard]] virtual UActorComponent* Duplicate() const = 0;
	virtual void RemapDuplicateReferences(const UActorComponent& _Source);

protected:
	UActorComponent(const UActorComponent& _Source);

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

