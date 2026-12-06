#include "pch.h"
#include "SpriteAtlas.h"
#pragma push_macro("Super")
#undef Super
#include <objbase.h>
#include <xmllite.h>
#include <shlwapi.h>
#include <wrl/client.h>
#pragma pop_macro("Super")
#include <cmath>
#include <cwchar>

#pragma comment(lib, "xmllite.lib")
#pragma comment(lib, "shlwapi.lib")

namespace
{
    std::wstring Attribute(IXmlReader* _Reader, const wchar_t* _Name)
    {
        if (_Reader->MoveToAttributeByName(_Name, nullptr) != S_OK) return {};
        const wchar_t* Value = nullptr;
        UINT Length = 0;
        const HRESULT Result = _Reader->GetValue(&Value, &Length);
        std::wstring Text = SUCCEEDED(Result) && Value ? std::wstring(Value, Length) : std::wstring{};
        _Reader->MoveToElement();
        return Text;
    }

    bool Number(IXmlReader* _Reader, const wchar_t* _Name, double& _Value, bool _Required, double _Default = 0.0)
    {
        const auto Text = Attribute(_Reader, _Name);
        if (Text.empty()) { _Value = _Default; return !_Required; }
        wchar_t* End = nullptr;
        _Value = std::wcstod(Text.c_str(), &End);
        return End != Text.c_str() && *End == L'\0' && std::isfinite(_Value);
    }

    std::string Utf8(const std::wstring& _Text)
    {
        const int Length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, _Text.data(),
            static_cast<int>(_Text.size()), nullptr, 0, nullptr, nullptr);
        if (Length <= 0) return {};
        std::string Result(Length, '\0');
        if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, _Text.data(), static_cast<int>(_Text.size()),
            Result.data(), Length, nullptr, nullptr) != Length) return {};
        return Result;
    }
}

bool SpriteAtlas::LoadResource(const std::filesystem::path& _FilePath, FString& _Error)
{
    const auto Fail = [&](const wchar_t* _Message) { _Error = _Message; return false; };
    Microsoft::WRL::ComPtr<IStream> Stream;
    Microsoft::WRL::ComPtr<IXmlReader> Reader;
    if (FAILED(SHCreateStreamOnFileEx(_FilePath.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE,
        FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, Stream.GetAddressOf())) ||
        FAILED(CreateXmlReader(__uuidof(IXmlReader), reinterpret_cast<void**>(Reader.GetAddressOf()), nullptr)))
        return Fail(TEXT("Cannot open sprite atlas XML."));
    if (FAILED(Reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit)) ||
        FAILED(Reader->SetInput(Stream.Get()))) return Fail(TEXT("Cannot initialize sprite atlas XML reader."));
    std::map<std::string, std::vector<FAnimationFrame>> Clips;
    std::filesystem::path ImagePath;
    unsigned int Width = 0, Height = 0;
    bool RootSeen = false;
    XmlNodeType Node;
    HRESULT Result;
    while ((Result = Reader->Read(&Node)) == S_OK)
    {
        if (Node != XmlNodeType_Element) continue;
        const wchar_t* LocalName = nullptr;
        UINT Depth = 0;
        if (FAILED(Reader->GetLocalName(&LocalName, nullptr)) || FAILED(Reader->GetDepth(&Depth)))
            return Fail(TEXT("Invalid sprite atlas XML element."));
        const std::wstring Name(LocalName);
        if (Depth == 0)
        {
            if (RootSeen || Name != TEXT("TextureAtlas")) return Fail(TEXT("Expected a TextureAtlas root."));
            RootSeen = true;
            double W, H;
            if (!Number(Reader.Get(), TEXT("width"), W, true) || !Number(Reader.Get(), TEXT("height"), H, true) ||
                W < 1 || H < 1 || W > 16384 || H > 16384 || std::floor(W) != W || std::floor(H) != H)
                return Fail(TEXT("Invalid atlas dimensions."));
            Width = static_cast<unsigned int>(W);
            Height = static_cast<unsigned int>(H);
            ImagePath = Attribute(Reader.Get(), TEXT("imagePath"));
            if (ImagePath.empty() || ImagePath.has_root_path()) return Fail(TEXT("Atlas imagePath must be relative."));
            for (const auto& Part : ImagePath) if (Part == TEXT("..")) return Fail(TEXT("Atlas imagePath cannot escape its folder."));
            continue;
        }
        if (!RootSeen || Depth != 1 || Name != TEXT("sprite")) return Fail(TEXT("Expected sprite elements inside TextureAtlas."));
        auto ClipName = Attribute(Reader.Get(), TEXT("name"));
        if (ClipName.empty()) ClipName = Attribute(Reader.Get(), TEXT("n"));
        const auto Key = Utf8(ClipName);
        if (Key.empty()) return Fail(TEXT("Sprite is missing its animation name."));
        const auto Rotation = Attribute(Reader.Get(), TEXT("r"));
        if (!Rotation.empty() && Rotation != TEXT("n")) return Fail(TEXT("Rotated atlas frames are not supported."));
        double X, Y, W, H;
        if (!Number(Reader.Get(), TEXT("x"), X, true) || !Number(Reader.Get(), TEXT("y"), Y, true) ||
            !Number(Reader.Get(), TEXT("w"), W, true) || !Number(Reader.Get(), TEXT("h"), H, true) ||
            X < 0 || Y < 0 || W <= 0 || H <= 0 || X + W > Width || Y + H > Height ||
            std::floor(X) != X || std::floor(Y) != Y || std::floor(W) != W || std::floor(H) != H)
            return Fail(TEXT("Sprite rectangle is outside the texture."));
        FAnimationFrame Frame;
        Frame.__Source = { static_cast<LONG>(X), static_cast<LONG>(Y), static_cast<LONG>(X + W), static_cast<LONG>(Y + H) };
        if (!Number(Reader.Get(), TEXT("oX"), Frame.__TrimOffset.X, false) ||
            !Number(Reader.Get(), TEXT("oY"), Frame.__TrimOffset.Y, false) ||
            !Number(Reader.Get(), TEXT("oW"), Frame.__OriginalSize.X, false, W) ||
            !Number(Reader.Get(), TEXT("oH"), Frame.__OriginalSize.Y, false, H) ||
            !Number(Reader.Get(), TEXT("pX"), Frame.__Pivot.X, false, 0.5) ||
            !Number(Reader.Get(), TEXT("pY"), Frame.__Pivot.Y, false, 0.5) ||
            !Number(Reader.Get(), TEXT("duration"), Frame.__Duration, false, 0.1) ||
            !Frame.IsValid(Width, Height)) return Fail(TEXT("Invalid sprite trim, pivot or duration."));
        Clips[Key].push_back(Frame);
    }
    if (FAILED(Result) || !RootSeen || Clips.empty()) return Fail(TEXT("Malformed or empty sprite atlas XML."));
    __Clips = std::move(Clips);
    __ImagePath = std::move(ImagePath);
    __Width = Width;
    __Height = Height;
    _Error.Empty();
    return true;
}
