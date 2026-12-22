#pragma once

#include "EngineLoop.h"
#include "GamePresentation.h"
#include "GamePresentationSurface.h"
#include "ThirdParty/WIL/include/wil/resource.h"

class LAUNCH_API FEngineLoop : public IEngineLoop, public TSingleton<FEngineLoop>
{
	DECLARE_SINGLETON(FEngineLoop)

private:
	~FEngineLoop() = default;

public:
	virtual HRESULT Initialize(POINT _Resolution = {}) override;
	virtual void Deinitialize() override;

	HRESULT ResolutionInitialize(POINT _Resolution);
	HRESULT EngineSystemBootstrapper();
	HRESULT CreateBackBuffer();
	void ClearBackBuffer();
	void ReleaseBackBuffer();
	void PresentBackBuffer();
	void SetPresentationOverlay(std::function<void(HDC, const FGamePresentation&)> _Overlay) { __PresentationOverlay = std::move(_Overlay); }

	virtual void Progress() override;

	void Update();
	void UpdateEditor();
	double GetEditorDeltaTime() const;
	void Render();

public:
	inline HWND	GetHandle() const { return __Hwnd; }
	inline POINT GetResolution() const { return __Resolution; }

	void SetAspectFitPresentation(bool _Enabled) { __bAspectFitPresentation = _Enabled; }
	bool UsesAspectFitPresentation() const { return __bAspectFitPresentation; }
	FGamePresentation GetPresentation() const;
	bool ClientToGamePoint(const FVector2D& _ClientPoint, FVector2D& _GamePoint) const;

	inline void SetDeltaTime(const double _DeltaTime) { __DeltaTime = _DeltaTime; }

private:
	double	__DeltaTime = 0.0;

	wil::unique_hdc		__BackBufferDC;
	wil::unique_hbitmap	__BackBufferBitmap;
	HBITMAP				__OldBackBufferBitmap = nullptr;
	POINT				__Resolution = {};
	bool                __bAspectFitPresentation = false;
	FGamePresentationSurface __PresentationSurface;
	std::function<void(HDC, const FGamePresentation&)> __PresentationOverlay;

private:
	HWND	__Hwnd = nullptr;
};
