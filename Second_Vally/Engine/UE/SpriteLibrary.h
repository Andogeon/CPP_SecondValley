#pragma once

#include "CoreMinimal.h"
#include <map>
#include <memory>
#include <string>

class Sprite;

// Build once, then share as const data. Outfit overrides belong to each component.
class ENGINE_API SpriteLibrary final
{
public:
    bool Add(const std::string& _Category, const std::string& _Label, std::shared_ptr<const Sprite> _Sprite);
    std::shared_ptr<const Sprite> Find(const std::string& _Category, const std::string& _Label) const;
    size_t GetCategoryCount() const { return __Categories.size(); }
    size_t GetLabelCount(const std::string& _Category) const;

private:
    std::map<std::string, std::map<std::string, std::shared_ptr<const Sprite>>> __Categories;
};
