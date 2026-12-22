#include "pch.h"
#include "LaunchEngineLoop.h"
#include "Engine.h"
#include "AppTimeEngineSystem.h"
#include "InputEngineSystem.h"
#include "LevelEngineSystem.h"
#include "EventEngineSystem.h"
#include "CollisionEngineSystem.h"
#include "CameraEngineSystem.h"
#include "PathEngineSystem.h"
#include "ResourceEngineSystem.h"
//#include "AudioEngineSystem.h"
//#include "GameText.h"

HRESULT FEngineLoop::Initialize(POINT _Resolution)
{
	__Hwnd = GetActiveWindow();

	if (!__Hwnd)
		return E_HANDLE;

	if (FAILED(ResolutionInitialize(_Resolution)))
		return E_FAIL;

	if (FAILED(CreateBackBuffer()))
		return E_FAIL;

	if (FAILED(EngineSystemBootstrapper()))
		return E_FAIL;

	if (FAILED(GEngine->Initialize()))
		return E_FAIL;

	return S_OK;
}

HRESULT FEngineLoop::EngineSystemBootstrapper()
{
	InputEngineSystem::GetInstance();
	AppTimeEngineSystem::GetInstance();
	PathEngineSystem::GetInstance();
	ResourceEngineSystem::GetInstance();
	//AudioEngineSystem::GetInstance();
	EventEngineSystem::GetInstance();
	LevelEngineSystem::GetInstance();
	CameraEngineSystem::GetInstance();
	CollisionEngineSystem::GetInstance();

	return S_OK;
}

void FEngineLoop::Deinitialize()
{
	GEngine->Deinitialize();
	ReleaseBackBuffer();
}

HRESULT FEngineLoop::CreateBackBuffer()
{
	if (__Resolution.x <= 0 || __Resolution.y <= 0)
		return E_INVALIDARG;

	wil::unique_hdc_window WindowDC = wil::GetDC(__Hwnd);
	if (!WindowDC)
		return HRESULT_FROM_WIN32(GetLastError());

	__BackBufferDC.reset(CreateCompatibleDC(WindowDC.get()));
	if (!__BackBufferDC)
		return HRESULT_FROM_WIN32(GetLastError());

	__BackBufferBitmap.reset(CreateCompatibleBitmap(
		WindowDC.get(),
		__Resolution.x,
		__Resolution.y));

	if (!__BackBufferBitmap)
	{
		const DWORD ErrorCode = GetLastError();
		ReleaseBackBuffer();
		return HRESULT_FROM_WIN32(ErrorCode);
	}

	__OldBackBufferBitmap = static_cast<HBITMAP>(
		SelectObject(__BackBufferDC.get(), __BackBufferBitmap.get()));

	if (nullptr == __OldBackBufferBitmap || HGDI_ERROR == __OldBackBufferBitmap)
	{
		__OldBackBufferBitmap = nullptr;
		ReleaseBackBuffer();
		return E_FAIL;
	}

	IRenderable::SetRenderTarget(__BackBufferDC.get());
	ClearBackBuffer();

	return S_OK;
}

void FEngineLoop::ReleaseBackBuffer()
{
	__PresentationSurface.Release();
	__PresentationOverlay = {};
	//FGameText::BeginFrame(false);
	IRenderable::SetRenderTarget(nullptr);

	if (__BackBufferDC && nullptr != __OldBackBufferBitmap)
		SelectObject(__BackBufferDC.get(), __OldBackBufferBitmap);

	__OldBackBufferBitmap = nullptr;
	__BackBufferBitmap.reset();
	__BackBufferDC.reset();
	__Resolution = {};
}

void FEngineLoop::ClearBackBuffer()
{
	const RECT BackBufferRect =
	{
		0,
		0,
		__Resolution.x,
		__Resolution.y
	};

	FillRect(
		__BackBufferDC.get(),
		&BackBufferRect,
		GetSysColorBrush(COLOR_WINDOW));
}

void FEngineLoop::PresentBackBuffer()
{
	if (!__BackBufferDC || !__Hwnd || IsIconic(__Hwnd))
		return;

	wil::unique_hdc_window WindowDC = wil::GetDC(__Hwnd);
	if (!WindowDC)
		return;

	RECT ClientRect{};
	if (!GetClientRect(__Hwnd, &ClientRect) || ClientRect.right <= 0 || ClientRect.bottom <= 0)
		return;
	__PresentationSurface.Present(WindowDC.get(), __BackBufferDC.get(),
		__Resolution.x, __Resolution.y, ClientRect.right, ClientRect.bottom, __bAspectFitPresentation,
		[this](HDC DC, const FGamePresentation& Presentation)
		{
			if (__PresentationOverlay) __PresentationOverlay(DC, Presentation);
			//if (__bAspectFitPresentation) FGameText::Render(DC, Presentation);
		});
}

FGamePresentation FEngineLoop::GetPresentation() const
{
	RECT ClientRect{};
	if (!__Hwnd || !GetClientRect(__Hwnd, &ClientRect)) return {};
	if (__bAspectFitPresentation)
		return FGamePresentation::AspectFit(__Resolution.x, __Resolution.y,
			ClientRect.right - ClientRect.left, ClientRect.bottom - ClientRect.top);
	FGamePresentation Result;
	Result.LogicalWidth = Result.Width = __Resolution.x;
	Result.LogicalHeight = Result.Height = __Resolution.y;
	Result.Scale = 1.0;
	return Result;
}

bool FEngineLoop::ClientToGamePoint(const FVector2D& _ClientPoint, FVector2D& _GamePoint) const
{
	RECT ClientRect{};
	if (!__Hwnd || !GetClientRect(__Hwnd, &ClientRect) || !std::isfinite(_ClientPoint.X)
		|| !std::isfinite(_ClientPoint.Y) || _ClientPoint.X < 0.0 || _ClientPoint.Y < 0.0
		|| _ClientPoint.X >= ClientRect.right || _ClientPoint.Y >= ClientRect.bottom) return false;
	double X = 0.0, Y = 0.0;
	if (!GetPresentation().ClientToGamePoint(_ClientPoint.X, _ClientPoint.Y, X, Y)) return false;
	_GamePoint = FVector2D(X, Y);
	return true;
}

HRESULT FEngineLoop::ResolutionInitialize(POINT _Resolution)
{
	if (__bAspectFitPresentation)
	{
		if (_Resolution.x <= 0 || _Resolution.y <= 0) return E_INVALIDARG;
		__Resolution = _Resolution;
		return S_OK;
	}
	const bool bBorderlessFullscreen = _Resolution.x <= 0 || _Resolution.y <= 0;

	if (bBorderlessFullscreen)
	{
		const HMONITOR Monitor = MonitorFromWindow(__Hwnd, MONITOR_DEFAULTTONEAREST);

		MONITORINFO MonitorInfo = {};
		MonitorInfo.cbSize = sizeof(MonitorInfo);

		if (!GetMonitorInfo(Monitor, &MonitorInfo))
		{
			const DWORD ErrorCode = GetLastError();
			return HRESULT_FROM_WIN32(ErrorCode);
		}

		SetWindowLongPtr(__Hwnd, GWL_STYLE, WS_POPUP);

		SetMenu(__Hwnd, nullptr);

		const RECT& MonitorRect = MonitorInfo.rcMonitor;

		__Resolution.x = MonitorRect.right - MonitorRect.left;
		__Resolution.y = MonitorRect.bottom - MonitorRect.top;

		if (!SetWindowPos(
			__Hwnd,

			HWND_TOP,
			MonitorRect.left,
			MonitorRect.top,
			MonitorRect.right - MonitorRect.left,
			MonitorRect.bottom - MonitorRect.top,
			SWP_FRAMECHANGED | SWP_SHOWWINDOW))
		{
			const DWORD ErrorCode = GetLastError();
			return HRESULT_FROM_WIN32(ErrorCode);
		}
	}
	else
	{
		constexpr DWORD WindowStyle = WS_OVERLAPPEDWINDOW;
		__Resolution = _Resolution;

		SetWindowLongPtr(__Hwnd, GWL_STYLE, WindowStyle);

		RECT WindowRect = { 0, 0, _Resolution.x, _Resolution.y };

		if (!AdjustWindowRect(&WindowRect, WindowStyle, GetMenu(__Hwnd) != nullptr))
		{
			const DWORD ErrorCode = GetLastError();
			return HRESULT_FROM_WIN32(ErrorCode);
		}

		if (!SetWindowPos(
			__Hwnd,
			HWND_TOP,
			0,
			0,
			WindowRect.right - WindowRect.left,
			WindowRect.bottom - WindowRect.top,
			SWP_FRAMECHANGED | SWP_SHOWWINDOW))
		{
			const DWORD ErrorCode = GetLastError();
			return HRESULT_FROM_WIN32(ErrorCode);
		}
	}

	return S_OK;
}

void FEngineLoop::Progress()
{
	Update();
	Render();
}

double FEngineLoop::GetEditorDeltaTime() const
{
	return AppTimeEngineSystem::GetInstance()->GetEditorDeltaTime();
}

void FEngineLoop::UpdateEditor()
{
	InputEngineSystem::GetInstance()->SetInputSuppressed(true);
	AppTimeEngineSystem::GetInstance()->UpdateEditorTime();
	if (!LevelEngineSystem::GetInstance()->IsEditorPlaying())
		EventEngineSystem::GetInstance()->Tick(0.0f);
}

void FEngineLoop::Update()
{
	if (LevelEngineSystem::GetInstance()->IsEditorPaused()) { UpdateEditor(); return; }
	GEngine->Tick(__DeltaTime);
	GEngine->TG_PostUpdateWork(__DeltaTime);
}

void FEngineLoop::Render()
{
	ClearBackBuffer();
	//FGameText::BeginFrame(__bAspectFitPresentation);

	GEngine->Render();

	PresentBackBuffer();
}
