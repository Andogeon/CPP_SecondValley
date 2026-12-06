#pragma once
#include "Object.h"
#include "ActorComponent.h"
#include "TransformComponent.h"
#include "Renderable.h"
#include "UE/Math/Vector2D.h"

#include <memory>
#include <vector>

class Material;
class UCollider;

class ENGINE_API AActor : public UObject, public IRenderable
{
	friend class ULevel;

protected:
	AActor();

public:
	virtual ~AActor() = default;
	AActor(const AActor&) = delete;
	AActor& operator=(const AActor&) = delete;
	AActor(AActor&&) = delete;
	AActor& operator=(AActor&&) = delete;
	
    template <typename ComponentType, typename... Args>
	ComponentType* CreateDefaultSubobject(Args&&... args);

	template <typename ComponentType, typename... Args>
	ComponentType* AddComponent(Args&&... _Args);

	template <typename ComponentType>
	ComponentType* GetComponent() const;
	const std::vector<std::unique_ptr<UActorComponent>>& GetComponents() const { return __Components; }

	UTransformComponent* GetTransform() { return __Transform; }
	const UTransformComponent* GetTransform() const { return __Transform; }

	virtual void OnCollisionEnter(UCollider* _Other);
	virtual void OnCollisionStay(UCollider* _Other);
	virtual void OnCollisionExit(UCollider* _Other);

	void SetEnabled(bool _Enabled) { __bEnabled = _Enabled; }
	bool IsEnabled() const { return __bEnabled; }
	uint8_t GetLayer() const { return __Layer; }
	bool SetLayer(uint8_t _Layer) { if (_Layer >= 32) return false; __Layer = _Layer; return true; }

	virtual void Render() override;
    void SetMaterial(std::shared_ptr<Material> _Material);
    std::shared_ptr<Material> GetMaterial() const { return __Material; }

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
	bool __bEnabled = true;
    std::shared_ptr<Material> __Material;
};

#include "Actor.inl"
