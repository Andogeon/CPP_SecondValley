#pragma once
#include "UE/Texture.h"
#include <array>
#include <map>
#include <memory>
#include <string>
#include <vector>

class SpriteLibrary;
class AnimationClip;

struct FFarmerAppearanceAssets final
{
    // 원본 몸/팔 Sprite는 하나만 공유하고 피부색은 Renderer의 팔레트로 선택.
    std::shared_ptr<const SpriteLibrary> __Body;
    std::array<std::vector<FTextureColorRemap>, 3> __SkinPalettes;
    std::vector<std::shared_ptr<const SpriteLibrary>> __Shirts;
    std::vector<std::shared_ptr<const SpriteLibrary>> __Pants;
    std::vector<std::shared_ptr<const SpriteLibrary>> __Hair;
    std::vector<std::shared_ptr<const SpriteLibrary>> __Hats;
    std::map<std::string, std::shared_ptr<const AnimationClip>> __Clips;
};

namespace FarmerAppearance
{
    std::shared_ptr<const FFarmerAppearanceAssets> Load();
}
