#include "pch.h"
#include "Animator.h"
#include "Animation.h"


CAnimator::CAnimator() = default;
CAnimator::~CAnimator() = default;

void CAnimator::CreateAnimation(const wstring& _Name, Texture* _Texture, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count)
{
    if (_Name.empty() || FindAnimation(_Name)) return;
    auto animation = std::make_unique<CAnimation>();
    animation->SetName(_Name);
    animation->m_pAnimator = this;
    animation->Create(_Texture, _LT, _CropSize, _Interval, _Duration, _Count);
    if (animation->GetMaxFrame() == 0) return;
    m_mapAnimation.emplace(_Name, std::move(animation));
}

void CAnimator::AddAnimation(const wstring& _Name, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count)
{
    if (auto* animation = FindAnimation(_Name)) animation->Add(_LT, _CropSize, _Interval, _Duration, _Count);
}

void CAnimator::DeleteAnimation(const wstring& _Name)
{
    auto found = m_mapAnimation.find(_Name);
    if (found == m_mapAnimation.end()) return;
    if (m_pPlayingAnim == found->second.get()) m_pPlayingAnim = nullptr;
    m_mapAnimation.erase(found);
}

CAnimation* CAnimator::FindAnimation(const wstring& _Name)
{
    auto found = m_mapAnimation.find(_Name);
    return found == m_mapAnimation.end() ? nullptr : found->second.get();
}

void CAnimator::PlayAnimation(const wstring& _Name, bool _Repeat)
{
    CAnimation* animation = FindAnimation(_Name);
    if (!animation) return;
    if (m_pPlayingAnim != animation || animation->IsFinish()) animation->SetFrame(0);
    m_pPlayingAnim = animation;
    m_bRepeat = _Repeat;
}

void CAnimator::ClearAnimation()
{
    m_pPlayingAnim = nullptr;
    m_mapAnimation.clear();
}

void CAnimator::Tick(float _DeltaTime)
{
    if (m_pPlayingAnim) m_pPlayingAnim->update(m_bRepeat);
}
void CAnimator::Render()
{
    HDC DC = GetRenderTarget();
    if (m_pPlayingAnim) m_pPlayingAnim->render(DC);
}
//
//void CAnimator::Component_update()
//{
//    if (m_pPlayingAnim) m_pPlayingAnim->update(m_bRepeat);
//}

//void CAnimator::Component_render(HDC _DC)
//{
//    if (m_pPlayingAnim) m_pPlayingAnim->render(_DC);
//}
