#pragma once
#include <map>

#include "pch.h"
#include "ActorComponent.h"
#include "Renderable.h"


class Texture;
class CAnimation;
using std::map;
class CAnimator : public UActorComponent, public IRenderable
{
    map<wstring, std::unique_ptr<CAnimation>> m_mapAnimation;
    CAnimation* m_pPlayingAnim = nullptr;
    bool m_bRepeat = false;

public:
    CAnimator();
    ~CAnimator() override;
    CAnimator(const CAnimator&) = delete;
    CAnimator& operator=(const CAnimator&) = delete;
    void CreateAnimation(const wstring& _Name, Texture* _Texture, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count);
    void AddAnimation(const wstring& _Name, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count);
    void DeleteAnimation(const wstring& _Name);
    CAnimation* FindAnimation(const wstring& _Name);
    void PlayAnimation(const wstring& _Name, bool _Repeat);
    void ClearAnimation();
    CAnimation* GetPlayingAnimation() const { return m_pPlayingAnim; }
    void Tick(float _DeltaTime) override;
    virtual void Render() override;
};
