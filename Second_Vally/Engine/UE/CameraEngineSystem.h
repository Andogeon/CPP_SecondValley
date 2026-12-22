#pragma once

#include "T_EngineSystem.h"
#include <vector>

class UCameraComponent;

class ENGINE_API CameraEngineSystem final : public TEngineSystem<CameraEngineSystem>
{
	DECLARE_SINGLETON(CameraEngineSystem)

public:
	HRESULT Initialize() override;
	void Deinitialize() override;
	void Tick(float _DeltaTime) override;
	void TG_PostUpdateWork(float _DeltaTime) override;
	void Render() override;
	void SetTargetSize(const FVector2D& _Size);
	FVector2D GetTargetSize() const;
	void SetTransparencySortAxis(const FVector& _Axis);
	const FVector& GetTransparencySortAxis() const { return __TransparencySortAxis; }
	UCameraComponent* GetMainCamera() const;
	std::vector<UCameraComponent*> GetActiveCameras() const;

private:
	FVector2D __TargetSize = { 1920.0, 1080.0 };
	FVector __TransparencySortAxis = FVector(0.0, 0.0, 1.0);
};