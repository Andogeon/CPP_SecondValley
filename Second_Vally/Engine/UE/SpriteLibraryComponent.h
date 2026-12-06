#pragma once

#include "ActorComponent.h"
#include "SpriteLibrary.h"
#include <cstdint>
#include <map>
#include <memory>
#include <string>

class ENGINE_API USpriteLibraryComponent final : public UActorComponent
{
public:
    USpriteLibraryComponent();
    void SetLibrary(std::shared_ptr<const SpriteLibrary> _Library);
    const std::shared_ptr<const SpriteLibrary>& GetLibrary() const { return __Library; }
    bool SetCategoryOverride(const std::string& _Category, std::shared_ptr<const SpriteLibrary> _Library);
    void ClearOverrides();
    std::shared_ptr<const Sprite> Resolve(const std::string& _Category, const std::string& _Label) const;
    uint64_t GetRevision() const { return __Revision; }

private:
    std::shared_ptr<const SpriteLibrary> __Library;
    std::map<std::string, std::shared_ptr<const SpriteLibrary>> __Overrides;
    uint64_t __Revision = 0;
};
