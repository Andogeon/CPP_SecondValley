#include "ImGuiHost.h"

#include "ThirdParty/ImGui/imgui.h"
#include "ThirdParty/ImGui/backends/imgui_impl_win32.h"
#include "ThirdParty/ImGui/backends/imgui_impl_dx11.h"

#include <d3d11.h>
#include <string>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

FImGuiHost::~FImGuiHost()
{
    Shutdown();
}

void FImGuiHost::EnableDpiAwareness()
{
    ImGui_ImplWin32_EnableDpiAwareness();
}

LRESULT FImGuiHost::HandleMessage(HWND Window, UINT Message, WPARAM WParam, LPARAM LParam)
{
    if (ImGui::GetCurrentContext() == nullptr || ImGui::GetIO().BackendPlatformUserData == nullptr)
        return 0;

    return ImGui_ImplWin32_WndProcHandler(Window, Message, WParam, LParam);
}

HRESULT FImGuiHost::Initialize(HWND GameWindow)
{
    if (IsInitialized())
        return S_FALSE;

    if (GameWindow == nullptr || !IsWindow(GameWindow))
        return E_HANDLE;

    if (ImGui::GetCurrentContext() != nullptr)
        return E_UNEXPECTED;

    const D3D_FEATURE_LEVEL Levels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    D3D_FEATURE_LEVEL SelectedLevel = {};
    HRESULT Result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT, Levels, ARRAYSIZE(Levels), D3D11_SDK_VERSION,
        &__Device, &SelectedLevel, &__DeviceContext);

    if (FAILED(Result))
    {
        if (__DeviceContext) { __DeviceContext->Release(); __DeviceContext = nullptr; }
        if (__Device) { __Device->Release(); __Device = nullptr; }

        Result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, Levels, ARRAYSIZE(Levels), D3D11_SDK_VERSION,
            &__Device, &SelectedLevel, &__DeviceContext);
    }
    if (FAILED(Result))
    {
        Shutdown();
        return Result;
    }

    IMGUI_CHECKVERSION();
    __Context = ImGui::CreateContext();
    ImGuiIO& IO = ImGui::GetIO();
    IO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_ViewportsEnable;
    IO.ConfigViewportsNoAutoMerge = true;
    IO.ConfigViewportsNoTaskBarIcon = true;
    IO.ConfigViewportsNoDecoration = true;
    IO.IniFilename = nullptr;
    IO.LogFilename = nullptr;
    ConfigureStyleAndFonts();

    __PlatformReady = ImGui_ImplWin32_Init(GameWindow);
    if (!__PlatformReady)
    {
        Shutdown();
        return E_FAIL;
    }
    __RendererReady = ImGui_ImplDX11_Init(__Device, __DeviceContext);
    if (!__RendererReady || !ImGui_ImplDX11_CreateDeviceObjects())
    {
        Shutdown();
        return E_FAIL;
    }
    return S_OK;
}

void FImGuiHost::ConfigureStyleAndFonts()
{
    ImGuiIO& IO = ImGui::GetIO();
    wchar_t WindowsDirectory[MAX_PATH] = {};
    const UINT Count = GetWindowsDirectoryW(WindowsDirectory, ARRAYSIZE(WindowsDirectory));
    bool FontLoaded = false;
    if (Count > 0 && Count < ARRAYSIZE(WindowsDirectory))
    {
        const std::wstring FontPath = std::wstring(WindowsDirectory) + TEXT("\\Fonts\\malgun.ttf");
        HANDLE File = CreateFileW(FontPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (File != INVALID_HANDLE_VALUE)
        {
            LARGE_INTEGER Size = {};
            if (GetFileSizeEx(File, &Size) && Size.QuadPart > 0 && Size.QuadPart < 64 * 1024 * 1024)
            {
                void* Bytes = ImGui::MemAlloc(static_cast<size_t>(Size.QuadPart));
                DWORD Read = 0;
                if (Bytes && ReadFile(File, Bytes, static_cast<DWORD>(Size.QuadPart), &Read, nullptr)
                    && Read == static_cast<DWORD>(Size.QuadPart))
                {
                    ImFontConfig Config;
                    Config.OversampleH = 1;
                    Config.OversampleV = 1;
                    Config.PixelSnapH = true;
                    FontLoaded = IO.Fonts->AddFontFromMemoryTTF(Bytes, static_cast<int>(Read), 18.0f,
                        &Config, IO.Fonts->GetGlyphRangesKorean()) != nullptr;
                }
                else if (Bytes)
                    ImGui::MemFree(Bytes);
            }
            CloseHandle(File);
        }
    }
    if (!FontLoaded)
        IO.Fonts->AddFontDefault();

    ImGui::StyleColorsDark();
    ImGuiStyle& Style = ImGui::GetStyle();
    Style.WindowPadding = ImVec2(16.0f, 14.0f);
    Style.FramePadding = ImVec2(9.0f, 6.0f);
    Style.ItemSpacing = ImVec2(10.0f, 10.0f);
    Style.ItemInnerSpacing = ImVec2(7.0f, 5.0f);
    Style.FrameRounding = 5.0f;
    Style.GrabRounding = 4.0f;
    Style.ScrollbarRounding = 5.0f;
    Style.PopupRounding = 5.0f;
    Style.WindowRounding = 0.0f;
    Style.WindowBorderSize = 1.0f;
    Style.FrameBorderSize = 0.0f;
    Style.WindowTitleAlign = ImVec2(0.02f, 0.5f);
    Style.Colors[ImGuiCol_WindowBg] = ImVec4(0.055f, 0.070f, 0.100f, 1.0f);
    Style.Colors[ImGuiCol_TitleBg] = ImVec4(0.070f, 0.090f, 0.135f, 1.0f);
    Style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.095f, 0.145f, 0.205f, 1.0f);
    Style.Colors[ImGuiCol_Border] = ImVec4(0.20f, 0.27f, 0.35f, 0.85f);
    Style.Colors[ImGuiCol_FrameBg] = ImVec4(0.095f, 0.125f, 0.170f, 1.0f);
    Style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.13f, 0.19f, 0.25f, 1.0f);
    Style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.15f, 0.23f, 0.31f, 1.0f);
    Style.Colors[ImGuiCol_Button] = ImVec4(0.10f, 0.30f, 0.37f, 1.0f);
    Style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.13f, 0.44f, 0.50f, 1.0f);
    Style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.10f, 0.36f, 0.42f, 1.0f);
    Style.Colors[ImGuiCol_CheckMark] = ImVec4(0.28f, 0.84f, 0.75f, 1.0f);
    Style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.28f, 0.74f, 0.70f, 1.0f);
    Style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.40f, 0.95f, 0.85f, 1.0f);
    Style.Colors[ImGuiCol_Header] = ImVec4(0.12f, 0.24f, 0.31f, 1.0f);
    Style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.16f, 0.35f, 0.43f, 1.0f);
    Style.Colors[ImGuiCol_Text] = ImVec4(0.91f, 0.94f, 0.98f, 1.0f);
    Style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.60f, 0.70f, 1.0f);
}

void FImGuiHost::BeginFrame()
{
    if (!IsInitialized() || __FrameStarted)
        return;
    ImGui::SetCurrentContext(__Context);
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    __FrameStarted = true;
}

void FImGuiHost::Render()
{
    if (!IsInitialized() || !__FrameStarted)
        return;
    ImGui::SetCurrentContext(__Context);
    ImGui::Render();
    __FrameStarted = false;
    ImGui::UpdatePlatformWindows();
    ImGui::RenderPlatformWindowsDefault();
}

void FImGuiHost::ReleaseInputFocus()
{
    if (!IsInitialized()) return;
    ImGui::SetCurrentContext(__Context);
    ImGui::SetWindowFocus(nullptr);
    ImGui::GetIO().ClearInputKeys();
    ImGui::GetIO().ClearInputMouse();
}

void FImGuiHost::Shutdown()
{
    if (__Context)
    {
        ImGui::SetCurrentContext(__Context);
        if (__FrameStarted)
        {
            ImGui::EndFrame();
            __FrameStarted = false;
        }
        if (__RendererReady) ImGui_ImplDX11_Shutdown();
        if (__PlatformReady) ImGui_ImplWin32_Shutdown();
        __RendererReady = false;
        __PlatformReady = false;
        ImGui::DestroyContext(__Context);
        __Context = nullptr;
    }
    if (__DeviceContext)
    {
        __DeviceContext->ClearState();
        __DeviceContext->Release();
        __DeviceContext = nullptr;
    }
    if (__Device)
    {
        __Device->Release();
        __Device = nullptr;
    }
}