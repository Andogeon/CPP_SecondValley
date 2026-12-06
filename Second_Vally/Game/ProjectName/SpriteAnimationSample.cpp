#include "pch.h"
#include "SpriteAnimationSample.h"
#include "UE/AnimatorComponent.h"
#include "UE/AnimationClip.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/ResourceEngineSystem.h"
#include "UE/Texture.h"
#include <cmath>
#include <array>

ASpriteAnimationSample::ASpriteAnimationSample()
{
    __Renderer = CreateDefaultSubobject<USpriteRendererComponent>();
    __Animator = CreateDefaultSubobject<UAnimatorComponent>();
    __Animator->SetRenderer(__Renderer);
}

namespace
{
std::shared_ptr<const AnimationClip> MakeSampleClip(const std::shared_ptr<Texture>& _Texture,
    int _CellWidth, int _CellHeight, const std::vector<int>& _Frames, double _Duration)
{
    if (!_Texture || _CellWidth <= 0 || _CellHeight <= 0 || _Frames.empty() ||
        !std::isfinite(_Duration) || _Duration <= 0.0) return nullptr;
    const unsigned int Columns = _Texture->GetWidth() / _CellWidth;
    const unsigned int Rows = _Texture->GetHeight() / _CellHeight;
    if (!Columns || !Rows) return nullptr;
    std::vector<FAnimationFrame> Frames;
    for (int Index : _Frames)
    {
        if (Index < 0 || static_cast<unsigned int>(Index) >= Columns * Rows) return nullptr;
        const LONG X = static_cast<LONG>(Index % Columns) * _CellWidth;
        const LONG Y = static_cast<LONG>(Index / Columns) * _CellHeight;
        FAnimationFrame Frame;
        Frame.__Source = { X, Y, X + _CellWidth, Y + _CellHeight };
        Frame.__OriginalSize = { static_cast<double>(_CellWidth), static_cast<double>(_CellHeight) };
        Frame.__Pivot = { 0.5, 1.0 };
        Frame.__Duration = _Duration;
        Frames.push_back(Frame);
    }
    return AnimationClip::FromFrames(_Texture, Frames);
}
}

bool ASpriteAnimationSample::Configure(const FString& _TextureKey, int _CellWidth, int _CellHeight,
    const std::vector<int>& _Frames, double _Duration, double _Scale, const std::wstring& _Label)
{
    auto Texture = ResourceEngineSystem::GetInstance()->LoadTexture(_TextureKey);
    auto Clip = MakeSampleClip(Texture, _CellWidth, _CellHeight, _Frames, _Duration);
    if (!Clip || !__Renderer->SetPixelScale(_Scale)) return false;
    __Animator->ClearClips();
    if (!__Animator->AddClip("sample", Clip) || !__Animator->Play("sample")) return false;
    __Label = _Label;
    __WanderEnabled = false;
    return true;
}

bool ASpriteAnimationSample::ConfigureWander(const FString& _TextureKey, int _CellWidth, int _CellHeight,
    const FSampleWanderAnimation& _Animation, double _Scale,
    const std::wstring& _Label, const std::wstring& _IdleLabel)
{
    auto Texture = ResourceEngineSystem::GetInstance()->LoadTexture(_TextureKey);
    const auto MakeDirections = [&](const std::array<std::vector<int>, 4>& _Frames, double _Duration)
    {
        std::array<std::shared_ptr<const AnimationClip>, 4> Clips;
        for (size_t Index = 0; Index < Clips.size(); ++Index)
        {
            // Music and Bat art is direction-independent; reuse one resource for equal frame sequences.
            for (size_t Previous = 0; Previous < Index; ++Previous)
                if (_Frames[Index] == _Frames[Previous]) { Clips[Index] = Clips[Previous]; break; }
            if (!Clips[Index]) Clips[Index] = MakeSampleClip(Texture, _CellWidth, _CellHeight, _Frames[Index], _Duration);
        }
        return Clips;
    };
    const auto IdleClips = MakeDirections(_Animation.IdleFrames, _Animation.IdleFrameSeconds);
    const auto WalkClips = MakeDirections(_Animation.WalkFrames, _Animation.WalkFrameSeconds);
    for (size_t Index = 0; Index < IdleClips.size(); ++Index)
        if (!IdleClips[Index] || !WalkClips[Index]) return false;
    if (!__Renderer->SetPixelScale(_Scale)) return false;
    __Animator->ClearClips();
    for (size_t Index = 0; Index < IdleClips.size(); ++Index)
    {
        if (!__Animator->AddClip(std::string("idle.") + FAnimationWanderPreview::Names[Index], IdleClips[Index]) ||
            !__Animator->AddClip(std::string("walk.") + FAnimationWanderPreview::Names[Index], WalkClips[Index])) return false;
    }
    if (!__Animator->Play("idle.down")) return false;
    __Label = _Label;
    __IdleLabel = _IdleLabel;
    __WanderOrigin = GetTransform()->GetPosition2D();
    __Wander.Reset(std::random_device{}());
    __WanderEnabled = true;
    return true;
}

void ASpriteAnimationSample::Tick(float _DeltaTime)
{
    if (!__WanderEnabled || !__Wander.Advance(_DeltaTime, __Animator->IsEnabled() && !__Animator->IsPaused())) return;
    GetTransform()->SetPosition2D({ __WanderOrigin.X + __Wander.GetOffsetX(), __WanderOrigin.Y + __Wander.GetOffsetY() });
    const char* Prefix = __Wander.IsWalking() ? "walk." : "idle.";
    // Play keeps the current time for the same name and restarts when the action/direction changes.
    __Animator->Play(std::string(Prefix) + __Wander.GetDirectionName());
}

void ASpriteAnimationSample::Render()
{
    const auto Point = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D());
    HDC DC = GetRenderTarget();
    if (!DC) return;
    const int Saved = SaveDC(DC);
    SetBkMode(DC, TRANSPARENT);
    SetTextColor(DC, RGB(220, 228, 240));
    RECT Area{ static_cast<LONG>(Point.X) - 140, static_cast<LONG>(Point.Y) + 12,
        static_cast<LONG>(Point.X) + 140, static_cast<LONG>(Point.Y) + 62 };
    std::wstring Label = __Label;
    if (__WanderEnabled)
    {
        const std::string& PlayingName = __Animator->GetPlayingName();
        Label += TEXT(" / ");
        Label += PlayingName.starts_with("walk.") ? TEXT("이동") : __IdleLabel;
        static const wchar_t* Directions[] = { TEXT("아래"), TEXT("오른쪽"), TEXT("위"), TEXT("왼쪽") };
        for (size_t Index = 0; Index < FAnimationWanderPreview::Names.size(); ++Index)
        {
            // Music/idle art does not imply a visible four-direction pose.
            if (PlayingName != std::string("walk.") + FAnimationWanderPreview::Names[Index]) continue;
            Label += TEXT(" / ");
            Label += Directions[Index];
            break;
        }
    }
    DrawTextW(DC, Label.c_str(), -1, &Area, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
    if (Saved) RestoreDC(DC, Saved);
}
