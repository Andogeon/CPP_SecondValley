#pragma once

#include "AssetResource.h"
#include "Animation.h"
#include <map>
#include <string>

class ENGINE_API SpriteAtlas final : public AssetResource
{
public:
    SpriteAtlas() = default;
    const std::map<std::string, std::vector<FAnimationFrame>>& GetClips() const { return __Clips; }
    const std::filesystem::path& GetImagePath() const { return __ImagePath; }
    unsigned int GetWidth() const { return __Width; }
    unsigned int GetHeight() const { return __Height; }

protected:
    bool LoadResource(const std::filesystem::path& _FilePath, FString& _Error) override;

private:
    std::map<std::string, std::vector<FAnimationFrame>> __Clips;
    std::filesystem::path __ImagePath;
    unsigned int __Width = 0;
    unsigned int __Height = 0;
};
