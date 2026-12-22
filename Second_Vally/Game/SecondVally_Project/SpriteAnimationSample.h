#pragma once
#include "UE/Actor.h"
#include "AnimationWanderPreview.h"
#include <array>
#include <string>
#include <vector>

class UAnimatorComponent;
class USpriteRendererComponent;

// Arrays use down/right/up/left order. Equal sequences share the same Clip resource.
struct FSampleWanderAnimation
{
    std::array<std::vector<int>, 4> IdleFrames;
    std::array<std::vector<int>, 4> WalkFrames;
    double IdleFrameSeconds = 0.1;
    double WalkFrameSeconds = 0.15;
};

class ASpriteAnimationSample final : public AActor
{
    friend class ULevel;
private:
    ASpriteAnimationSample();
public:
    bool Configure(const FString& _TextureKey, int _CellWidth, int _CellHeight,
        const std::vector<int>& _Frames, double _Duration, double _Scale, const std::wstring& _Label);
    bool ConfigureWander(const FString& _TextureKey, int _CellWidth, int _CellHeight,
        const FSampleWanderAnimation& _Animation, double _Scale,
        const std::wstring& _Label, const std::wstring& _IdleLabel);
    void Tick(float _DeltaTime) override;
    void Render() override;
private:
    UAnimatorComponent* __Animator = nullptr;
    USpriteRendererComponent* __Renderer = nullptr;
    std::wstring __Label;
    std::wstring __IdleLabel;
    FAnimationWanderPreview __Wander;
    FVector2D __WanderOrigin{ 0.0, 0.0 };
    bool __WanderEnabled = false;
};
