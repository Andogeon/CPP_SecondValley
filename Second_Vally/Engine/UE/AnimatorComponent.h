#pragma once

#include "ActorComponent.h"
#include "AnimationClip.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class USpriteRendererComponent;
class USpriteResolverComponent;

class ENGINE_API UAnimatorComponent final : public UActorComponent
{
public:
    UAnimatorComponent();
    ~UAnimatorComponent() override = default;
    UAnimatorComponent(const UAnimatorComponent&) = delete;
    UAnimatorComponent& operator=(const UAnimatorComponent&) = delete;
    UAnimatorComponent(UAnimatorComponent&&) = delete;
    UAnimatorComponent& operator=(UAnimatorComponent&&) = delete;

    bool AddClip(const std::string& _Name, std::shared_ptr<const AnimationClip> _Clip);
    bool RemoveClip(const std::string& _Name);
    void ClearClips();
    std::shared_ptr<const AnimationClip> FindClip(const std::string& _Name) const;
    std::shared_ptr<const AnimationClip> GetPlayingClip() const { return __Playing; }
    bool Play(const std::string& _Name, bool _Repeat = true, bool _Restart = false);
    const std::string& GetPlayingName() const { return __PlayingName; }
    bool IsFinished() const { return __Finished; }
    size_t GetFrameIndex() const { return __FrameIndex; }
    double GetTime() const { return __Time; }
    void SetPaused(bool _Paused) { __Paused = _Paused; }
    bool IsPaused() const { return __Paused; }

    bool IsRepeating() const { return __Repeat; }
    void SetRepeat(bool _Repeat);
    bool SetPlaybackSpeed(double _Speed);
    double GetPlaybackSpeed() const { return __PlaybackSpeed; }
    // Sample a clamped time without restarting the Clip or changing its pause state.
    void Seek(double _Time);

    void SetRenderer(USpriteRendererComponent* _Renderer);
    bool AddResolver(USpriteResolverComponent* _Resolver);
    void RemoveResolver(USpriteResolverComponent* _Resolver);
    void TickComponent(float _DeltaTime) override;

private:
    void Evaluate();
    void ClearOutput();
    std::map<std::string, std::shared_ptr<const AnimationClip>> __Clips;
    std::shared_ptr<const AnimationClip> __Playing;
    std::string __PlayingName;
    double __Time = 0.0;
    double __PlaybackSpeed = 1.0;
    size_t __FrameIndex = 0;
    bool __Repeat = true;
    bool __Paused = false;
    bool __Finished = false;
    // Non-owning bindings. Actor owns all bound components for its whole lifetime.
    USpriteRendererComponent* __Renderer = nullptr;
    std::vector<USpriteResolverComponent*> __Resolvers;
};
