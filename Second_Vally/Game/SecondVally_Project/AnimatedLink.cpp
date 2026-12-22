#include "pch.h"
#include "AnimatedLink.h"
#include "AnimationPit.h"
#include "LinkAnimationData.h"
#include "Enemy.h"
#include "Bullet.h"
#include "UE/AnimatorComponent.h"
#include "UE/AnimationClip.h"
#include "UE/SpriteRendererComponent.h"
#include <map>
#include "UE/SpriteAtlas.h"
#include "UE/ResourceEngineSystem.h"
#include "UE/InputEngineSystem.h"
#include "UE/LaunchEngineLoop.h"
#include "UE/LevelEngineSystem.h"
#include "UE/Collider.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace
{
    bool Down(EKey _Key)
    {
        auto* Input = InputEngineSystem::GetInstance();
        return Input->IsKeyPressed(_Key) || Input->IsKeyRepeat(_Key);
    }

    bool Overlaps(const FVector2D& _A, const FVector2D& _AHalf, const FVector2D& _B, const FVector2D& _BHalf)
    {
        return std::abs(_A.X - _B.X) < _AHalf.X + _BHalf.X &&
            std::abs(_A.Y - _B.Y) < _AHalf.Y + _BHalf.Y;
    }
}

AAnimatedLink::AAnimatedLink()
{
    GetTransform()->SetScale2D({ 64.0, 96.0 });
    __Animator = CreateDefaultSubobject<UAnimatorComponent>();
    __SpriteRenderer = CreateDefaultSubobject<USpriteRendererComponent>();
    __SpriteRenderer->SetPivot({ 0.5, 1.0 });
    __Animator->SetRenderer(__SpriteRenderer);
    auto* Collider = CreateDefaultSubobject<UCollider>();
    Collider->SetOffset({ 0.0, -32.0 });
    Collider->SetScale({ 44.0, 48.0 });
    Collider->SetEnabled(false);
}

bool AAnimatedLink::Configure(bool _Trimmed, const std::string& _Direction, bool _Controlled)
{
    __Direction = _Direction;
    __Controlled = _Controlled;
    __RespawnPosition = GetTransform()->GetPosition2D();
    GetComponent<UCollider>()->SetEnabled(_Controlled);
    return SelectAtlas(_Trimmed);
}

bool AAnimatedLink::SelectAtlas(bool _Trimmed)
{
    ResetTransientState();
    __Trimmed = _Trimmed;
    __Action = EAction::Idle;
    __SwordHeldTime = 0.0f;
    __SpriteRenderer->SetPixelScale(_Trimmed ? 2.0 : 4.0);
    if (!BuildActions()) return false;
    Play(__Controlled ? "idle" : "walk");
    return true;
}

bool AAnimatedLink::BuildActions()
{
    // Clips are shared by all actors; playback time belongs only to each Animator.
    static std::map<std::string, std::weak_ptr<const AnimationClip>> Cache;
    __Animator->ClearClips();
    auto Atlas = ResourceEngineSystem::GetInstance()->LoadSpriteAtlas(
        __Trimmed ? TEXT("Animation/Link_Sprites_trim") : TEXT("Animation/Link_Sprites"));
    if (!Atlas) return false;
    auto Texture = ResourceEngineSystem::GetInstance()->LoadTexture(
        __Trimmed ? TEXT("Animation/sprites/Link_Sprites_trim") : TEXT("Animation/sprites/Link_Sprites"));
    const auto Frames = [&](const std::string& _Name)
    {
        const auto Found = Atlas->GetClips().find(_Name);
        return Found == Atlas->GetClips().end() ? std::vector<FAnimationFrame>{} : Found->second;
    };
    const auto Numbered = [&](const std::string& _Prefix, const std::string& _Suffix, int _Count)
    {
        std::vector<FAnimationFrame> Result;
        for (int Index = 1; Index <= _Count; ++Index)
        {
            auto Part = Frames(_Prefix + std::to_string(Index) + _Suffix);
            if (Part.size() != 1) return std::vector<FAnimationFrame>{};
            Result.push_back(Part.front());
        }
        return Result;
    };
    const auto Add = [&](const std::string& _Name, std::vector<FAnimationFrame> _Frames, double _Duration)
    {
        if (!LinkAnimationData::AlignFrames(_Name, __Trimmed, _Frames)) return false;
        for (auto& Frame : _Frames) Frame.__Duration = _Duration;
        const std::string CacheKey = std::string(__Trimmed ? "trim/" : "original/") + _Name;
        auto Clip = Cache[CacheKey].lock();
        if (!Clip)
        {
            Clip = AnimationClip::FromFrames(Texture, _Frames);
            if (!Clip) return false;
            Cache[CacheKey] = Clip;
        }
        return __Animator->AddClip(_Name, Clip);
    };
    for (const std::string Direction : { "up", "down", "left", "right" })
    {
        auto Walk = Frames(std::string(__Trimmed ? "move_" : "walk_") + Direction);
        if (Walk.empty()) return false;
        auto Slash = Frames(__Trimmed ? "Swordslash/" + Direction + "link_slashing_" +
            (Direction == "left" ? "let" : Direction) : "Sword_slash_" + Direction);
        if (__Trimmed && Slash.size() == 14) Slash.resize(7);
        if (!__Trimmed)
        {
            if (Direction == "right" && Slash.size() == 8) Slash.pop_back();
            if (Direction == "left")
            {
                const auto Right = Frames("Sword_slash_right");
                if (Right.size() != 8) return false;
                Slash.insert(Slash.begin(), Right.back());
            }
            std::reverse(Slash.begin(), Slash.end());
        }
        auto Roll = Frames(std::string(__Trimmed ? "roll_" : "link_roll_") + Direction);
        if (!__Trimmed) std::reverse(Roll.begin(), Roll.end());
        const auto Charge = Numbered(__Trimmed ? "linkswordcharging" + Direction + "link_sword_charging_" + Direction + "_" :
            "link sword charging/" + Direction + "/", __Trimmed ? "" : ".png", 10);
        const auto Shield = __Trimmed ? Numbered("linkwalkshieldready/" + Direction + "link_walk_shield_" + Direction + "_", "", 6) :
            Frames("walk_shield_" + Direction);
        const auto Push = __Trimmed ? Frames("pushing_" + Direction) :
            Numbered("link pushing/" + Direction + "/", ".png", Direction == "up" ? 7 : Direction == "down" ? 8 : 4);
        const auto Pull = __Trimmed ? Frames("pulling_" + Direction) : Numbered("link pulling/" + Direction + "/", ".png", 4);
        const auto Lift = __Trimmed ? Frames("lifting_" + Direction) : Numbered("link lifting/" + Direction + "/", ".png", 4);
        const auto Carry = __Trimmed ? Numbered("linkthrowing" + Direction + "link_" + (Direction == "down" ? "sword_" : "") +
            "carrying_" + Direction + "_", "", 6) : Numbered("link throwing/" + Direction + "/", ".png", Direction == "up" || Direction == "down" ? 6 : 3);
        const auto Throw = __Trimmed ? Numbered("linksmashing" + Direction + "link_smashing_" + Direction + "_", "", Direction == "down" ? 5 : 4) :
            Numbered("link smashing/" + Direction + "/", ".png", Direction == "up" || Direction == "down" ? 5 : 4);
        auto SwordWalk = Direction == "up" && !__Trimmed ? Frames("walk_sword_up") : Charge;
        if (!Add("action.walk." + Direction, Walk, 0.1) ||
            !Add("action.idle." + Direction, { Walk.front() }, 0.1) ||
            !Add("action.slash." + Direction, Slash, 0.055) ||
            !Add("action.roll." + Direction, Roll, 0.07) ||
            !Add("action.charge." + Direction, Charge, 0.08) ||
            !Add("action.shield." + Direction, Shield, 0.1) ||
            !Add("action.push." + Direction, Push, 0.1) ||
            !Add("action.pull." + Direction, Pull, 0.1) ||
            !Add("action.lift." + Direction, Lift, 0.1) ||
            !Add("action.carry." + Direction, Carry, 0.1) ||
            !Add("action.throw." + Direction, Throw, 0.08) ||
            !Add("action.jump." + Direction, Roll, 0.1) ||
            !Add("action.swordwalk." + Direction, SwordWalk, 0.1)) return false;
    }
    if (!Add("action.fall", __Trimmed ? Frames("fall") : Numbered("link falling/", ".png", 7), 0.12)) return false;
    return Add("action.spin", __Trimmed ? Frames("hurricane") : Numbered("link hurricane/", ".png", 16), 0.05);
}

std::string AAnimatedLink::ActionName(const std::string& _Action) const
{
    return _Action == "spin" || _Action == "fall" ? "action." + _Action : "action." + _Action + "." + __Direction;
}

void AAnimatedLink::Play(const std::string& _Action, bool _Repeat, bool _Restart)
{
    __Animator->Play(ActionName(_Action), _Repeat, _Restart);
}

FVector2D AAnimatedLink::Facing() const
{
    if (__Direction == "left") return { -1.0, 0.0 };
    if (__Direction == "right") return { 1.0, 0.0 };
    if (__Direction == "up") return { 0.0, -1.0 };
    return { 0.0, 1.0 };
}

FVector2D AAnimatedLink::BodyPosition() const
{
    return GetTransform()->GetPosition2D() + FVector2D(0.0, -32.0);
}

void AAnimatedLink::Face(const FVector2D& _Direction)
{
    if (_Direction.X != 0.0) __Direction = _Direction.X > 0.0 ? "right" : "left";
    else if (_Direction.Y != 0.0) __Direction = _Direction.Y > 0.0 ? "down" : "up";
}

void AAnimatedLink::Tick(float _DeltaTime)
{
    if (!__Controlled) return;
    if (GetForegroundWindow() != FEngineLoop::GetInstance()->GetHandle())
    {
        ResetTransientState();
        __Action = EAction::Idle;
        __SwordHeldTime = 0.0f;
        Play("idle");
        return;
    }
    const float Dt = std::isfinite(_DeltaTime) ? std::clamp(_DeltaTime, 0.0f, 0.1f) : 0.0f;
    if (__Action == EAction::Fall) { UpdateFall(); return; }
    if (__Action != EAction::Jump && CheckPit()) return;
    UpdateControls(Dt);
    if (__Action != EAction::Jump && __Action != EAction::Fall) CheckPit();
}

void AAnimatedLink::UpdateControls(float _DeltaTime)
{
    auto* Input = InputEngineSystem::GetInstance();
    if (Input->IsKeyPressed(EKey::F8) || Input->IsKeyPressed(EKey::F5))
    {
        ResetTransientState();
        LevelEngineSystem::GetInstance()->OpenLevel(TEXT("MainLevel"));
        if (Input->IsKeyPressed(EKey::F5)) LevelEngineSystem::GetInstance()->OpenLevel(TEXT("AnimationLevel"));
        return;
    }
    if (Input->IsKeyPressed(EKey::F6)) SelectAtlas(!__Trimmed);
    if (Input->IsKeyPressed(EKey::Tab)) __JumpEquipped = !__JumpEquipped;
    if (__Action != EAction::Lift && __Action != EAction::Carry && __Action != EAction::Throw && __Action != EAction::Jump) UpdateProjectile(_DeltaTime);
    FVector2D Movement((Down(EKey::Right) ? 1.0 : 0.0) - (Down(EKey::Left) ? 1.0 : 0.0),
        (Down(EKey::Down) ? 1.0 : 0.0) - (Down(EKey::Up) ? 1.0 : 0.0));
    const bool Moving = Movement.SizeSquared() > 0.0;
    if (Moving) Movement /= std::sqrt(Movement.SizeSquared());
    if (__Action == EAction::Jump) { UpdateJump(Movement, _DeltaTime); return; }
    if (UpdateCarry(Movement, _DeltaTime)) return;
    const bool SwordDown = Down(EKey::Z);
    if (SwordDown && (__Action == EAction::Slash || __Action == EAction::Charge)) __SwordHeldTime += _DeltaTime;
    const auto Finished = [&] { return !__Animator->GetPlayingClip() || __Animator->IsFinished(); };
    if (__Action == EAction::Roll)
    {
        const float Step = (std::min)(_DeltaTime, __RollRemaining);
        Move(__RollDirection * (440.0 * Step));
        __RollRemaining -= Step;
        if (!Finished()) return;
        __Action = EAction::Idle;
    }
    if (__Action == EAction::Slash || __Action == EAction::Spin)
    {
        if (!Finished()) return;
        if (__Action == EAction::Slash && SwordDown)
        {
            __Action = EAction::Charge;
            Play("charge", true, true);
        }
        else __Action = EAction::Idle;
    }
    if (__Action == EAction::Charge)
    {
        if (!SwordDown)
        {
            if (__SwordHeldTime >= __SwordChargeDuration)
            {
                __Action = EAction::Spin;
                Play("spin", false, true);
                return;
            }
            __Action = EAction::Idle;
        }
        else
        {
            Play(Moving ? "swordwalk" : "charge");
            if (Moving) Move(Movement * (100.0 * _DeltaTime));
            return;
        }
    }
    if (__JumpEquipped && Input->IsKeyPressed(EKey::X)) { StartJump(Movement); return; }
    if (Input->IsKeyPressed(EKey::S) && !Moving && BeginLift()) return;
    if (UpdateInteraction(Movement, _DeltaTime)) return;
    if (Input->IsKeyPressed(EKey::Z))
    {
        Face(Movement);
        __SwordHeldTime = _DeltaTime;
        __Action = EAction::Slash;
        Play("slash", false, true);
        return;
    }
    if (Input->IsKeyPressed(EKey::S) && Moving)
    {
        Face(Movement);
        __RollDirection = Moving ? Movement : Facing();
        __RollRemaining = 0.56f;
        __Action = EAction::Roll;
        Play("roll", false, true);
        return;
    }
    if (Down(EKey::X) && !__JumpEquipped)
    {
        if (__Action != EAction::Shield) Face(Movement);
        __Action = EAction::Shield;
        Play("shield");
        __Animator->SetPaused(!Moving);
        if (Moving) Move(Movement * (120.0 * _DeltaTime));
        return;
    }
    Face(Movement);
    __Action = Moving ? EAction::Walk : EAction::Idle;
    Play(Moving ? "walk" : "idle");
    if (Moving) Move(Movement * (240.0 * _DeltaTime));
}

void AAnimatedLink::UpdateProjectile(float _DeltaTime)
{
    auto* Input = InputEngineSystem::GetInstance();
    if (Input->IsKeyPressed(EKey::NumpadEnter)) { __bCharging = true; __ChargeTime = 0.0f; }
    if (!__bCharging) return;
    if (Down(EKey::NumpadEnter)) __ChargeTime = std::clamp(__ChargeTime + _DeltaTime, 0.0f, 1.9f);
    const bool Released = Input->IsKeyReleased(EKey::NumpadEnter);
    if ((__ChargeTime >= 0.5f || Released) && BeginChargingBullet(false))
    {
        const float Ratio = std::clamp((__ChargeTime - 0.5f) / 1.4f, 0.0f, 1.0f);
        ACombatCharacter::UpdateChargingBullet(Facing(), 1.0f + 29.0f * Ratio);
        GetChargingBullet()->GetTransform()->SetPosition2D(GetChargingBullet()->GetTransform()->GetPosition2D() + (FVector2D(0.0, -32.0)));
    }
    if (Released)
    {
        ReleaseChargingBullet();
        __bCharging = false;
        __ChargeTime = 0.0f;
    }
}

bool AAnimatedLink::CanMove(const FVector2D& _Position, const AEnemy* _Ignore) const
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level) return false;
    for (const auto& Actor : Level->GetActors(EActorGroup::Monster))
        if (auto* Enemy = dynamic_cast<AEnemy*>(Actor.get()); Enemy && Enemy != _Ignore && Enemy->IsEnabled() && Enemy->CanBeCarried())
            if (Overlaps(_Position + FVector2D(0.0, -32.0), { 22.0, 24.0 }, Enemy->GetTransform()->GetPosition2D(), Enemy->GetTransform()->GetScale2D() * 0.5)) return false;
    return true;
}

bool AAnimatedLink::CanMoveEnemy(const AEnemy& _Enemy, const FVector2D& _Position) const
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level) return false;
    for (const auto& Actor : Level->GetActors(EActorGroup::Monster))
        if (Actor.get() != &_Enemy && Actor->IsEnabled() &&
            (!dynamic_cast<AEnemy*>(Actor.get()) || dynamic_cast<AEnemy*>(Actor.get())->CanBeCarried()) && Overlaps(_Position, _Enemy.GetTransform()->GetScale2D() * 0.5, Actor->GetTransform()->GetPosition2D(), Actor->GetTransform()->GetScale2D() * 0.5)) return false;
    return true;
}

void AAnimatedLink::Move(const FVector2D& _Delta)
{
    const int Steps = (std::max)(1, static_cast<int>(std::ceil(std::sqrt(_Delta.SizeSquared()) / 4.0)));
    const auto Step = _Delta / static_cast<double>(Steps);
    for (int Index = 0; Index < Steps; ++Index)
    {
        if (CanMove(GetTransform()->GetPosition2D() + FVector2D(Step.X, 0.0))) GetTransform()->SetPosition2D({ GetTransform()->GetPosition2D().X + (Step.X), GetTransform()->GetPosition2D().Y });
        if (CanMove(GetTransform()->GetPosition2D() + FVector2D(0.0, Step.Y))) GetTransform()->SetPosition2D({ GetTransform()->GetPosition2D().X, GetTransform()->GetPosition2D().Y + (Step.Y) });
    }
}

AEnemy* AAnimatedLink::FindInteractionTarget() const
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level) return nullptr;
    const auto Forward = Facing();
    AEnemy* Best = nullptr;
    double BestDistance = 1.0e9;
    for (const auto& Actor : Level->GetActors(EActorGroup::Monster))
    {
        auto* Enemy = dynamic_cast<AEnemy*>(Actor.get());
        if (!Enemy || !Enemy->IsEnabled() || !Enemy->CanBeCarried()) continue;
        const auto Difference = Enemy->GetTransform()->GetPosition2D() - BodyPosition();
        const double Along = Difference.X * Forward.X + Difference.Y * Forward.Y;
        const double Across = std::abs(Difference.X * Forward.Y - Difference.Y * Forward.X);
        const double Half = std::abs(Forward.X) * (22.0 + Enemy->GetTransform()->GetScale2D().X * 0.5) + std::abs(Forward.Y) * (24.0 + Enemy->GetTransform()->GetScale2D().Y * 0.5);
        if (Along > 0.0 && Along <= Half + 22.0 && Across <= 30.0 && Difference.SizeSquared() < BestDistance)
        {
            Best = Enemy;
            BestDistance = Difference.SizeSquared();
        }
    }
    return Best;
}

bool AAnimatedLink::UpdateInteraction(const FVector2D& _Movement, float _DeltaTime)
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    const bool Grabbing = Down(EKey::S);
    const bool Walking = _Movement.SizeSquared() > 0.0 && !Down(EKey::Z) && !Down(EKey::X);
    if (!Level || (!Grabbing && !Walking)) { StopInteraction(); return false; }
    if (!Grabbing && __InteractionTarget && _Movement.X * Facing().X + _Movement.Y * Facing().Y <= 0.0)
    { StopInteraction(); return false; }
    if (__InteractionTarget)
    {
        if (!Level->ContainsActor(__InteractionTarget) || !__InteractionTarget->IsEnabled() ||
            !__InteractionTarget->CanBeCarried() ||
            __InteractionTarget->GetComponent<UCollider>()->GetID() != __InteractionColliderID ||
            (__InteractionTarget->GetTransform()->GetPosition2D() - BodyPosition()).SizeSquared() > 180.0 * 180.0)
        { StopInteraction(); return false; }
    }
    else
    {
        if (!Grabbing) Face(_Movement);
        AEnemy* Target = FindInteractionTarget();
        if (!Target) return false;
        const auto Forward = Facing();
        const auto Distance = Target->GetTransform()->GetPosition2D() - BodyPosition();
        const double Along = Distance.X * Forward.X + Distance.Y * Forward.Y;
        const double Contact = std::abs(Forward.X) * (22.0 + Target->GetTransform()->GetScale2D().X * 0.5) +
            std::abs(Forward.Y) * (24.0 + Target->GetTransform()->GetScale2D().Y * 0.5);
        if (!Grabbing && (Along > Contact + 4.0 || _Movement.X * Forward.X + _Movement.Y * Forward.Y <= 0.0)) return false;
        __InteractionTarget = Target;
        __InteractionColliderID = __InteractionTarget->GetComponent<UCollider>()->GetID();
    }
    __Action = EAction::Interact;
    const auto Direction = Facing();
    const double Amount = _Movement.X * Direction.X + _Movement.Y * Direction.Y;
    const auto Delta = Direction * (Amount * 100.0 * _DeltaTime);
    const bool Moving = std::abs(Amount) > 0.0001 && CanMove(GetTransform()->GetPosition2D() + Delta, __InteractionTarget) &&
        CanMoveEnemy(*__InteractionTarget, __InteractionTarget->GetTransform()->GetPosition2D() + Delta);
    Play(Amount < 0.0 ? "pull" : "push");
    __Animator->SetPaused(!Moving);
    if (Moving) { GetTransform()->SetPosition2D(GetTransform()->GetPosition2D() + (Delta)); __InteractionTarget->GetTransform()->SetPosition2D(__InteractionTarget->GetTransform()->GetPosition2D() + (Delta)); }
    return true;
}

void AAnimatedLink::StopInteraction()
{
    __InteractionTarget = nullptr;
    __InteractionColliderID = 0;
    if (__Action == EAction::Interact) __Action = EAction::Idle;
}

void AAnimatedLink::EndPlay()
{
    ResetTransientState();
    ACombatCharacter::EndPlay();
}

void AAnimatedLink::Render()
{
    HDC DC = GetRenderTarget();
    if (!DC) return;
    const int Saved = SaveDC(DC);
    if (!Saved) return;
    if (__Height > 0.0)
    {
        SelectObject(DC, GetStockObject(DC_BRUSH));
        SelectObject(DC, GetStockObject(NULL_PEN));
        SetDCBrushColor(DC, RGB(9, 13, 20));
        GetRenderView().DrawWorldRectangle(DC, GetTransform()->GetPosition2D(), { 40.0, 12.0 }, 0.0);
    }
    __SpriteRenderer->SetWorldOffset({ 0.0, -__Height });
    SetBkMode(DC, TRANSPARENT);
    SetTextColor(DC, RGB(225, 235, 245));
    const auto Point = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D());
    const std::string Label = std::string(__Controlled ? "PLAYER / " : "") +
        (__Trimmed ? "TRIM / " : "ORIGINAL / ") + __Animator->GetPlayingName();
    RECT TextRect{ static_cast<LONG>(Point.X) - 180, static_cast<LONG>(Point.Y) + 12,
        static_cast<LONG>(Point.X) + 180, static_cast<LONG>(Point.Y) + 36 };
    DrawTextA(DC, Label.c_str(), static_cast<int>(Label.size()), &TextRect, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);
    if (__Controlled)
    {
        const wchar_t* Controls[][2] = {
            { TEXT("방향키"), TEXT("이동 / 적을 들고 있을 때 운반") },
            { TEXT("Z"), TEXT("검 공격") },
            { TEXT("Z 유지 후 놓기"), TEXT("1초 이상 충전하면 회전 공격") },
            { TEXT("방향키 + S"), TEXT("구르기 (정면에 적이 없을 때)") },
            { TEXT("Tab"), TEXT("방패 / 점프 장비 전환") },
            { TEXT("X [방패 장비]"), TEXT("누르는 동안 방패 자세") },
            { TEXT("X [점프 장비]"), TEXT("점프 (방향키로 공중 이동)") },
            { TEXT("적 쪽 방향키"), TEXT("적에 붙어서 밀기") },
            { TEXT("S + 반대 방향키"), TEXT("앞의 적을 잡아당기기") },
            { TEXT("S [적 앞에서 정지]"), TEXT("적 들어 올리기") },
            { TEXT("S [운반 중]"), TEXT("들고 있는 적 던지기") },
            { TEXT("숫자패드 Enter"), TEXT("눌렀다 놓으면 총알 발사") },
            { TEXT("숫자패드 Enter 유지"), TEXT("총알 충전 후 놓으면 발사") },
            { TEXT("Space + 우클릭"), TEXT("클릭한 지점으로 카메라 이동") },
            { TEXT("F5"), TEXT("애니메이션 예제 초기화") },
            { TEXT("F6"), TEXT("원본 / trim 스프라이트 전환") },
            { TEXT("F8"), TEXT("다음 예제 레벨로 전환") } };
        const int X = GetRenderView().PixelRect.left + 24;
        int Y = GetRenderView().PixelRect.top + 24;
        const wchar_t* Title = TEXT("52. Animation - 조작 안내");
        TextOutW(DC, X, Y, Title, static_cast<int>(wcslen(Title)));
        Y += 28;
        for (const auto& Control : Controls)
        {
            SetTextColor(DC, RGB(130, 220, 255));
            TextOutW(DC, X, Y, Control[0], static_cast<int>(wcslen(Control[0])));
            SetTextColor(DC, RGB(225, 235, 245));
            TextOutW(DC, X + 176, Y, Control[1], static_cast<int>(wcslen(Control[1])));
            Y += 22;
        }
        Y += 8;
        const wchar_t* Equipment = __JumpEquipped ? TEXT("현재 X 장비: 점프 (Roc's Cape)") : TEXT("현재 X 장비: 방패");
        SetTextColor(DC, RGB(130, 220, 255));
        TextOutW(DC, X, Y, Equipment, static_cast<int>(wcslen(Equipment)));
        Y += 24;
        const wchar_t* PitHint = TEXT("구덩이에 몸 전체가 들어가면 추락 후 복귀합니다.");
        SetTextColor(DC, RGB(225, 235, 245));
        TextOutW(DC, X, Y, PitHint, static_cast<int>(wcslen(PitHint)));
        if (__Action == EAction::Charge)
        {
            SetTextColor(DC, __SwordHeldTime >= __SwordChargeDuration ? RGB(255, 225, 70) : RGB(170, 200, 255));
            const wchar_t* Message = __SwordHeldTime >= __SwordChargeDuration ? TEXT("SPIN READY - release Z") : TEXT("CHARGING SWORD...");
            TextOutW(DC, static_cast<int>(Point.X) - 90, static_cast<int>(Point.Y) - 150, Message, static_cast<int>(wcslen(Message)));
        }
        if (AEnemy* Target = GetCarriedEnemy() ? GetCarriedEnemy() : __InteractionTarget ? __InteractionTarget : FindInteractionTarget())
        {
            auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
            if (Level && Level->ContainsActor(Target))
            {
                const auto P = GetRenderView().WorldToClientPoint(Target->GetTransform()->GetPosition2D());
                const wchar_t* Message = GetCarriedEnemy() ? TEXT("S: THROW") : __InteractionTarget ? TEXT("S + ARROW: GRAB / PULL") : TEXT("S: LIFT / S + ARROW: GRAB");
                TextOutW(DC, static_cast<int>(P.X) - 70, static_cast<int>(P.Y) - 65, Message, static_cast<int>(wcslen(Message)));
            }
        }
    }
    RestoreDC(DC, Saved);
}

AEnemy* AAnimatedLink::GetCarriedEnemy() const
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!__CarriedEnemy || !Level || !Level->ContainsActor(__CarriedEnemy)) return nullptr;
    auto* Collider = __CarriedEnemy->GetComponent<UCollider>();
    return __CarriedEnemy->IsEnabled() && __CarriedEnemy->IsCarried() && Collider &&
        Collider->GetID() == __CarriedColliderID ? __CarriedEnemy : nullptr;
}

bool AAnimatedLink::BeginLift()
{
    AEnemy* Enemy = FindInteractionTarget();
    if (!Enemy || !Enemy->BeginCarry()) return false;
    StopInteraction();
    CancelChargingBullet();
    __CarriedEnemy = Enemy;
    __CarriedColliderID = Enemy->GetComponent<UCollider>()->GetID();
    __LiftStart = Enemy->GetTransform()->GetPosition2D();
    __ActionTime = 0.0f;
    __Action = EAction::Lift;
    Play("lift", false, true);
    return true;
}

void AAnimatedLink::ReleaseCarriedEnemy(bool _Throw)
{
    if (auto* Enemy = GetCarriedEnemy())
    {
        if (_Throw) Enemy->Throw(Facing());
        else Enemy->DropCarry();
    }
    __CarriedEnemy = nullptr;
    __CarriedColliderID = 0;
}

void AAnimatedLink::UpdateCarryPose()
{
    if (auto* Enemy = GetCarriedEnemy())
    {
        const double Alpha = __Action == EAction::Lift ? std::clamp(static_cast<double>(__ActionTime) / 0.4, 0.0, 1.0) : 1.0;
        Enemy->SetCarryPose(__LiftStart * (1.0 - Alpha) + BodyPosition() * Alpha, 64.0 * Alpha);
    }
}

bool AAnimatedLink::UpdateCarry(const FVector2D& _Movement, float _DeltaTime)
{
    if (__Action != EAction::Lift && __Action != EAction::Carry && __Action != EAction::Throw) return false;
    __ActionTime += _DeltaTime;
    const bool Finished = !__Animator->GetPlayingClip() || __Animator->IsFinished();
    if (__Action == EAction::Throw)
    {
        if (__ActionTime >= 0.16f) ReleaseCarriedEnemy(true);
        if (Finished) { __Action = EAction::Idle; Play("idle"); }
        return true;
    }
    if (!GetCarriedEnemy())
    {
        __CarriedEnemy = nullptr;
        __CarriedColliderID = 0;
        __Action = EAction::Idle;
        Play("idle");
        return true;
    }
    if (__Action == EAction::Lift)
    {
        UpdateCarryPose();
        if (Finished) { __Action = EAction::Carry; Play("carry", true, true); __Animator->SetPaused(true); }
        return true;
    }
    if (InputEngineSystem::GetInstance()->IsKeyPressed(EKey::S))
    {
        Face(_Movement);
        __Action = EAction::Throw;
        __ActionTime = 0.0f;
        Play("throw", false, true);
        return true;
    }
    Face(_Movement);
    Play("carry");
    const bool Moving = _Movement.SizeSquared() > 0.0;
    __Animator->SetPaused(!Moving);
    if (Moving) Move(_Movement * (150.0 * _DeltaTime));
    UpdateCarryPose();
    return true;
}

void AAnimatedLink::StartJump(const FVector2D& _Movement)
{
    StopInteraction();
    CancelChargingBullet();
    Face(_Movement);
    __JumpStart = GetTransform()->GetPosition2D();
    __ActionTime = 0.0f;
    __Height = 0.0;
    __Action = EAction::Jump;
    GetComponent<UCollider>()->SetEnabled(false);
    Play("jump", false, true);
}

void AAnimatedLink::UpdateJump(const FVector2D& _Movement, float _DeltaTime)
{
    const float Dt = (std::min)(_DeltaTime, (std::max)(0.0f, 0.8f - __ActionTime));
    __ActionTime += Dt;
    GetTransform()->SetPosition2D(GetTransform()->GetPosition2D() + (_Movement * (340.0 * Dt)));
    const double T = std::clamp(static_cast<double>(__ActionTime) / 0.8, 0.0, 1.0);
    __Height = 440.0 * T * (1.0 - T);
    if (__ActionTime < 0.8f) return;
    __Height = 0.0;
    __Action = EAction::Idle;
    ResolveJumpLanding();
    GetComponent<UCollider>()->SetEnabled(true);
    Play("idle");
    CheckPit();
}

void AAnimatedLink::ResolveJumpLanding()
{
    if (CanMove(GetTransform()->GetPosition2D())) return;
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level) return;
    FVector2D Direction = __JumpStart - GetTransform()->GetPosition2D();
    const double Length = std::sqrt(Direction.SizeSquared());
    Direction = Length > 0.0001 ? Direction / Length : Facing() * -1.0;
    const auto Origin = BodyPosition();
    std::vector<std::pair<double, double>> Intervals;
    for (const auto& Actor : Level->GetActors(EActorGroup::Monster))
    {
        const auto* Enemy = dynamic_cast<const AEnemy*>(Actor.get());
        if (!Enemy || !Enemy->IsEnabled() || !Enemy->CanBeCarried()) continue;
        const auto Center = Enemy->GetTransform()->GetPosition2D() - Origin;
        const auto Half = Enemy->GetTransform()->GetScale2D() * 0.5 + FVector2D(22.01, 24.01);
        double Enter = -(std::numeric_limits<double>::infinity)();
        double Exit = (std::numeric_limits<double>::infinity)();
        const auto ClipAxis = [&](double _Center, double _Half, double _Direction)
        {
            if (_Direction == 0.0) return std::abs(_Center) < _Half;
            const double A = (_Center - _Half) / _Direction;
            const double B = (_Center + _Half) / _Direction;
            Enter = (std::max)(Enter, (std::min)(A, B));
            Exit = (std::min)(Exit, (std::max)(A, B));
            return Enter < Exit;
        };
        if (ClipAxis(Center.X, Half.X, Direction.X) && ClipAxis(Center.Y, Half.Y, Direction.Y) && Exit > 0.0)
            Intervals.emplace_back(Enter, Exit);
    }
    std::sort(Intervals.begin(), Intervals.end());
    double Distance = 0.0;
    for (const auto& Interval : Intervals)
    {
        if (Interval.first >= Distance) break;
        Distance = (std::max)(Distance, Interval.second);
    }
    GetTransform()->SetPosition2D(GetTransform()->GetPosition2D() + (Direction * Distance));
}

bool AAnimatedLink::CheckPit()
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level || __Action == EAction::Fall || __Action == EAction::Jump) return false;
    for (const auto& Actor : Level->GetActors(EActorGroup::Default))
        if (auto* Pit = dynamic_cast<AAnimationPit*>(Actor.get()); Pit && Pit->ContainsBody(GetTransform()->GetPosition2D() + FVector2D(0.0, -GetTransform()->GetScale2D().Y * 0.5), GetTransform()->GetScale2D() * 0.5))
        {
            ResetTransientState();
            __Action = EAction::Fall;
            GetComponent<UCollider>()->SetEnabled(false);
            Play("fall", false, true);
            return true;
        }
    return false;
}

bool AAnimatedLink::UpdateFall()
{
    if (__Animator->GetPlayingClip() && !__Animator->IsFinished()) return true;
    GetTransform()->SetPosition2D(__RespawnPosition);
    __Action = EAction::Idle;
    GetComponent<UCollider>()->SetEnabled(__Controlled);
    Play("idle");
    return true;
}

void AAnimatedLink::ResetTransientState()
{
    ReleaseCarriedEnemy(false);
    StopInteraction();
    CancelChargingBullet();
    if (__Action == EAction::Jump) ResolveJumpLanding();
    __Height = 0.0;
    __ActionTime = 0.0f;
    __SwordHeldTime = 0.0f;
    GetComponent<UCollider>()->SetEnabled(__Controlled);
}
