#include "pch.h"
#include "CustomizableFarmer.h"
#include "FarmerAppearance.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteLibraryComponent.h"
#include "UE/SpriteResolverComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/InputEngineSystem.h"
#include "UE/LevelEngineSystem.h"
#include "UE/LaunchEngineLoop.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr const char* Categories[] = { "Body", "Pants", "Shirt", "Arms", "Hair", "Hat" };
    bool Held(EKey _Key)
    {
        auto* Input = InputEngineSystem::GetInstance();
        return Input->IsKeyPressed(_Key) || Input->IsKeyRepeat(_Key);
    }
}

ACustomizableFarmer::ACustomizableFarmer()
{
    GetTransform()->SetScale2D({ 64.0, 128.0 });
    __Animator = CreateDefaultSubobject<UAnimatorComponent>();
    __Library = CreateDefaultSubobject<USpriteLibraryComponent>();
    for (size_t Index = 0; Index < __Renderers.size(); ++Index)
    {
        __Renderers[Index] = CreateDefaultSubobject<USpriteRendererComponent>();
        __Renderers[Index]->SetPixelScale(4.0);
        __Renderers[Index]->SetSortingOrder(static_cast<int>(Index * 10));
        __Resolvers[Index] = CreateDefaultSubobject<USpriteResolverComponent>();
        __Resolvers[Index]->SetLibrary(__Library);
        __Resolvers[Index]->SetRenderer(__Renderers[Index]);
        __Resolvers[Index]->SetCategoryAndLabel(Categories[Index], "down.0");
        __Animator->AddResolver(__Resolvers[Index]);
    }
}

bool ACustomizableFarmer::Configure(bool _Controlled)
{
    __Assets = FarmerAppearance::Load();
    if (!__Assets) return false;
    __Controlled = _Controlled;
    __PreviewCycle.Reset();
    __Direction = "down";
    __Library->SetLibrary(__Assets->__Body);
    __Animator->ClearClips();
    for (const auto& [Name, Clip] : __Assets->__Clips)
        if (!__Animator->AddClip(Name, Clip)) return false;
    if (!SetAppearance(0, 0, 0, 0, 0)) return false;
    SetColorVariant(0);
    return __Animator->Play(_Controlled ? "idle.down" : "walk.down");
}

bool ACustomizableFarmer::SetAppearance(size_t _Shirt, size_t _Pants, size_t _Hair, size_t _Hat, size_t _Skin)
{
    if (!__Assets || _Shirt >= __Assets->__Shirts.size() || _Pants >= __Assets->__Pants.size() ||
        _Hair >= __Assets->__Hair.size() || _Hat >= __Assets->__Hats.size() || _Skin >= __Assets->__SkinPalettes.size()) return false;
    __Library->SetCategoryOverride("Body", __Assets->__Body);
    __Library->SetCategoryOverride("Arms", __Assets->__Body);
    __Library->SetCategoryOverride("Shirt", __Assets->__Shirts[_Shirt]);
    __Library->SetCategoryOverride("Pants", __Assets->__Pants[_Pants]);
    __Library->SetCategoryOverride("Hair", __Assets->__Hair[_Hair]);
    __Library->SetCategoryOverride("Hat", __Assets->__Hats[_Hat]);
    // 원본 피부 세 색을 선택한 팔레트로 치환. 공유 Texture/Sprite는 변경하지 않음.
    __Renderers[0]->SetColorRemap(__Assets->__SkinPalettes[_Skin]);
    __Renderers[3]->SetColorRemap(__Assets->__SkinPalettes[_Skin]);
    __Appearance = { _Shirt, _Pants, _Hair, _Hat, _Skin };
    // 현재 Label을 다시 해석하므로 옷 교체가 재생 시간을 초기화하지 않음.
    for (auto* Resolver : __Resolvers) Resolver->ResolveSpriteToRenderer();
    return true;
}

void ACustomizableFarmer::SetColorVariant(size_t _Variant)
{
    static const COLORREF Hair[] = { RGB(170, 100, 50), RGB(235, 190, 90), RGB(105, 65, 150), RGB(45, 45, 55) };
    static const COLORREF Pants[] = { RGB(90, 130, 205), RGB(100, 160, 100), RGB(170, 90, 120), RGB(90, 95, 110) };
    __ColorVariant = _Variant % 4;
    __Renderers[1]->SetTint(Pants[__ColorVariant]);
    __Renderers[4]->SetTint(Hair[__ColorVariant]);
}

void ACustomizableFarmer::Tick(float _DeltaTime)
{
    if (!__Assets || !std::isfinite(_DeltaTime) || _DeltaTime < 0.0f) return;
    if (!__Controlled)
    {
        if (__Animator->IsEnabled() && !__Animator->IsPaused() && __PreviewCycle.Advance(_DeltaTime))
        {
            __Direction = __PreviewCycle.GetName();
            __Animator->Play("walk." + __Direction);
        }
        return;
    }
    if (GetForegroundWindow() != FEngineLoop::GetInstance()->GetHandle())
    {
        __Animator->Play("idle." + __Direction);
        return;
    }
    auto* Input = InputEngineSystem::GetInstance();
    if (Input->IsKeyPressed(EKey::F8))
    {
        LevelEngineSystem::GetInstance()->OpenLevel(TEXT("AnimationLevel"));
        return;
    }
    auto Appearance = __Appearance;
    if (Input->IsKeyPressed(EKey::Num1)) Appearance[0] = (Appearance[0] + 1) % __Assets->__Shirts.size();
    if (Input->IsKeyPressed(EKey::Num2)) Appearance[1] = (Appearance[1] + 1) % __Assets->__Pants.size();
    if (Input->IsKeyPressed(EKey::Num3)) Appearance[2] = (Appearance[2] + 1) % __Assets->__Hair.size();
    if (Input->IsKeyPressed(EKey::Num4)) Appearance[3] = (Appearance[3] + 1) % __Assets->__Hats.size();
    if (Input->IsKeyPressed(EKey::Num5)) Appearance[4] = (Appearance[4] + 1) % __Assets->__SkinPalettes.size();
    if (Input->IsKeyPressed(EKey::Num6)) SetColorVariant(__ColorVariant + 1);
    if (Input->IsKeyPressed(EKey::F5)) { Appearance = {}; SetColorVariant(0); }
    if (Appearance != __Appearance) SetAppearance(Appearance[0], Appearance[1], Appearance[2], Appearance[3], Appearance[4]);
    FVector2D Move{ (Held(EKey::Right) ? 1.0 : 0.0) - (Held(EKey::Left) ? 1.0 : 0.0),
        (Held(EKey::Down) ? 1.0 : 0.0) - (Held(EKey::Up) ? 1.0 : 0.0) };
    const double Length = std::sqrt(Move.X * Move.X + Move.Y * Move.Y);
    if (Length > 0.0)
    {
        if (Move.X != 0.0) __Direction = Move.X > 0.0 ? "right" : "left";
        else __Direction = Move.Y > 0.0 ? "down" : "up";
        GetTransform()->SetPosition2D(GetTransform()->GetPosition2D() + (Move * (240.0 * (std::min)(_DeltaTime, 0.1f) / Length)));
    }
    __Animator->Play(std::string(Length > 0.0 ? "walk." : "idle.") + __Direction);
}

void ACustomizableFarmer::Render()
{
    // 뒤를 볼 때 팔의 어깨 부분은 몸통 뒤에 배치. 실제 재생 Clip의 방향 사용.
    __Renderers[3]->SetSortingOrder(__Animator->GetPlayingName().ends_with(".up") ? -10 : 30);
    
    HDC DC = GetRenderTarget();
    
    if (!DC) 
        return;
    
    const int Saved = SaveDC(DC);
    
    if (!Saved) 
        return;
    SelectObject(DC, GetStockObject(DC_BRUSH));
    SelectObject(DC, GetStockObject(NULL_PEN));
    SetDCBrushColor(DC, RGB(14, 20, 24));
    
    GetRenderView().DrawWorldRectangle(DC, GetTransform()->GetPosition2D() + FVector2D(0.0, -2.0), { 45.0, 9.0 }, 0.0);
    SetBkMode(DC, TRANSPARENT);
    SetTextColor(DC, RGB(225, 235, 245));
    
    const auto Point = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D());
    
    const std::string Name = "FARMER / " + __Animator->GetPlayingName();
    
    TextOutA(DC, static_cast<int>(Point.X) - 75, static_cast<int>(Point.Y) + 15, Name.c_str(), static_cast<int>(Name.size()));
    
    if (__Controlled)
    {
        const wchar_t* Lines[] = {
            TEXT("54. Unity Animation / Farmer 커스터마이징"),
            TEXT("방향키: 이동 / 방향별 걷기"),
            TEXT("Farmer 전시: 10초마다 정면 → 오른쪽 → 뒤쪽 → 왼쪽"),
            TEXT("NPC / 동물: 연주·대기 3초 → 무작위 이동 2~4초"),
            TEXT("1: 상의 변경 (6종)"),
            TEXT("2: 바지 / 치마 변경 (3종)"),
            TEXT("3: 머리 모양 변경 (4종)"),
            TEXT("4: 모자 변경 (벗기 포함 4종)"),
            TEXT("5: 피부색 변경 (3종)"),
            TEXT("6: 머리 / 바지 색상 변경 (4조합)"),
            TEXT("Space + 우클릭: 카메라 이동"),
            TEXT("F5: 외형 기본값으로 되돌리기"),
            TEXT("F8: 기존 Link 동작 예제로 이동"),
            TEXT("걷는 도중 외형을 바꿔도 재생 시간은 유지됩니다.") };
       
        int Y = GetRenderView().PixelRect.top + 24;
        
        for (const wchar_t* Line : Lines)
        {
            TextOutW(DC, GetRenderView().PixelRect.left + 24, Y, Line, static_cast<int>(wcslen(Line)));
            Y += 25;
        }
        
        const std::wstring Status = TEXT("현재 선택: 상의 ") + std::to_wstring(__Appearance[0] + 1) +
            TEXT(" / 바지 ") + std::to_wstring(__Appearance[1] + 1) + TEXT(" / 머리 ") + std::to_wstring(__Appearance[2] + 1) +
            TEXT(" / 모자 ") + std::to_wstring(__Appearance[3]) + TEXT(" / 피부 ") + std::to_wstring(__Appearance[4] + 1);
        
        SetTextColor(DC, RGB(130, 220, 255));
        
        TextOutW(DC, GetRenderView().PixelRect.left + 24, Y + 10, Status.c_str(), static_cast<int>(Status.size()));
    }
    
    RestoreDC(DC, Saved);
}
