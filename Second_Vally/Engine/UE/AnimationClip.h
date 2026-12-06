#pragma once

#include "CoreMinimal.h"
#include "Animation.h"
#include <memory>
#include <string>
#include <vector>

class Texture;
class Sprite;

struct ENGINE_API FAnimationKeyframe
{
    double __Duration = 0.1;
    std::shared_ptr<const Sprite> __Sprite;
    std::string __Label;
};

// Shared read-only timeline. A key changes a renderer Sprite OR a resolver Label.
class ENGINE_API AnimationClip final
{
public:
    static std::shared_ptr<const AnimationClip> Create(const std::vector<FAnimationKeyframe>& _Frames);
    static std::shared_ptr<const AnimationClip> FromFrames(std::shared_ptr<Texture> _Texture,
        const std::vector<FAnimationFrame>& _Frames);
    const std::vector<FAnimationKeyframe>& GetFrames() const { return __Frames; }
    size_t GetFrameCount() const { return __Frames.size(); }
    double GetDuration() const { return __Duration; }
    size_t SampleFrameIndex(double _Time) const;

private:
    AnimationClip(std::vector<FAnimationKeyframe> _Frames, std::vector<double> _EndTimes);
    std::vector<FAnimationKeyframe> __Frames;
    std::vector<double> __EndTimes;
    double __Duration = 0.0;
};
