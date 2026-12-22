#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

struct ID3D11Device;
struct ID3D11DeviceContext;
struct ImGuiContext;

class FImGuiHost final
{
public:
    FImGuiHost() = default;
    ~FImGuiHost();
    FImGuiHost(const FImGuiHost&) = delete;
    FImGuiHost& operator=(const FImGuiHost&) = delete;

    static void EnableDpiAwareness();
    static LRESULT HandleMessage(HWND Window, UINT Message, WPARAM WParam, LPARAM LParam);

    HRESULT Initialize(HWND GameWindow);
    void BeginFrame();
    void Render();
    void ReleaseInputFocus();
    void Shutdown();
    bool IsInitialized() const { return __Context != nullptr && __PlatformReady && __RendererReady; }
    ID3D11Device* GetDevice() const { return __Device; }

private:
    void ConfigureStyleAndFonts();

    ImGuiContext* __Context = nullptr;
    ID3D11Device* __Device = nullptr;
    ID3D11DeviceContext* __DeviceContext = nullptr;
    bool __PlatformReady = false;
    bool __RendererReady = false;
    bool __FrameStarted = false;
};
