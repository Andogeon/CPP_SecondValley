#include "pch.h"
#include "SpriteLibrary.h"
#include "Sprite.h"

bool SpriteLibrary::Add(const std::string& _Category, const std::string& _Label, std::shared_ptr<const Sprite> _Sprite)
{
    if (_Category.empty() || _Label.empty() || !_Sprite) return false;
    return __Categories[_Category].emplace(_Label, std::move(_Sprite)).second;
}

std::shared_ptr<const Sprite> SpriteLibrary::Find(const std::string& _Category, const std::string& _Label) const
{
    const auto Category = __Categories.find(_Category);
    if (Category == __Categories.end()) return nullptr;
    const auto Label = Category->second.find(_Label);
    return Label == Category->second.end() ? nullptr : Label->second;
}

size_t SpriteLibrary::GetLabelCount(const std::string& _Category) const
{
    const auto Category = __Categories.find(_Category);
    return Category == __Categories.end() ? 0 : Category->second.size();
}
