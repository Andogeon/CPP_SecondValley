#pragma once

#include "Animation.h"
#include <memory>

class Texture;

class ENGINE_API Sprite final
{
public:
    static std::shared_ptr<const Sprite> Create(std::shared_ptr<Texture> _Texture, const FAnimationFrame& _Frame,
        bool _FlipX = false);
    const FAnimationFrame& GetFrame() const { return __Frame; }
    std::shared_ptr<Texture> GetTexture() const { return __Texture; }
    bool GetFlipX() const { return __FlipX; }
    void SetFlipX(bool _Flip) { __FlipX = _Flip; }

private:
    Sprite(std::shared_ptr<Texture> _Texture, const FAnimationFrame& _Frame, bool _FlipX);
    std::shared_ptr<Texture> __Texture;
    FAnimationFrame __Frame;
    bool __FlipX = false;
};
