#include "pch.h"
#include "Animation.h"
#include "Animator.h"
#include "Object.h"
//#include "Camera.h"
//#include "TimeManager.h"
#include "Texture.h"
#include "CameraEngineSystem.h"
#include "Actor.h"

void CAnimation::SetFrame(UINT _Frame)
{
    if (_Frame >= m_vecFrame.size()) return;
    m_iFrame = _Frame;
    m_fAccTime = 0.0;
    m_bFinish = false;
}

void CAnimation::Create(Texture* _Texture, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count)
{
    m_pTex = _Texture;
    m_vecFrame.clear();
    m_iFrame = 0;
    m_fAccTime = 0.0;
    m_bFinish = false;
    Add(_LT, _CropSize, _Interval, _Duration, _Count);
}

void CAnimation::Add(FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count)
{
    if (!m_pTex || /*!m_pTex->GetDC() ||*/ _Count == 0 || _Count > 10000 ||
        !std::isfinite(_Duration) || _Duration <= 0.f ||
        !std::isfinite(_LT.X) || !std::isfinite(_LT.Y) ||
        !std::isfinite(_Interval.X) || !std::isfinite(_Interval.Y) ||
        !std::isfinite(_CropSize.X) || !std::isfinite(_CropSize.Y) ||
        _CropSize.X < 1.f || _CropSize.Y < 1.f) return;
    vector<__tagAnimFrame> frames;
    for (UINT index = 0; index < _Count; ++index)
    {
        __tagAnimFrame frame = {};
        frame.vLT = _LT + _Interval * static_cast<float>(index);
        frame.vCropSize = _CropSize;
        frame.fDuration = _Duration;
        if (!std::isfinite(frame.vLT.X) || !std::isfinite(frame.vLT.Y) || frame.vLT.X < 0.f || frame.vLT.Y < 0.f ||
            frame.vLT.X + _CropSize.X > m_pTex->GetWidth() || frame.vLT.Y + _CropSize.Y > m_pTex->GetHeight()) return;
        frames.push_back(frame);
    }
    m_vecFrame.insert(m_vecFrame.end(), frames.begin(), frames.end());
}

void CAnimation::update(float _DeltaTime, bool _Repeat)
{
    const double deltaTime = _DeltaTime;
    if (m_bFinish || m_vecFrame.empty() || m_iFrame >= m_vecFrame.size() ||
        !std::isfinite(deltaTime) || deltaTime <= 0.0) return;
    double cycle = 0.0;
    for (const auto& frame : m_vecFrame)
    {
        if (!std::isfinite(frame.fDuration) || frame.fDuration <= 0.f) return;
        cycle += frame.fDuration;
    }
    m_fAccTime += deltaTime;
    if (_Repeat && m_fAccTime >= cycle) m_fAccTime = std::fmod(m_fAccTime, cycle);
    while (m_fAccTime >= m_vecFrame[m_iFrame].fDuration)
    {
        m_fAccTime -= m_vecFrame[m_iFrame].fDuration;
        if (m_iFrame + 1 < m_vecFrame.size()) ++m_iFrame;
        else if (_Repeat) m_iFrame = 0;
        else
        {
            m_bFinish = true;
            m_fAccTime = 0.0;
            break;
        }
    }
}

void CAnimation::render(HDC _DC)
{
    if (!_DC || !m_pTex /*|| !m_pTex->GetDC() */|| !m_pAnimator || !m_pAnimator->GetOwner() ||
        m_vecFrame.empty() || m_iFrame >= m_vecFrame.size()) return;


    AActor* OwnerActor = dynamic_cast<AActor*>(m_pAnimator->GetOwner());
    if (!OwnerActor)
        return;

    const auto& frame = m_vecFrame[m_iFrame];

    const FVector2D position =
        CameraEngineSystem::GetInstance()->GetRenderPos(
            OwnerActor->__Pos + frame.vOffset
        );

   /* const FVector2D position =
        CameraEngineSystem::GetInstance()->GetRenderPos(m_pAnimator->GetOwner()->GetPos() + frame.vOffset);*/

   /* TransparentBlt(_DC, static_cast<int>(position.X - frame.vCropSize.X * 0.5f),
        static_cast<int>(position.Y - frame.vCropSize.Y * 0.5f),
        static_cast<int>(frame.vCropSize.X), static_cast<int>(frame.vCropSize.Y),
        m_pTex->GetDC(), static_cast<int>(frame.vLT.X), static_cast<int>(frame.vLT.Y),
        static_cast<int>(frame.vCropSize.X), static_cast<int>(frame.vCropSize.Y), RGB(255, 0, 255));*/
    RECT Destination =
    {
        static_cast<LONG>(position.X - frame.vCropSize.X * 0.5f),
        static_cast<LONG>(position.Y - frame.vCropSize.Y * 0.5f),
        static_cast<LONG>(position.X + frame.vCropSize.X * 0.5f),
        static_cast<LONG>(position.Y + frame.vCropSize.Y * 0.5f)
    };

    m_pTex->DrawTransparent(
        _DC,
        Destination,
        RGB(255, 0, 255)
    );
}
