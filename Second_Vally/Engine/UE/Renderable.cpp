#include "pch.h"
#include "Renderable.h"

namespace
{
	HDC GRenderTarget = nullptr;
	FSceneView GRenderView;
}

void IRenderable::SetRenderTarget(HDC _DC)
{
	GRenderTarget = _DC;
}

HDC IRenderable::GetRenderTarget()
{
	return GRenderTarget;
}

void IRenderable::SetRenderView(const FSceneView& _View)
{
	GRenderView = _View;
}

const FSceneView& IRenderable::GetRenderView()
{
	return GRenderView;
}
