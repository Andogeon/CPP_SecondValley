#include "pch.h"
#include "Sprite.h"
#include "Texture.h"
#include <utility>

Sprite::Sprite(std::shared_ptr<Texture> _Texture, const FAnimationFrame& _Frame, bool _FlipX)
    : __Texture(std::move(_Texture)), __Frame(_Frame), __FlipX(_FlipX)
{
}

std::shared_ptr<const Sprite> Sprite::Create(std::shared_ptr<Texture> _Texture, const FAnimationFrame& _Frame, bool _FlipX)
{
    if (!_Texture || !_Frame.IsValid(_Texture->GetWidth(), _Texture->GetHeight())) 
        return nullptr;
    
    return std::shared_ptr<const Sprite>(new Sprite(std::move(_Texture), _Frame, _FlipX));
}
