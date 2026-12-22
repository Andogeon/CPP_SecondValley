#include "pch.h"
#include "InputEngineSystem.h"
#include "LaunchEngineLoop.h"

HRESULT InputEngineSystem::Initialize()
{
	__bInputSuppressed = false;
	__KeyStates.fill(FKeyStateData{});
	__EnterDown = false;
	__NumpadEnterDown = false;
	__MousePosition = {};
	__bMousePositionValid = false;

	FTickableGameObject::bCanEverTick = true;
	IRenderable::bCanEverRender = false;
	ClearMouseDelta();
	__bCursorVisible = true;
	__CursorLockMode = ECursorLockMode::None;
	__bCursorClipApplied = false;
	__bEditorPlayInput = false;
	__bRawMouseRegistered = false;
	const HWND Window = FEngineLoop::GetInstance()->GetHandle();
	if (Window)
	{
		const RAWINPUTDEVICE Device{ 0x01, 0x02, 0, Window };
		if (!RegisterRawInputDevices(&Device, 1, sizeof(Device)))
			return HRESULT_FROM_WIN32(GetLastError());
		__bRawMouseRegistered = true;
	}

	return S_OK;
}

void InputEngineSystem::Deinitialize()
{
	if (__bCursorClipApplied) ClipCursor(nullptr);
	__bCursorClipApplied = false;
	if (__bRawMouseRegistered)
	{
		const RAWINPUTDEVICE Device{ 0x01, 0x02, RIDEV_REMOVE, nullptr };
		RegisterRawInputDevices(&Device, 1, sizeof(Device));
		__bRawMouseRegistered = false;
	}
	SetCursor(LoadCursor(nullptr, IDC_ARROW));
	__bCursorVisible = true;
	__CursorLockMode = ECursorLockMode::None;
	__bEditorPlayInput = false;
	ClearMouseDelta();
	__bInputSuppressed = false;
	__KeyStates.fill(FKeyStateData{});
	__EnterDown = false;
	__NumpadEnterDown = false;
	__MousePosition = {};
	__bMousePositionValid = false;
}

void InputEngineSystem::Tick(float _DeltaTime)
{
	UNREFERENCED_PARAMETER(_DeltaTime);
	UpdateCursorState();
	if (__bInputSuppressed) { ClearMouseDelta(); return; }

	const HWND Window = FEngineLoop::GetInstance()->GetHandle();
	const bool IsGameWindowActive = Window != nullptr && GetForegroundWindow() == Window;
	if (!IsGameWindowActive)
	{
		__EnterDown = false;
		__NumpadEnterDown = false;
		ClearMouseDelta();
	}
	__MouseDelta = __PendingMouseDelta;
	__PendingMouseDelta = FVector2D(0.0, 0.0);
	POINT MousePosition = {};
	RECT ClientRect = {};
	__bMousePositionValid = IsGameWindowActive && GetCursorPos(&MousePosition)
		&& ScreenToClient(Window, &MousePosition) && GetClientRect(Window, &ClientRect)
		&& PtInRect(&ClientRect, MousePosition);
	if (__bMousePositionValid)
		__bMousePositionValid = FEngineLoop::GetInstance()->ClientToGamePoint(
			FVector2D(MousePosition.x, MousePosition.y), __MousePosition);

	for (size_t KeyIndex = 0; KeyIndex < KeyCount; ++KeyIndex)
	{
		const EKey Key = static_cast<EKey>(KeyIndex);
		const int VirtualKey = ToVirtualKey(Key);
		FKeyStateData& KeyState = __KeyStates[KeyIndex];

		const bool bCurrentActive = IsGameWindowActive && (Key == EKey::NumpadEnter ? __NumpadEnterDown :
			Key == EKey::Enter ? __EnterDown : VirtualKey >= 0 && ((GetAsyncKeyState(VirtualKey) & 0x8000) != 0));

		if (!KeyState.bPrevActive && !bCurrentActive)
			KeyState.State = EKeyState::None;
		else if (!KeyState.bPrevActive && bCurrentActive)
			KeyState.State = EKeyState::Pressed;
		else if (KeyState.bPrevActive && bCurrentActive)
			KeyState.State = EKeyState::Repeat;
		else
			KeyState.State = EKeyState::Released;

		KeyState.bPrevActive = bCurrentActive;
	}
}

void InputEngineSystem::TG_PostUpdateWork(float _DeltaTime)
{
	UNREFERENCED_PARAMETER(_DeltaTime);
}

void InputEngineSystem::Render()
{
}

bool InputEngineSystem::IsKeyPressed(EKey _Key) const
{
	return GetKeyState(_Key) == EKeyState::Pressed;
}

bool InputEngineSystem::IsKeyRepeat(EKey _Key) const
{
	return GetKeyState(_Key) == EKeyState::Repeat;
}

bool InputEngineSystem::IsKeyReleased(EKey _Key) const
{
	return GetKeyState(_Key) == EKeyState::Released;
}

EKeyState InputEngineSystem::GetKeyState(EKey _Key) const
{
	if (__bInputSuppressed) return EKeyState::None;
	const size_t KeyIndex = static_cast<size_t>(_Key);

	if (KeyIndex >= KeyCount)
		return EKeyState::None;

	return __KeyStates[KeyIndex].State;
}

bool InputEngineSystem::GetMousePosition(FVector2D& _Position) const
{
	if (__bInputSuppressed || !__bMousePositionValid)
		return false;
	_Position = __MousePosition;
	return true;
}

bool InputEngineSystem::IsGameInputActive() const
{
	const HWND Window = FEngineLoop::GetInstance()->GetHandle();
	return !__bInputSuppressed && Window && GetForegroundWindow() == Window && !IsIconic(Window);
}

void InputEngineSystem::ClearMouseDelta()
{
	__PendingMouseDelta = FVector2D(0.0, 0.0);
	__MouseDelta = FVector2D(0.0, 0.0);
	__bHasAbsoluteMousePosition = false;
	__AbsoluteMouseDevice = nullptr;
}

FVector2D InputEngineSystem::GetMouseDelta() const
{
	return IsGameInputActive() ? __MouseDelta : FVector2D(0.0, 0.0);
}

void InputEngineSystem::HandleRawInput(LPARAM _Data)
{
	if (!IsGameInputActive()) { ClearMouseDelta(); return; }
	RAWINPUT Input{};
	UINT Size = sizeof(Input);
	if (GetRawInputData(reinterpret_cast<HRAWINPUT>(_Data), RID_INPUT, &Input, &Size, sizeof(RAWINPUTHEADER)) == UINT(-1)
		|| Input.header.dwType != RIM_TYPEMOUSE) return;
	const RAWMOUSE& Mouse = Input.data.mouse;
	if ((Mouse.usFlags & MOUSE_MOVE_ABSOLUTE) != 0)
	{
		const bool VirtualDesktop = (Mouse.usFlags & MOUSE_VIRTUAL_DESKTOP) != 0;
		const LONG Left = VirtualDesktop ? GetSystemMetrics(SM_XVIRTUALSCREEN) : 0;
		const LONG Top = VirtualDesktop ? GetSystemMetrics(SM_YVIRTUALSCREEN) : 0;
		const LONG Width = GetSystemMetrics(VirtualDesktop ? SM_CXVIRTUALSCREEN : SM_CXSCREEN);
		const LONG Height = GetSystemMetrics(VirtualDesktop ? SM_CYVIRTUALSCREEN : SM_CYSCREEN);
		const POINT Position{ Left + MulDiv(Mouse.lLastX, Width, 65535), Top + MulDiv(Mouse.lLastY, Height, 65535) };
		if (__bHasAbsoluteMousePosition && __AbsoluteMouseDevice == Input.header.hDevice)
		{
			__PendingMouseDelta.X += Position.x - __LastAbsoluteMousePosition.x;
			__PendingMouseDelta.Y += Position.y - __LastAbsoluteMousePosition.y;
		}
		__LastAbsoluteMousePosition = Position;
		__AbsoluteMouseDevice = Input.header.hDevice;
		__bHasAbsoluteMousePosition = true;
	}
	else
	{
		__PendingMouseDelta.X += Mouse.lLastX;
		__PendingMouseDelta.Y += Mouse.lLastY;
		__bHasAbsoluteMousePosition = false;
	}
}

void InputEngineSystem::SetCursorVisible(bool _Visible)
{
	__bCursorVisible = _Visible;
	UpdateCursorState();
}

void InputEngineSystem::SetCursorLockMode(ECursorLockMode _Mode)
{
	if (_Mode != ECursorLockMode::None && _Mode != ECursorLockMode::Confined && _Mode != ECursorLockMode::Locked) return;
	if (__CursorLockMode != _Mode) ClearMouseDelta();
	__CursorLockMode = _Mode;
	UpdateCursorState();
}

void InputEngineSystem::UpdateCursorState()
{
	const HWND Window = FEngineLoop::GetInstance()->GetHandle();
	const bool Active = IsGameInputActive();
	RECT Client{};
	const bool HasClient = Window && GetClientRect(Window, &Client) && Client.right > 0 && Client.bottom > 0;
	POINT Cursor{};
	const bool HasCursor = GetCursorPos(&Cursor) != FALSE;
	POINT Local = Cursor;
	const bool OverClient = HasClient && HasCursor && ScreenToClient(Window, &Local) && PtInRect(&Client, Local)
		&& WindowFromPoint(Cursor) == Window;
	bool Locked = false;
	bool AppliedClip = false;
	if (Active && HasClient && __CursorLockMode != ECursorLockMode::None)
	{
		RECT Clip = Client;
		const auto Presentation = FEngineLoop::GetInstance()->GetPresentation();
		if (Presentation.IsValid())
		{
			const RECT Image{ Presentation.X, Presentation.Y, Presentation.X + Presentation.Width, Presentation.Y + Presentation.Height };
			IntersectRect(&Clip, &Client, &Image);
		}
		POINT Corners[] = { {Clip.left, Clip.top}, {Clip.right, Clip.bottom} };
		if (Clip.right > Clip.left && Clip.bottom > Clip.top
			&& ClientToScreen(Window, &Corners[0]) && ClientToScreen(Window, &Corners[1]))
		{
			const RECT ScreenClip{ Corners[0].x, Corners[0].y, Corners[1].x, Corners[1].y };
			if (ClipCursor(&ScreenClip))
			{
				__bCursorClipApplied = true;
				AppliedClip = true;
				Locked = __CursorLockMode == ECursorLockMode::Locked;
				if (Locked) SetCursorPos((ScreenClip.left + ScreenClip.right) / 2, (ScreenClip.top + ScreenClip.bottom) / 2);
			}
		}
	}
	if (!AppliedClip && __bCursorClipApplied)
	{
		ClipCursor(nullptr);
		__bCursorClipApplied = false;
	}
	if (!Active) ClearMouseDelta();
	if (OverClient || Locked)
		SetCursor(Active && !__bCursorVisible ? nullptr : LoadCursor(nullptr, IDC_ARROW));
}

bool InputEngineSystem::HandleCursorMessage(HWND _Window, UINT _Message, WPARAM _WParam, LPARAM _LParam)
{
	UNREFERENCED_PARAMETER(_WParam);
	if (_Message != WM_SETCURSOR || _Window != FEngineLoop::GetInstance()->GetHandle() || LOWORD(_LParam) != HTCLIENT) return false;
	SetCursor(IsGameInputActive() && !__bCursorVisible ? nullptr : LoadCursor(nullptr, IDC_ARROW));
	return true;
}

void InputEngineSystem::BeginEditorPlayInput()
{
	if (__bEditorPlayInput) return;
	__bSavedCursorVisible = __bCursorVisible;
	__SavedCursorLockMode = __CursorLockMode;
	__bEditorPlayInput = true;
	ClearMouseDelta();
}

void InputEngineSystem::EndEditorPlayInput()
{
	if (!__bEditorPlayInput) return;
	__bCursorVisible = __bSavedCursorVisible;
	__CursorLockMode = __SavedCursorLockMode;
	__bEditorPlayInput = false;
	SetInputSuppressed(true);
	ClearMouseDelta();
}

int InputEngineSystem::ToVirtualKey(EKey _Key)
{
	switch (_Key)
	{
	case EKey::LeftMouseButton: return VK_LBUTTON;
	case EKey::RightMouseButton: return VK_RBUTTON;
	case EKey::MiddleMouseButton: return VK_MBUTTON;
	case EKey::ThumbMouseButton: return VK_XBUTTON1;
	case EKey::ThumbMouseButton2: return VK_XBUTTON2;

	case EKey::Backspace: return VK_BACK;
	case EKey::Tab: return VK_TAB;
	case EKey::Enter: return VK_RETURN;
	case EKey::Pause: return VK_PAUSE;
	case EKey::CapsLock: return VK_CAPITAL;
	case EKey::Escape: return VK_ESCAPE;
	case EKey::SpaceBar: return VK_SPACE;
	case EKey::PageUp: return VK_PRIOR;
	case EKey::PageDown: return VK_NEXT;
	case EKey::End: return VK_END;
	case EKey::Home: return VK_HOME;
	case EKey::Left: return VK_LEFT;
	case EKey::Up: return VK_UP;
	case EKey::Right: return VK_RIGHT;
	case EKey::Down: return VK_DOWN;
	case EKey::PrintScreen: return VK_SNAPSHOT;
	case EKey::Insert: return VK_INSERT;
	case EKey::Delete: return VK_DELETE;

	case EKey::Num0: return '0'; case EKey::Num1: return '1';
	case EKey::Num2: return '2'; case EKey::Num3: return '3';
	case EKey::Num4: return '4'; case EKey::Num5: return '5';
	case EKey::Num6: return '6'; case EKey::Num7: return '7';
	case EKey::Num8: return '8'; case EKey::Num9: return '9';

	case EKey::A: return 'A'; case EKey::B: return 'B'; case EKey::C: return 'C';
	case EKey::D: return 'D'; case EKey::E: return 'E'; case EKey::F: return 'F';
	case EKey::G: return 'G'; case EKey::H: return 'H'; case EKey::I: return 'I';
	case EKey::J: return 'J'; case EKey::K: return 'K'; case EKey::L: return 'L';
	case EKey::M: return 'M'; case EKey::N: return 'N'; case EKey::O: return 'O';
	case EKey::P: return 'P'; case EKey::Q: return 'Q'; case EKey::R: return 'R';
	case EKey::S: return 'S'; case EKey::T: return 'T'; case EKey::U: return 'U';
	case EKey::V: return 'V'; case EKey::W: return 'W'; case EKey::X: return 'X';
	case EKey::Y: return 'Y'; case EKey::Z: return 'Z';

	case EKey::LeftWindows: return VK_LWIN;
	case EKey::RightWindows: return VK_RWIN;
	case EKey::Application: return VK_APPS;

	case EKey::Numpad0: return VK_NUMPAD0; case EKey::Numpad1: return VK_NUMPAD1;
	case EKey::Numpad2: return VK_NUMPAD2; case EKey::Numpad3: return VK_NUMPAD3;
	case EKey::Numpad4: return VK_NUMPAD4; case EKey::Numpad5: return VK_NUMPAD5;
	case EKey::Numpad6: return VK_NUMPAD6; case EKey::Numpad7: return VK_NUMPAD7;
	case EKey::Numpad8: return VK_NUMPAD8; case EKey::Numpad9: return VK_NUMPAD9;
	case EKey::NumpadMultiply: return VK_MULTIPLY;
	case EKey::NumpadAdd: return VK_ADD;
	case EKey::NumpadSubtract: return VK_SUBTRACT;
	case EKey::NumpadDecimal: return VK_DECIMAL;
	case EKey::NumpadDivide: return VK_DIVIDE;

	case EKey::F1: return VK_F1; case EKey::F2: return VK_F2;
	case EKey::F3: return VK_F3; case EKey::F4: return VK_F4;
	case EKey::F5: return VK_F5; case EKey::F6: return VK_F6;
	case EKey::F7: return VK_F7; case EKey::F8: return VK_F8;
	case EKey::F9: return VK_F9; case EKey::F10: return VK_F10;
	case EKey::F11: return VK_F11; case EKey::F12: return VK_F12;
	case EKey::F13: return VK_F13; case EKey::F14: return VK_F14;
	case EKey::F15: return VK_F15; case EKey::F16: return VK_F16;
	case EKey::F17: return VK_F17; case EKey::F18: return VK_F18;
	case EKey::F19: return VK_F19; case EKey::F20: return VK_F20;
	case EKey::F21: return VK_F21; case EKey::F22: return VK_F22;
	case EKey::F23: return VK_F23; case EKey::F24: return VK_F24;

	case EKey::NumLock: return VK_NUMLOCK;
	case EKey::ScrollLock: return VK_SCROLL;
	case EKey::LeftShift: return VK_LSHIFT;
	case EKey::RightShift: return VK_RSHIFT;
	case EKey::LeftControl: return VK_LCONTROL;
	case EKey::RightControl: return VK_RCONTROL;
	case EKey::LeftAlt: return VK_LMENU;
	case EKey::RightAlt: return VK_RMENU;

	case EKey::Semicolon: return VK_OEM_1;
	case EKey::Equals: return VK_OEM_PLUS;
	case EKey::Comma: return VK_OEM_COMMA;
	case EKey::Minus: return VK_OEM_MINUS;
	case EKey::Period: return VK_OEM_PERIOD;
	case EKey::Slash: return VK_OEM_2;
	case EKey::Grave: return VK_OEM_3;
	case EKey::LeftBracket: return VK_OEM_4;
	case EKey::Backslash: return VK_OEM_5;
	case EKey::RightBracket: return VK_OEM_6;
	case EKey::Apostrophe: return VK_OEM_7;

	case EKey::BrowserBack: return VK_BROWSER_BACK;
	case EKey::BrowserForward: return VK_BROWSER_FORWARD;
	case EKey::BrowserRefresh: return VK_BROWSER_REFRESH;
	case EKey::BrowserStop: return VK_BROWSER_STOP;
	case EKey::BrowserSearch: return VK_BROWSER_SEARCH;
	case EKey::BrowserFavorites: return VK_BROWSER_FAVORITES;
	case EKey::BrowserHome: return VK_BROWSER_HOME;
	case EKey::VolumeMute: return VK_VOLUME_MUTE;
	case EKey::VolumeDown: return VK_VOLUME_DOWN;
	case EKey::VolumeUp: return VK_VOLUME_UP;
	case EKey::MediaNextTrack: return VK_MEDIA_NEXT_TRACK;
	case EKey::MediaPreviousTrack: return VK_MEDIA_PREV_TRACK;
	case EKey::MediaStop: return VK_MEDIA_STOP;
	case EKey::MediaPlayPause: return VK_MEDIA_PLAY_PAUSE;
	case EKey::LaunchMail: return VK_LAUNCH_MAIL;
	case EKey::LaunchMediaSelect: return VK_LAUNCH_MEDIA_SELECT;
	case EKey::LaunchApplication1: return VK_LAUNCH_APP1;
	case EKey::LaunchApplication2: return VK_LAUNCH_APP2;
	case EKey::Hangul: return VK_HANGUL;
	case EKey::Hanja: return VK_HANJA;
	case EKey::OEM102: return VK_OEM_102;
	}

	return -1;
}

void InputEngineSystem::HandleKeyMessage(UINT _Message, WPARAM _Key, LPARAM _Data)
{
	if (_Message == WM_KILLFOCUS)
	{
		__EnterDown = false;
		__NumpadEnterDown = false;
		ClearMouseDelta();
		UpdateCursorState();
		return;
	}
	if (__bInputSuppressed) return;
	if (_Key != VK_RETURN) return;
	const bool Down = _Message == WM_KEYDOWN || _Message == WM_SYSKEYDOWN;
	if (!Down && _Message != WM_KEYUP && _Message != WM_SYSKEYUP) return;
	if ((_Data & (LPARAM{ 1 } << 24)) != 0) __NumpadEnterDown = Down;
	else __EnterDown = Down;
}

void InputEngineSystem::SetInputSuppressed(bool _Suppressed)
{
	if (__bInputSuppressed != _Suppressed)
	{
		__bInputSuppressed = _Suppressed;
		__KeyStates.fill(FKeyStateData{});
		__EnterDown = false;
		__NumpadEnterDown = false;
		__bMousePositionValid = false;
		ClearMouseDelta();
	}
	UpdateCursorState();
}
