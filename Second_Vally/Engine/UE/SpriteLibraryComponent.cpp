#include "pch.h"
#include "SpriteLibraryComponent.h"

USpriteLibraryComponent::USpriteLibraryComponent()
{
    bCanEverTick = false;
}

void USpriteLibraryComponent::SetLibrary(std::shared_ptr<const SpriteLibrary> _Library)
{
    __Library = std::move(_Library);
    __Overrides.clear();
    ++__Revision;
}

bool USpriteLibraryComponent::SetCategoryOverride(const std::string& _Category, std::shared_ptr<const SpriteLibrary> _Library)
{
    if (_Category.empty()) 
        return false;
    if (_Library) 
        __Overrides[_Category] = std::move(_Library);
    else 
        __Overrides.erase(_Category);
    
    ++__Revision;
    
    return true;
}

void USpriteLibraryComponent::ClearOverrides()
{
    __Overrides.clear();
    ++__Revision;
}

std::shared_ptr<const Sprite> USpriteLibraryComponent::Resolve(const std::string& _Category, const std::string& _Label) const
{
    if (!IsEnabled()) 
        return nullptr;
    
    const auto Override = __Overrides.find(_Category);
    
    // A missing label in an explicit override stays missing; never show an old outfit.
    if (Override != __Overrides.end()) 
        return Override->second->Find(_Category, _Label);
    
    return __Library ? __Library->Find(_Category, _Label) : nullptr;
}
