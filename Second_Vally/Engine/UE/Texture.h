#pragma once

#include "AssetResource.h"
#include <Windows.h>
#include <memory>
#include <cstdint>
#include <span>

struct FTextureColorRemap
{
    std::uint32_t __From = 0;
    std::uint32_t __To = 0;
};

// AlphaBlend uses a premultiplied GDI surface. Rotated sprites fall back to GDI+.
enum class ESpriteRenderMode { GdiPlus, AlphaBlend };

class ENGINE_API Texture final : public AssetResource
{
public:
    Texture();
    ~Texture() override;
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    bool TryGetPixel(unsigned int _X, unsigned int _Y, std::uint32_t& _ARGB) const;
    bool DrawRegion(HDC _DC, const RECT& _Source, const RECT& _Destination, double _Rotation = 0.0,
        COLORREF _Tint = RGB(255, 255, 255), float _Opacity = 1.0f, bool _FlipX = false,
        std::span<const FTextureColorRemap> _ColorRemap = {},
        ESpriteRenderMode _RenderMode = ESpriteRenderMode::GdiPlus,
        bool _UseColorKey = false, COLORREF _ColorKey = RGB(255, 0, 255)) const;
    bool Draw(HDC _DC, const RECT& _Destination, COLORREF _Tint = RGB(255, 255, 255), float _Opacity = 1.0f, double _Rotation = 0.0) const;
    bool DrawTransparent(HDC _DC, const RECT& _Destination, COLORREF _ColorKey,
        COLORREF _Tint = RGB(255, 255, 255), float _Opacity = 1.0f, double _Rotation = 0.0) const;

protected:
    bool LoadResource(const std::filesystem::path& _FilePath, FString& _Error) override;

private:
    struct Implementation;
    std::unique_ptr<Implementation> __Implementation;
};
