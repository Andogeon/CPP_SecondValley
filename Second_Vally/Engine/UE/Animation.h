#pragma once
#include "pch.h"

struct __tagAnimFrame
{
    FVector2D vLT;
    FVector2D vCropSize;
    FVector2D vOffset;
    float fDuration = 0.f;
};

class Texture;
class CAnimator;
class CAnimation
{
    friend class CAnimator;
    wstring m_strName;
    CAnimator* m_pAnimator = nullptr;
    Texture* m_pTex = nullptr;
    vector<__tagAnimFrame> m_vecFrame;
    UINT m_iFrame = 0;
    double m_fAccTime = 0.0;
    bool m_bFinish = false;
    void SetName(const wstring& _Name) { m_strName = _Name; }

public:
    bool IsFinish() const { return m_bFinish; }
    const wstring& GetName() const { return m_strName; }
    UINT GetFrameIndex() const { return m_iFrame; }
    void SetFrame(UINT _Frame);
    __tagAnimFrame& GetAnimFrame(int _Index) { return m_vecFrame.at(static_cast<size_t>(_Index)); }
    int GetMaxFrame() const { return static_cast<int>(m_vecFrame.size()); }
    void Create(Texture* _Texture, FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count);
    void Add(FVector2D _LT, FVector2D _CropSize, FVector2D _Interval, float _Duration, UINT _Count);
    void update(float _DeltaTime, bool _Repeat = false);
    void render(HDC _DC);
};
