#pragma once
#include "Object.h"
#include "ActorComponent.h"
#include "TransformComponent.h"
#include "Renderable.h"
#include "UE/Math/Vector2D.h"

#include <memory>
#include <vector>

class FPlayCloneContext;
class Material;
class UCollider;

class ENGINE_API AActor : public UObject, public IRenderable
{
	friend class ULevel;

protected:
	AActor();
	AActor(const AActor& _Source);

public:
	virtual ~AActor() = default;
	virtual std::unique_ptr<AActor> CreatePlayInstance() const;
	virtual void CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const;
	void CreatePlayComponents(AActor& _Target, FPlayCloneContext& _Context) const;
	[[nodiscard]] virtual AActor* Duplicate() const = 0;
	AActor& operator=(const AActor&) = delete;
	AActor(AActor&&) = delete;
	AActor& operator=(AActor&&) = delete;

	template <typename ComponentType, typename... Args>
	ComponentType* CreateDefaultSubobject(Args&&... args);

	template <typename ComponentType, typename... Args>
	ComponentType* AddComponent(Args&&... _Args);

	template <typename ComponentType>
	ComponentType* GetComponent() const;
	template <typename ComponentType>
	ComponentType* GetDuplicatedComponent(const AActor& _SourceActor, const ComponentType* _SourceComponent) const;
	const std::vector<std::unique_ptr<UActorComponent>>& GetComponents() const { return __Components; }

	UTransformComponent* GetTransform() { return __Transform; }
	const UTransformComponent* GetTransform() const { return __Transform; }

	virtual void OnCollisionEnter(UCollider* _Other);
	virtual void OnCollisionStay(UCollider* _Other);
	virtual void OnCollisionExit(UCollider* _Other);

	void SetEnabled(bool _Enabled) { __bEnabled = _Enabled; }
	bool IsEnabled() const { return __bEnabled; }
	void SetGameplayTickEnabled(bool _Enabled) { __bGameplayTickEnabled = _Enabled; }
	bool IsGameplayTickEnabled() const { return __bGameplayTickEnabled; }
	uint8_t GetLayer() const { return __Layer; }
	bool SetLayer(uint8_t _Layer) { if (_Layer >= 32) return false; __Layer = _Layer; return true; }
	void SetSortingLayer(int _SortingLayer) { __SortingLayer = _SortingLayer; }
	int GetSortingLayer() const { return __SortingLayer; }

	virtual void Render() override;
	void SetMaterial(std::shared_ptr<Material> _Material);
	std::shared_ptr<Material> GetMaterial() const { return __Material; }
	bool SetBaseSize2D(const FVector2D& _Size);
	void UseTextureSize() { __bOverrideBaseSize = false; }
	FVector2D GetBaseSize2D() const;
	FVector2D GetSize2D() const;

protected:
	bool RenderMaterial() const;
	bool RenderMaterial(const FVector2D& _WorldOffset) const;
	virtual void Tick(float _DeltaTime) override;
	virtual void TG_PostUpdateWork(float _DeltaTime) override;

protected:
	virtual void PreInitializeComponents();
	virtual void PostInitializeComponents();

	virtual void BeginPlay();
	virtual void EndPlay();

	virtual void Destroy();
	virtual void Destroyed();

private:
	std::vector<std::unique_ptr<UActorComponent>> __Components;
	// Non-owning cache. __Components owns the Transform for the Actor lifetime.
	UTransformComponent* __Transform = nullptr;
	void InitializeComponents();
	void BeginPlayComponents();
	void EndPlayComponents();
	void TickComponents(float _DeltaTime);
	void LateUpdateComponents(float _DeltaTime);
	void RenderComponents();
	bool __bComponentsInitialized = false;
	bool __bComponentsBegun = false;
	uint8_t __Layer = 0;
	int __SortingLayer = 0;
	bool __bEnabled = true;
	bool __bGameplayTickEnabled = true;
	std::shared_ptr<Material> __Material;
	FVector2D __BaseSize = { 100.0, 100.0 };
	bool __bOverrideBaseSize = false;
};

#include "Actor.inl"
