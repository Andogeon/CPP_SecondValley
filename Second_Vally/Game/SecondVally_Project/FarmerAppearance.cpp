#include "pch.h"
#include "FarmerAppearance.h"
#include "UE/AnimationClip.h"
#include "UE/Sprite.h"
#include "UE/SpriteLibrary.h"
#include "UE/ResourceEngineSystem.h"
#include <array>

namespace
{
    constexpr const char* Directions[] = { "down", "right", "up", "left" };
    constexpr int SourceRows[] = { 0, 1, 2, 1 };
    constexpr int ClothingRows[] = { 0, 1, 3, 2 };
    constexpr std::array ShirtStyles{ 0, 1, 2, 3, 8, 10 };
    constexpr std::array PantsStyles{ 0, 1, 2 };
    constexpr std::array HairStyles{ 0, 1, 2, 6 };
    constexpr std::array HatStyles{ -1, 0, 1, 4 };
    constexpr std::array SkinRows{ 3, 5, 9 };
    using FBobOffsets = std::array<std::array<int, 3>, 4>;
    enum class EPart { Body, Arms, Shirt, Pants, Hair, Hat };

    std::shared_ptr<Texture> LoadSource(const TCHAR* _Name, unsigned int _Width, unsigned int _Height)
    {
        const std::wstring Key = std::wstring(TEXT("Num/Characters/Farmer/")) + _Name;
        auto Image = ResourceEngineSystem::GetInstance()->LoadTexture(FString(Key));
        if (!Image || Image->GetWidth() != _Width || Image->GetHeight() != _Height)
        {
            const std::wstring Message = TEXT("Farmer source missing or atlas dimensions changed: ") + Key + TEXT("\n");
            OutputDebugStringW(Message.c_str());
            return nullptr;
        }
        return Image;
    }

    bool FindOpaqueTop(const Texture& _Texture, int _X, int _Y, int& _Top)
    {
        for (int Y = 0; Y < 32; ++Y)
            for (int X = 0; X < 16; ++X)
            {
                uint32_t Pixel = 0;
                if (!_Texture.TryGetPixel(_X + X, _Y + Y, Pixel)) return false;
                if ((Pixel >> 24) != 0)
                {
                    _Top = Y;
                    return true;
                }
            }
        return false;
    }

    bool BuildBobOffsets(const Texture& _Body, FBobOffsets& _Offsets)
    {
        for (int Direction = 0; Direction < 4; ++Direction)
        {
            const int Y = SourceRows[Direction] * 32;
            int IdleTop = 0;
            if (!FindOpaqueTop(_Body, 0, Y, IdleTop)) return false;
            for (int Pose = 0; Pose < 3; ++Pose)
            {
                int PoseTop = 0;
                if (!FindOpaqueTop(_Body, Pose * 16, Y, PoseTop)) return false;
                _Offsets[Direction][Pose] = PoseTop - IdleTop;
            }
        }
        return true;
    }

    std::shared_ptr<const Sprite> CreateNoHat(const std::shared_ptr<Texture>& _Hats)
    {
        // 원본에서 실제 투명한 한 픽셀을 참조. 새 이미지나 사본을 생성하지 않음.
        for (unsigned int Y = 0; Y < _Hats->GetHeight(); ++Y)
            for (unsigned int X = 0; X < _Hats->GetWidth(); ++X)
            {
                uint32_t Pixel = 0;
                if (!_Hats->TryGetPixel(X, Y, Pixel)) return nullptr;
                if ((Pixel >> 24) != 0) continue;
                FAnimationFrame Frame;
                Frame.__Source = { static_cast<LONG>(X), static_cast<LONG>(Y), static_cast<LONG>(X + 1), static_cast<LONG>(Y + 1) };
                Frame.__OriginalSize = { 32.0, 40.0 };
                Frame.__Pivot = { 0.5, 0.9 };
                return Sprite::Create(_Hats, Frame);
            }
        return nullptr;
    }

    bool AddPart(SpriteLibrary& _Library, const std::string& _Category, const std::shared_ptr<Texture>& _Texture,
        EPart _Part, int _Style, const FBobOffsets& _Bob)
    {
        std::shared_ptr<const Sprite> NoHat;
        if (_Part == EPart::Hat && _Style < 0)
        {
            NoHat = CreateNoHat(_Texture);
            if (!NoHat) return false;
        }
        for (int Direction = 0; Direction < 4; ++Direction)
            for (int Pose = 0; Pose < 3; ++Pose)
            {
                const std::string Label = std::string(Directions[Direction]) + "." + std::to_string(Pose);
                if (NoHat)
                {
                    if (!_Library.Add(_Category, Label, NoHat)) return false;
                    continue;
                }
                FAnimationFrame Frame;
                Frame.__OriginalSize = { 32.0, 40.0 };
                Frame.__Pivot = { 0.5, 0.9 };
                Frame.__TrimOffset = { 8.0, 4.0 };
                LONG X = 0, Y = 0, Width = 16, Height = 32;
                bool FlipX = false;
                switch (_Part)
                {
                case EPart::Body:
                case EPart::Arms:
                    X = (Pose + (_Part == EPart::Arms ? 6 : 0)) * 16;
                    Y = SourceRows[Direction] * 32;
                    FlipX = Direction == 3;
                    break;
                case EPart::Shirt:
                    X = (_Style % 16) * 8;
                    Y = (_Style / 16) * 32 + ClothingRows[Direction] * 8;
                    Width = Height = 8;
                    Frame.__TrimOffset = { 12.0, 18.0 };
                    Frame.__Offset = { 0.0, static_cast<double>(_Bob[Direction][Pose]) };
                    break;
                case EPart::Pants:
                    X = (_Style % 10) * 192 + Pose * 16;
                    Y = (_Style / 10) * 688 + SourceRows[Direction] * 32;
                    FlipX = Direction == 3;
                    break;
                case EPart::Hair:
                    X = (_Style % 8) * 16;
                    Y = (_Style / 8) * 96 + SourceRows[Direction] * 32;
                    Frame.__Offset = { 0.0, static_cast<double>(_Bob[Direction][Pose]) };
                    FlipX = Direction == 3;
                    break;
                case EPart::Hat:
                    X = (_Style % 12) * 20;
                    Y = (_Style / 12) * 80 + ClothingRows[Direction] * 20;
                    Width = Height = 20;
                    Frame.__TrimOffset = { 6.0, 0.0 };
                    Frame.__Offset = { 0.0, static_cast<double>(_Bob[Direction][Pose]) };
                    break;
                }
                Frame.__Source = { X, Y, X + Width, Y + Height };
                auto Image = Sprite::Create(_Texture, Frame, FlipX);
                if (!Image || !_Library.Add(_Category, Label, Image)) return false;
            }
        return true;
    }

    template<size_t Count>
    bool AddStyles(std::vector<std::shared_ptr<const SpriteLibrary>>& _Destination, const std::string& _Category,
        const std::shared_ptr<Texture>& _Texture, EPart _Part, const std::array<int, Count>& _Styles, const FBobOffsets& _Bob)
    {
        for (int Style : _Styles)
        {
            auto Library = std::make_shared<SpriteLibrary>();
            if (!AddPart(*Library, _Category, _Texture, _Part, Style, _Bob)) return false;
            _Destination.push_back(Library);
        }
        return true;
    }

    bool BuildSkinPalettes(const Texture& _Colors, FFarmerAppearanceAssets& _Assets)
    {
        for (size_t Skin = 0; Skin < SkinRows.size(); ++Skin)
            for (unsigned int X = 0; X < 3; ++X)
            {
                FTextureColorRemap Color;
                if (!_Colors.TryGetPixel(X, 0, Color.__From) ||
                    !_Colors.TryGetPixel(X, SkinRows[Skin], Color.__To)) return false;
                _Assets.__SkinPalettes[Skin].push_back(Color);
            }
        return true;
    }
}

std::shared_ptr<const FFarmerAppearanceAssets> FarmerAppearance::Load()
{
    static std::weak_ptr<const FFarmerAppearanceAssets> Cached;
    if (auto Existing = Cached.lock()) return Existing;
    // Content/Num 원본 여섯 장만 로딩. 부위별 새 Texture나 사전 변환 strip은 없음.
    auto Body = LoadSource(TEXT("farmer_base_bald"), 288, 672);
    auto Colors = LoadSource(TEXT("skinColors"), 3, 24);
    auto Shirts = LoadSource(TEXT("shirts"), 256, 608);
    auto Pants = LoadSource(TEXT("pants"), 1920, 1376);
    auto Hair = LoadSource(TEXT("hairstyles"), 128, 672);
    auto Hats = LoadSource(TEXT("hats"), 240, 880);
    if (!Body || !Colors || !Shirts || !Pants || !Hair || !Hats) return nullptr;
    FBobOffsets Bob{};
    if (!BuildBobOffsets(*Body, Bob)) return nullptr;
    auto Assets = std::make_shared<FFarmerAppearanceAssets>();
    auto BodyLibrary = std::make_shared<SpriteLibrary>();
    if (!AddPart(*BodyLibrary, "Body", Body, EPart::Body, 0, Bob) ||
        !AddPart(*BodyLibrary, "Arms", Body, EPart::Arms, 0, Bob)) return nullptr;
    Assets->__Body = BodyLibrary;
    if (!BuildSkinPalettes(*Colors, *Assets) ||
        !AddStyles(Assets->__Shirts, "Shirt", Shirts, EPart::Shirt, ShirtStyles, Bob) ||
        !AddStyles(Assets->__Pants, "Pants", Pants, EPart::Pants, PantsStyles, Bob) ||
        !AddStyles(Assets->__Hair, "Hair", Hair, EPart::Hair, HairStyles, Bob) ||
        !AddStyles(Assets->__Hats, "Hat", Hats, EPart::Hat, HatStyles, Bob)) return nullptr;
    for (const char* Direction : Directions)
    {
        std::vector<FAnimationKeyframe> Walk;
        for (int Pose : { 0, 1, 0, 2 })
        {
            FAnimationKeyframe Key;
            Key.__Duration = 0.13;
            Key.__Label = std::string(Direction) + "." + std::to_string(Pose);
            Walk.push_back(Key);
        }
        auto WalkClip = AnimationClip::Create(Walk);
        auto IdleClip = AnimationClip::Create({ Walk.front() });
        if (!WalkClip || !IdleClip) return nullptr;
        Assets->__Clips.emplace("walk." + std::string(Direction), WalkClip);
        Assets->__Clips.emplace("idle." + std::string(Direction), IdleClip);
    }
    Cached = Assets;
    return Assets;
}
