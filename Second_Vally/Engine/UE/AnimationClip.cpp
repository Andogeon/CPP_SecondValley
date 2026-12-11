#include "pch.h"
#include "AnimationClip.h"
#include "Sprite.h"
#include <algorithm>
#include <cmath>
#include <utility>

AnimationClip::AnimationClip(std::vector<FAnimationKeyframe> _Frames, std::vector<double> _EndTimes)
    : __Frames(std::move(_Frames)), __EndTimes(std::move(_EndTimes)), __Duration(__EndTimes.back())
{
}

std::shared_ptr<const AnimationClip> AnimationClip::Create(const std::vector<FAnimationKeyframe>& _Frames)
{
    if (_Frames.empty()) 
        return nullptr;
    
    std::vector<double> EndTimes;
    EndTimes.reserve(_Frames.size());
    
    double Total = 0.0;
    
    for (const auto& Frame : _Frames)
    {
        // Exactly one target type avoids conflicting Sprite/Label writes in one key.
        if (!std::isfinite(Frame.__Duration) || Frame.__Duration < 0.000001 || static_cast<bool>(Frame.__Sprite) == !Frame.__Label.empty()) 
            return nullptr;
        
        const double Next = Total + Frame.__Duration;
        
        if (!std::isfinite(Next) || Next <= Total) 
            return nullptr;
        
        Total = Next;
        
        EndTimes.push_back(Total);
    }
    
    return std::shared_ptr<const AnimationClip>(new AnimationClip(_Frames, std::move(EndTimes)));
}

std::shared_ptr<const AnimationClip> AnimationClip::FromFrames(std::shared_ptr<Texture> _Texture,
    const std::vector<FAnimationFrame>& _Frames)
{
    if (!_Texture || _Frames.empty()) 
        return nullptr;
    
    std::vector<FAnimationKeyframe> Frames;
    Frames.reserve(_Frames.size());
    
    for (const auto& Frame : _Frames)
    {
        auto Image = Sprite::Create(_Texture, Frame);
        
        if (!Image) 
            return nullptr;
        
        Frames.push_back({ Frame.__Duration, std::move(Image), {} });
    }
    
    return Create(Frames);
}

size_t AnimationClip::SampleFrameIndex(double _Time) const
{
    if (!std::isfinite(_Time) || _Time <= 0.0) 
        return 0;
    
    if (_Time >= __Duration) 
        return __Frames.size() - 1;
    
    return static_cast<size_t>(std::upper_bound(__EndTimes.begin(), __EndTimes.end(), _Time) - __EndTimes.begin());
}
