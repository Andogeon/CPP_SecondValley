#include "pch.h"
#include "AnimatorComponent.h"
#include "PlayCloneContext.h"
#include "Actor.h"
#include "SpriteRendererComponent.h"
#include "SpriteResolverComponent.h"
#include <algorithm>
#include <cmath>
#include <utility>

UAnimatorComponent::UAnimatorComponent()
{
    bCanEverTick = true;
}

UAnimatorComponent::UAnimatorComponent(const UAnimatorComponent& _Other)
    : UActorComponent(_Other)
    , __Clips(_Other.__Clips)
    , __Playing(_Other.__Playing)
    , __PlayingName(_Other.__PlayingName)
    , __Time(_Other.__Time)
    , __PlaybackSpeed(_Other.__PlaybackSpeed)
    , __FrameIndex(_Other.__FrameIndex)
    , __Repeat(_Other.__Repeat)
    , __Paused(_Other.__Paused)
    , __Finished(_Other.__Finished)
{
}

void UAnimatorComponent::RemapDuplicateReferences(const UActorComponent& _Source)
{
    __Renderer = nullptr;
    __Resolvers.clear();
    const auto* Source = dynamic_cast<const UAnimatorComponent*>(&_Source);
    AActor* Actor = GetActor();
    if (Source == nullptr || Actor == nullptr || Source->GetActor() == nullptr) return;
    __Renderer = Actor->GetDuplicatedComponent(*Source->GetActor(), Source->__Renderer);
    for (const auto* SourceResolver : Source->__Resolvers)
    {
        if (auto* Resolver = Actor->GetDuplicatedComponent(*Source->GetActor(), SourceResolver))
            __Resolvers.push_back(Resolver);
    }
}

bool UAnimatorComponent::AddClip(const std::string& _Name, std::shared_ptr<const AnimationClip> _Clip)
{
    if (_Name.empty() || !_Clip || __Clips.contains(_Name)) return false;
    __Clips.emplace(_Name, std::move(_Clip));
    return true;
}

std::shared_ptr<const AnimationClip> UAnimatorComponent::FindClip(const std::string& _Name) const
{
    const auto Found = __Clips.find(_Name);
    return Found == __Clips.end() ? nullptr : Found->second;
}

bool UAnimatorComponent::Play(const std::string& _Name, bool _Repeat, bool _Restart)
{
    auto Clip = FindClip(_Name);
    if (!Clip) return false;
    if (Clip != __Playing || _Name != __PlayingName || _Restart)
    {
        __Time = 0.0;
        __FrameIndex = 0;
        __Finished = false;
    }
    else if (_Repeat && __Finished)
    {
        __Time = 0.0;
        __FrameIndex = 0;
        __Finished = false;
    }
    __Playing = std::move(Clip);
    __PlayingName = _Name;
    __Repeat = _Repeat;
    __Paused = false;
    Evaluate();
    return true;
}

void UAnimatorComponent::Stop()
{
    __Playing.reset();
    __PlayingName.clear();
    __Time = 0.0;
    __FrameIndex = 0;
    __Finished = false;
    __Paused = false;
    ClearOutput();
}

bool UAnimatorComponent::RemoveClip(const std::string& _Name)
{
    const auto Found = __Clips.find(_Name);
    if (Found == __Clips.end()) return false;
    if (__PlayingName == _Name)
    {
        __Playing.reset();
        __PlayingName.clear();
        __Time = 0.0;
        __FrameIndex = 0;
        __Finished = false;
        ClearOutput();
    }
    __Clips.erase(Found);
    return true;
}

void UAnimatorComponent::ClearClips()
{
    __Playing.reset();
    __PlayingName.clear();
    __Clips.clear();
    __Time = 0.0;
    __FrameIndex = 0;
    __Finished = false;
    __Paused = false;
    ClearOutput();
}

void UAnimatorComponent::SetRenderer(USpriteRendererComponent* _Renderer)
{
    __Renderer = _Renderer;
    Evaluate();
}

bool UAnimatorComponent::AddResolver(USpriteResolverComponent* _Resolver)
{
    if (!_Resolver || std::find(__Resolvers.begin(), __Resolvers.end(), _Resolver) != __Resolvers.end()) return false;
    __Resolvers.push_back(_Resolver);
    Evaluate();
    return true;
}

void UAnimatorComponent::RemoveResolver(USpriteResolverComponent* _Resolver)
{
    std::erase(__Resolvers, _Resolver);
}

void UAnimatorComponent::TickComponent(float _DeltaTime)
{
    if (!IsEnabled() || !__Playing) return;
    if (!__Paused && !__Finished && __PlaybackSpeed > 0.0 && std::isfinite(_DeltaTime) && _DeltaTime > 0.0f)
    {
        const double Duration = __Playing->GetDuration();
        const double Remaining = Duration - __Time;
        const double StepTime = static_cast<double>(_DeltaTime) * __PlaybackSpeed;
        if (__Repeat)
        {
            const double Step = std::fmod(StepTime, Duration);
            __Time = Step >= Remaining ? Step - Remaining : __Time + Step;
            if (__Time >= Duration) __Time = 0.0;
        }
        else if (StepTime >= Remaining)
        {
            __Time = Duration;
            __Finished = true;
        }
        else __Time += StepTime;
    }
    // A wardrobe override is visible even while playback is paused or finished.
    Evaluate();
}

void UAnimatorComponent::Seek(double _Time)
{
    if (!__Playing || !std::isfinite(_Time)) return;
    const double Duration = __Playing->GetDuration();
    __Time = std::clamp(_Time, 0.0, Duration);
    __Finished = !__Repeat && __Time >= Duration;
    Evaluate();
}

bool UAnimatorComponent::SetPlaybackSpeed(double _Speed)
{
    if (!std::isfinite(_Speed) || _Speed < 0.0 || _Speed > 16.0) return false;
    __PlaybackSpeed = _Speed;
    return true;
}

void UAnimatorComponent::SetRepeat(bool _Repeat)
{
    __Repeat = _Repeat;
    __Finished = __Playing && !__Repeat && __Time >= __Playing->GetDuration();
}

void UAnimatorComponent::Evaluate()
{
    if (!__Playing) return;
    __FrameIndex = __Playing->SampleFrameIndex(__Time);
    const auto& Key = __Playing->GetFrames()[__FrameIndex];
    if (__Renderer) __Renderer->SetSprite(Key.__Sprite);
    for (auto* Resolver : __Resolvers)
        if (Resolver && Resolver->IsEnabled()) Resolver->SetLabel(Key.__Label);
}

void UAnimatorComponent::ClearOutput()
{
    if (__Renderer) __Renderer->SetSprite(nullptr);
    for (auto* Resolver : __Resolvers)
        if (Resolver) Resolver->SetLabel({});
}

std::unique_ptr<UActorComponent> UAnimatorComponent::CreatePlayInstance() const
{
    return std::make_unique<UAnimatorComponent>();
}

void UAnimatorComponent::CopyPlayStateTo(UActorComponent& _Target, FPlayCloneContext& _Context) const
{
    UActorComponent::CopyPlayStateTo(_Target, _Context);
    auto& Target = dynamic_cast<UAnimatorComponent&>(_Target);
    Target.__Clips = __Clips;
    Target.__Playing = __Playing;
    Target.__PlayingName = __PlayingName;
    Target.__Time = __Time;
    Target.__PlaybackSpeed = __PlaybackSpeed;
    Target.__FrameIndex = __FrameIndex;
    Target.__Repeat = __Repeat;
    Target.__Paused = __Paused;
    Target.__Finished = __Finished;
    Target.__Renderer = _Context.Remap(__Renderer);
    Target.__Resolvers.clear();
    Target.__Resolvers.reserve(__Resolvers.size());
    for (auto* Resolver : __Resolvers) Target.__Resolvers.push_back(_Context.Remap(Resolver));
}
