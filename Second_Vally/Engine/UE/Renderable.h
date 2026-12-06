#pragma once

#include "CoreMinimal.h"
#include "SceneView.h"

class ENGINE_API IRenderable
{
public:
	virtual ~IRenderable() = default;

	virtual void Render() = 0;

	static void SetRenderTarget(HDC _DC);
	static HDC GetRenderTarget();
	static void SetRenderView(const FSceneView& _View);
	static const FSceneView& GetRenderView();
	bool IsRenderable() const { return bCanEverRender; }

protected:
	bool    bCanEverRender = true;
};
