#pragma once

#include "ActorComponent.h"
#include "SceneView.h"

class UTransformComponent;

struct FCameraViewport
{
	double X = 0.0;
	double Y = 0.0;
	double Width = 1.0;
	double Height = 1.0;
};

class ENGINE_API UCameraComponent final : public UActorComponent
{
public:
	UCameraComponent();
	std::unique_ptr<UActorComponent> CreatePlayInstance() const override;
	void CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const override;
	DECLARE_DUPLICATE(UCameraComponent)
	void InitializeComponent() override;
	UTransformComponent* GetTransform() const;
	static UCameraComponent* GetMain();
	bool SetOrthographicSize(double _HalfHeight);
	double GetOrthographicSize() const { return __OrthographicSize; }
	bool SetViewport(const FCameraViewport& _Viewport);
	FCameraViewport GetViewport() const { return __Viewport; }
	void SetDepth(double _Depth);
	double GetDepth() const { return __Depth; }
	void SetCullingMask(uint32_t _Mask) { __CullingMask = _Mask; }
	uint32_t GetCullingMask() const { return __CullingMask; }
	void SetBackgroundColor(COLORREF _Color) { __BackgroundColor = _Color; }
	COLORREF GetBackgroundColor() const { return __BackgroundColor; }
	void SetClearBackground(bool _Clear) { __bClearBackground = _Clear; }
	bool ClearsBackground() const { return __bClearBackground; }
	bool TryGetView(const FVector2D& _TargetSize, FSceneView& _View) const;
	FVector2D WorldToScreenPoint(const FVector2D& _WorldPoint) const;
	FVector2D ScreenToWorldPoint(const FVector2D& _ScreenPoint) const;

private:
	UCameraComponent(const UCameraComponent&) = default;

	double __OrthographicSize = 540.0;
	FCameraViewport __Viewport;
	double __Depth = 0.0;
	uint32_t __CullingMask = ~uint32_t{ 0 };
	COLORREF __BackgroundColor = RGB(255, 255, 255);
	bool __bClearBackground = true;
};
