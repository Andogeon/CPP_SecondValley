#include "pch.h"
#include "Enemy.h"
#include "AnimationPit.h"
#include "UE/Collider.h"
#include "Bullet.h"
#include "Player.h"
#include "ProjectName.h"

#include "UE/Level.h"
#include "UE/LevelEngineSystem.h"
#include "UE/ResourceEngineSystem.h"
#include "UE/AnimatorComponent.h"
#include "UE/AnimationFrameBuilder.h"
#include "UE/AnimationClip.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Texture.h"
#include "UE/Math/Rotator.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>

namespace
{
	std::mt19937 GEnemyRandomEngine{ std::random_device{}() };
	std::uniform_int_distribution<int> GEnemyMoveSpeed{ 70, 219 };
	std::uniform_int_distribution<int> GEnemyAcceleration{ 500, 800 };
	std::bernoulli_distribution GEnemyPattern{ 0.5 };
	std::uniform_real_distribution<double> GEnemyShortPause{ 0.08, 0.18 };
	std::uniform_real_distribution<double> GEnemyLongPause{ 0.25, 0.45 };
	std::uniform_real_distribution<float> GEnemyShotCooldown{ 0.8f, 2.2f };
	std::uniform_real_distribution<float> GEnemyMediumCharge{ 0.55f, 0.9f };
	std::uniform_real_distribution<float> GEnemyFullCharge{ 1.2f, 1.8f };
	std::bernoulli_distribution GEnemyShotChance{ 0.35 };
	std::uniform_int_distribution<int> GEnemyChargePattern{ 0, 99 };
}

AEnemy::AEnemy()
	: AEnemy(TEXT("Materials/Enemy"), { 75.0, 75.0 })
{
	CreateDefaultSubobject<UCollider>()->SetScale({ GetTransform()->GetScale2D().X * 0.5, GetTransform()->GetScale2D().Y * 0.75 });
	__MoveDistance = 50.0;
	__MoveSpeed = static_cast<double>(GEnemyMoveSpeed(GEnemyRandomEngine));
	__Acceleration = static_cast<double>(GEnemyAcceleration(GEnemyRandomEngine));
	__MoveDirection = 1.0;
	__MovementPattern = GEnemyPattern(GEnemyRandomEngine)
		? EMovementPattern::SpeedUpAndDown
		: EMovementPattern::StopAndGo;
	__CurrentSpeed = 0.0;
	__ShotCooldown = GEnemyShotCooldown(GEnemyRandomEngine);
	const int ChargeRoll = GEnemyChargePattern(GEnemyRandomEngine);
	if (ChargeRoll < 30)
	{
		__ChargePattern = EChargePattern::Instant;
		__ChargeDuration = 0.05f;
		__ChargeScale = 1.2f;
	}
	else if (ChargeRoll < 70)
	{
		__ChargePattern = EChargePattern::Medium;
		__ChargeDuration = GEnemyMediumCharge(GEnemyRandomEngine);
		__ChargeScale = 2.5f;
	}
	else
	{
		__ChargePattern = EChargePattern::Full;
		__ChargeDuration = GEnemyFullCharge(GEnemyRandomEngine);
		__ChargeScale = 5.0f;
	}
    InitializeFlightAnimation();
}

AEnemy::AEnemy(const TCHAR* _MaterialPath, const FVector2D& _Scale)
{
	SetMaterial(ResourceEngineSystem::GetInstance()->LoadMaterial(_MaterialPath));
	GetTransform()->SetScale2D(_Scale);
}

void AEnemy::InitializeFlightAnimation()
{
    // Only ordinary enemies opt in; bosses retain their own material.
    __FlightAnimator = CreateDefaultSubobject<UAnimatorComponent>();
    __FlightRenderer = CreateDefaultSubobject<USpriteRendererComponent>();
    __FlightRenderer->SetEnabled(false);
    __FlightAnimator->SetRenderer(__FlightRenderer);
    const auto FlightTexture = ResourceEngineSystem::GetInstance()->LoadTexture(
        TEXT("Animation/Strikers/F-117 Stealth F/Animation/Player"));
    constexpr LONG FrameWidth = 31, FrameHeight = 48, BankCount = 7;
    if (!FlightTexture || FlightTexture->GetWidth() != FrameWidth * BankCount ||
        FlightTexture->GetHeight() != FrameHeight) return;
    for (int Bank = 0; Bank < BankCount; ++Bank)
    {
        AnimationFrames::FStripSettings Strip;
        Strip.StartX = Bank * FrameWidth; Strip.StartY = 0;
        Strip.CellWidth = FrameWidth; Strip.CellHeight = FrameHeight;
        Strip.StepX = FrameWidth; Strip.StepY = 0;
        Strip.FrameCount = 1; Strip.FPS = 10.0;
        std::vector<FAnimationFrame> Frames;
        std::string FrameError;
        if (!AnimationFrames::BuildStrip(FlightTexture->GetWidth(), FlightTexture->GetHeight(), Strip, Frames, FrameError))
        {
            __FlightAnimator->ClearClips();
            return;
        }
        for (auto& Frame : Frames) Frame.__Pivot = { 0.5, 0.5 };
        // This sheet has one picture per bank angle, not paired exhaust frames.
        const auto Clip = AnimationClip::FromFrames(FlightTexture, Frames);
        if (!__FlightAnimator->AddClip("enemy.flight.bank." + std::to_string(Bank), Clip))
        {
            __FlightAnimator->ClearClips();
            return;
        }
    }
    __FlightRenderer->SetColorKey(RGB(248, 0, 248));
    __FlightRenderer->SetPixelScale(GetTransform()->GetScale2D().Y / FrameHeight);
    // The sheet points up; logical Enemy forward is Rotation + 90 degrees (down at zero).
    __FlightRenderer->SetRotationOffset(180.0);
    __FlightRenderer->SetEnabled(__FlightAnimator->Play("enemy.flight.bank.3"));
}

bool AEnemy::UsesFlightAnimation() const
{
    return !__InteractionEnabled && __FlightAnimator && __FlightAnimator->IsEnabled() &&
        __FlightAnimator->GetPlayingClip() && __FlightRenderer && __FlightRenderer->GetSprite();
}

void AEnemy::UpdateFlightAnimation(float _DeltaTime, double _SignedTurnDegrees)
{
    if (!UsesFlightAnimation() || !std::isfinite(_DeltaTime) || _DeltaTime <= 0.0f ||
        !std::isfinite(_SignedTurnDegrees)) return;
    const double Turn = std::abs(_SignedTurnDegrees);
    const int Strength = Turn <= 3.0 ? 0 : static_cast<int>((std::min)(3.0, std::ceil(Turn / 20.0)));
    // Negative yaw turns toward the Enemy's own left: source banks 2, 1, 0.
    // With zero Actor rotation this is screen-right, because the aircraft faces down.
    const int TargetBank = 3 + (_SignedTurnDegrees < 0.0 ? -Strength : Strength);
    if (__FlightBank == TargetBank) { __FlightBankTime = 0.0; return; }
    const int PreviousBank = __FlightBank;
    __FlightBankTime += _DeltaTime;
    constexpr double BankStepSeconds = 0.08;
    while (__FlightBankTime >= BankStepSeconds && __FlightBank != TargetBank)
    {
        __FlightBankTime -= BankStepSeconds;
        __FlightBank += TargetBank > __FlightBank ? 1 : -1;
    }
    if (__FlightBank == TargetBank) __FlightBankTime = 0.0;
    if (__FlightBank != PreviousBank)
        __FlightAnimator->Play("enemy.flight.bank." + std::to_string(__FlightBank));
}

void AEnemy::SetInteractionEnabled(bool _Enabled)
{
    __InteractionEnabled = _Enabled;
    __MovementInitialized = false;
    if (_Enabled) CancelChargingBullet();
    if (__FlightAnimator)
    {
        __FlightAnimator->SetEnabled(!_Enabled);
        __FlightBank = 3;
        __FlightBankTime = 0.0;
        if (!_Enabled && __FlightAnimator->GetPlayingClip())
            __FlightAnimator->Play("enemy.flight.bank.3", true, true);
    }
    if (__FlightRenderer) __FlightRenderer->SetEnabled(UsesFlightAnimation());
}

void AEnemy::Tick(float _DeltaTime)
{
    if (__InteractionEnabled) { UpdateTransport(_DeltaTime); return; }
	if ((__FormationPattern < 0 || __FormationEntered) && UpdateAttack(_DeltaTime))
		return;
	// 조준·충전 중이거나 방금 발사한 프레임에는 이동과 편대 경로 시간을 갱신하지 않는다.

	const FVector2D PreviousPosition = GetTransform()->GetPosition2D();
	if (__FormationPattern >= 0)
	{
		UpdateFormation(_DeltaTime);
		TurnTowards(GetTransform()->GetPosition2D() - PreviousPosition, _DeltaTime);
		return;
	}
	if (!__MovementInitialized)
	{
		__CenterPosition = GetTransform()->GetPosition2D();
		__MovementInitialized = true;
	}

	if (__PauseRemaining > 0.0)
	{
		__PauseRemaining -= _DeltaTime;
        UpdateFlightAnimation(_DeltaTime, 0.0);
		return;
	}

	const double MinX = __CenterPosition.X - __MoveDistance;
	const double MaxX = __CenterPosition.X + __MoveDistance;
	const double RemainingDistance = __MoveDirection > 0.0
		? MaxX - GetTransform()->GetPosition2D().X
		: GetTransform()->GetPosition2D().X - MinX;
	const double StoppingDistance = (__CurrentSpeed * __CurrentSpeed)
		/ (2.0 * __Acceleration);

	if (RemainingDistance <= StoppingDistance)
	{
		__CurrentSpeed -= __Acceleration * _DeltaTime;
	}
	else
		__CurrentSpeed += __Acceleration * _DeltaTime;

	__CurrentSpeed = std::clamp(__CurrentSpeed, 0.0, __MoveSpeed);

	FVector2D Position = GetTransform()->GetPosition2D();
	Position.X += __CurrentSpeed * __MoveDirection * _DeltaTime;

	if (Position.X < MinX)
	{
		Position.X = MinX;
		__CurrentSpeed = 0.0;
		__MoveDirection = 1.0;
		__PauseRemaining = __MovementPattern == EMovementPattern::SpeedUpAndDown
			? GEnemyShortPause(GEnemyRandomEngine)
			: GEnemyLongPause(GEnemyRandomEngine);
	}
	else if (Position.X > MaxX)
	{
		Position.X = MaxX;
		__CurrentSpeed = 0.0;
		__MoveDirection = -1.0;
		__PauseRemaining = __MovementPattern == EMovementPattern::SpeedUpAndDown
			? GEnemyShortPause(GEnemyRandomEngine)
			: GEnemyLongPause(GEnemyRandomEngine);
	}
	GetTransform()->SetPosition2D(Position);
	TurnTowards(GetTransform()->GetPosition2D() - PreviousPosition, _DeltaTime);
}

void AEnemy::TurnTowards(const FVector2D& _Direction, float _DeltaTime)
{
	if (!std::isfinite(_DeltaTime) || _DeltaTime <= 0.0f
		|| !std::isfinite(_Direction.X) || !std::isfinite(_Direction.Y)
		|| _Direction.SizeSquared() < 0.000001)
    {
        UpdateFlightAnimation(_DeltaTime, 0.0);
        return;
    }

	const double TargetRotation = std::atan2(_Direction.Y, _Direction.X) * 180.0 / std::numbers::pi - 90.0;
	const double Difference = std::remainder(TargetRotation - GetTransform()->GetRotationZ(), 360.0);
    UpdateFlightAnimation(_DeltaTime, Difference);
	const double Alpha = std::clamp(__MoveTurnResponse * _DeltaTime, 0.0, 1.0);
	GetTransform()->SetRotationZ(std::fmod(GetTransform()->GetRotationZ() + Difference * Alpha, 360.0));
	if (GetTransform()->GetRotationZ() < 0.0)
		GetTransform()->SetRotationZ(GetTransform()->GetRotationZ() + (360.0));
}

void AEnemy::ConfigureFormation(int _Pattern, int _Slot, const FVector2D& _Origin)
{
	__FormationPattern = _Pattern;
	__FormationSlot = _Slot;
	__FormationOrigin = _Origin;
	__FormationTime = 0.0f;
	__FormationEntered = false;
	__MoveDistance = 0.0;
	GetTransform()->SetScale2D({ 71.0, 71.0 });
	GetComponent<UCollider>()->SetScale({ GetTransform()->GetScale2D().X * 0.5, GetTransform()->GetScale2D().Y * 0.75 });
	if (_Pattern == 0)
		__FormationColor = RGB(220, 80, 55);
	else if (_Pattern == 1)
		__FormationColor = RGB(55, 150, 225);
	else
		__FormationColor = RGB(170, 75, 210);
}

void AEnemy::UpdateFormation(float _DeltaTime)
{
	FVector2D Position = GetTransform()->GetPosition2D();
	__FormationTime += _DeltaTime;
	const double Slot = static_cast<double>(__FormationSlot);
	const double Phase = __FormationTime * 1.8 + Slot * 0.42;
	if (__FormationPattern == 0)
	{
		// Sequential train entry followed by a sweeping air-show arc.
		Position.X = __FormationOrigin.X + std::sin(Phase) * 330.0;
		const double EntryY = (std::min)(450.0, static_cast<double>(__FormationTime) * 170.0);
		Position.Y = __FormationOrigin.Y + EntryY + Slot * 48.0 + std::cos(Phase * 0.5) * 90.0;
	}
	else if (__FormationPattern == 1)
	{
		// Five planes orbit the center from evenly spaced directions.
		const double OrbitPhase = Phase + Slot * (6.283185307179586 / 10.0);
		const double EntryRadius = (std::max)(260.0, 1300.0 - __FormationTime * 220.0);
		const double Radius = EntryRadius + std::sin(__FormationTime * 2.0) * 55.0;
		Position.X = __FormationOrigin.X + std::cos(OrbitPhase) * Radius;
		Position.Y = __FormationOrigin.Y + std::sin(OrbitPhase) * Radius * 0.55;
	}
	else
	{
		// V-shaped formation that banks across the screen.
		const double Side = Slot < 5.0 ? -1.0 : 1.0;
		const double Rank = static_cast<int>(Slot) % 5;
		const double EntryX = (std::min)(1380.0, static_cast<double>(__FormationTime) * 400.0);
		Position.X = __FormationOrigin.X + EntryX + std::sin(Phase * 0.7) * 220.0 + Side * Rank * 38.0;
		Position.Y = 500.0 + std::cos(Phase * 0.7) * 120.0 + Rank * 34.0;
	}

	GetTransform()->SetPosition2D(Position);
	const bool bInsideScreen =
		Position.X >= -GetTransform()->GetScale2D().X && Position.X <= 1920.0 + GetTransform()->GetScale2D().X &&
		Position.Y >= -GetTransform()->GetScale2D().Y && Position.Y <= 1080.0 + GetTransform()->GetScale2D().Y;
	if (__FormationTime >= 3.5f && bInsideScreen)
		__FormationEntered = true;
}

void AEnemy::Render()
{
	HDC _DC = GetRenderTarget();
	if (_DC == nullptr)
		return;

	const int SavedDC = SaveDC(_DC);
	if (SavedDC == 0)
		return;

	const FVector2D& Position = GetTransform()->GetPosition2D();
	const FVector2D& Scale = GetTransform()->GetScale2D();
	const double Rotation = GetTransform()->GetRotationZ();
	if (__bCharging)
	{
		const double FacingRadians = (Rotation + 90.0) * std::numbers::pi / 180.0;
		const FVector2D Direction(std::cos(FacingRadians), std::sin(FacingRadians));
		const FVector2D Start = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D() + Direction * (GetTransform()->GetScale2D().Y * 0.5));
		const FVector2D End = Start + GetRenderView().WorldToClientVector(Direction * 2500.0);
		SelectObject(_DC, GetStockObject(DC_PEN));
		SetDCPenColor(_DC, __bFireWarning ? RGB(255, 0, 0) : RGB(0, 255, 0));
		// 조준 중에는 초록색, 발사 직전 0.3초 동안은 빨간색으로 표시한다.

		MoveToEx(_DC, static_cast<int>(Start.X), static_cast<int>(Start.Y), nullptr);
		LineTo(_DC, static_cast<int>(End.X), static_cast<int>(End.Y));
	}

	SelectObject(_DC, GetStockObject(DC_BRUSH));
	SelectObject(_DC, GetStockObject(NULL_PEN));
	SetDCBrushColor(_DC, __FormationColor);
	if (IsThrown() && __TransportHeight > 0.0)
    {
        SetDCBrushColor(_DC, RGB(9, 13, 20));
        GetRenderView().DrawWorldRectangle(_DC, GetTransform()->GetPosition2D(), { 42.0, 12.0 }, 0.0);
        SetDCBrushColor(_DC, __FormationColor);
    }
    const FVector2D Offset(0.0, -__TransportHeight);
    const bool HasFlight = UsesFlightAnimation();
    if (__FlightRenderer)
    {
        __FlightRenderer->SetEnabled(HasFlight);
        if (HasFlight)
        {
            __FlightRenderer->SetPixelScale(GetTransform()->GetScale2D().Y / 48.0);
            __FlightRenderer->SetWorldOffset(Offset);
        }
    }
    // Level calls RenderComponents after this: draw the Sprite there exactly once.
    if (!HasFlight && !RenderMaterial(Offset))
        GetRenderView().DrawWorldRectangle(_DC, GetTransform()->GetPosition2D() + Offset, GetTransform()->GetScale2D(), GetTransform()->GetRotationZ());

	RestoreDC(_DC, SavedDC);
}

bool AEnemy::UpdateAttack(float _DeltaTime)
{
	if (!__bCharging)
	{
		__ShotCooldown -= _DeltaTime;
		if (__ShotCooldown > 0.0f)
			return false;

		__ShotCooldown = GEnemyShotCooldown(GEnemyRandomEngine);
		if (!GEnemyShotChance(GEnemyRandomEngine))
			return false;

		if (!BeginChargingBullet(true))
			return false;
		__bCharging = true;
		__ChargeTime = 0.0f;
		__bFireWarning = false;
		__FireWarningTime = 0.0;

		const int ChargeRoll = GEnemyChargePattern(GEnemyRandomEngine);
		if (ChargeRoll < 30)
		{
			__ChargePattern = EChargePattern::Instant;
			__ChargeDuration = 0.05f;
			__ChargeScale = 1.2f;
		}
		else if (ChargeRoll < 70)
		{
			__ChargePattern = EChargePattern::Medium;
			__ChargeDuration = GEnemyMediumCharge(GEnemyRandomEngine);
			__ChargeScale = 2.5f;
		}
		else
		{
			__ChargePattern = EChargePattern::Full;
			__ChargeDuration = GEnemyFullCharge(GEnemyRandomEngine);
			__ChargeScale = 5.0f;
		}
	}

	__ChargeTime += _DeltaTime;
	const float ChargeRatio = std::clamp(__ChargeTime / __ChargeDuration, 0.0f, 1.0f);
	const APlayer* Player = GetProjectPlayer();
	FVector2D Direction = Player != nullptr ? Player->GetTransform()->GetPosition2D() - GetTransform()->GetPosition2D() : FVector2D(0.0, 1.0);
	if (!Direction.Normalize())
		Direction = { 0.0, 1.0 };

	const double TargetRotation = std::atan2(Direction.Y, Direction.X) * 180.0 / std::numbers::pi - 90.0;
    // Match Rotator Lerp's turn direction, including its +180 choice for an exact reversal.
    UpdateFlightAnimation(_DeltaTime, FRotator::NormalizeAxis(TargetRotation - GetTransform()->GetRotationZ()));
	if (std::isfinite(_DeltaTime) && _DeltaTime > 0.0f)
	{
		const FRotator CurrentRotation(0.0, GetTransform()->GetRotationZ(), 0.0);
		const FRotator DesiredRotation(0.0, TargetRotation, 0.0);
		const double Alpha = std::clamp(__AimTurnResponse * _DeltaTime, 0.0, 1.0);
		GetTransform()->SetRotationZ(FRotator::ClampAxis(FMath::Lerp(CurrentRotation, DesiredRotation, Alpha).Yaw));
		// 조준 각도를 최단 회전 방향으로 보간한다. 0°와 360° 경계도 짧은 쪽으로 회전한다.
	}

	const double FacingRadians = (GetTransform()->GetRotationZ() + 90.0) * std::numbers::pi / 180.0;
	const FVector2D FacingDirection(std::cos(FacingRadians), std::sin(FacingRadians));
	ACombatCharacter::UpdateChargingBullet(
		FacingDirection, 1.0f + (__ChargeScale - 1.0f) * ChargeRatio);
	// 회전하는 동안 충전 중인 탄환도 기체 앞쪽을 따라간다.

	const double AimDifference = std::abs(std::remainder(TargetRotation - GetTransform()->GetRotationZ(), 360.0));
	if (__bFireWarning)
	{
		__FireWarningTime += _DeltaTime;
	}
	else if (__ChargeTime >= __ChargeDuration && AimDifference <= __AimTolerance)
	{
		__bFireWarning = true;
		__FireWarningTime = 0.0;
		// 충전과 조준을 마친 시점부터 빨간 조준선을 0.3초 표시한 뒤 발사한다.
	}

	if (__bFireWarning && __FireWarningTime >= __FireWarningDuration)
	{
		ACombatCharacter::UpdateChargingBullet(FacingDirection, __ChargeScale);
		// 발사 순간에도 보간된 기체 방향을 유지하고 조준선과 같은 방향으로 발사한다.

		ReleaseChargingBullet();
		__bCharging = false;
		__ChargeTime = 0.0f;
		__bFireWarning = false;
		__FireWarningTime = 0.0;
	}

	return true;
	// 발사한 프레임까지 정지하고, 다음 프레임부터 이동을 재개한다.
}

bool AEnemy::BeginCarry()
{
    if (!CanBeCarried() || !IsEnabled()) return false;
    auto* Collider = GetComponent<UCollider>();
    if (!Collider) return false;
    CancelChargingBullet();
    __ColliderBeforeCarry = Collider->IsEnabled();
    Collider->SetEnabled(false);
    __PickupPosition = GetTransform()->GetPosition2D();
    __LastLandingPosition = GetTransform()->GetPosition2D();
    __Transport = ETransport::Carried;
    __TransportHeight = 0.0;
    return true;
}

void AEnemy::SetCarryPose(const FVector2D& _GroundPosition, double _Height)
{
    if (!IsCarried()) return;
    GetTransform()->SetPosition2D(_GroundPosition);
    __TransportHeight = (std::max)(0.0, _Height);
}

void AEnemy::DropCarry()
{
    if (!IsCarried()) return;
    GetTransform()->SetPosition2D(__PickupPosition);
    __TransportHeight = 0.0;
    __Transport = ETransport::Ground;
    GetComponent<UCollider>()->SetEnabled(__ColliderBeforeCarry);
}

void AEnemy::Throw(const FVector2D& _Direction)
{
    if (!IsCarried()) return;
    FVector2D Direction = _Direction;
    if (!Direction.Normalize()) Direction = { 0.0, 1.0 };
    __Transport = ETransport::Thrown;
    __ThrowVelocity = Direction * 420.0;
    __VerticalVelocity = 70.0;
}

bool AEnemy::CanLandAt(const FVector2D& _Position) const
{
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (!Level) return false;
    for (const auto& Actor : Level->GetActors(EActorGroup::Monster))
    {
        if (Actor.get() == this || !Actor->IsEnabled()) continue;
        auto* Other = dynamic_cast<AEnemy*>(Actor.get());
        if (Other && (Other->IsCarried() || Other->IsThrown())) continue;
        if (std::abs(Actor->GetTransform()->GetPosition2D().X - _Position.X) < (Actor->GetTransform()->GetScale2D().X + GetTransform()->GetScale2D().X) * 0.5 &&
            std::abs(Actor->GetTransform()->GetPosition2D().Y - _Position.Y) < (Actor->GetTransform()->GetScale2D().Y + GetTransform()->GetScale2D().Y) * 0.5) return false;
    }
    for (const auto& Player : Level->GetActors(EActorGroup::Player))
        if (std::abs(Player->GetTransform()->GetPosition2D().X - _Position.X) < 22.0 + GetTransform()->GetScale2D().X * 0.5 &&
            std::abs(Player->GetTransform()->GetPosition2D().Y - 32.0 - _Position.Y) < 24.0 + GetTransform()->GetScale2D().Y * 0.5) return false;
    return true;
}

void AEnemy::UpdateTransport(float _DeltaTime)
{
    if (!IsThrown() || !std::isfinite(_DeltaTime) || _DeltaTime <= 0.0f) return;
    const double Dt = (std::min)(static_cast<double>(_DeltaTime), 0.1);
    GetTransform()->SetPosition2D(GetTransform()->GetPosition2D() + (__ThrowVelocity * Dt));
    __TransportHeight += __VerticalVelocity * Dt - 500.0 * Dt * Dt;
    __VerticalVelocity -= 1000.0 * Dt;
    if (CanLandAt(GetTransform()->GetPosition2D())) __LastLandingPosition = GetTransform()->GetPosition2D();
    if (__TransportHeight > 0.0) return;
    __TransportHeight = 0.0;
    __Transport = ETransport::Ground;
    if (!CanLandAt(GetTransform()->GetPosition2D())) GetTransform()->SetPosition2D(__LastLandingPosition);
    auto* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel();
    if (Level)
        for (const auto& Actor : Level->GetActors(EActorGroup::Default))
            if (auto* Pit = dynamic_cast<AAnimationPit*>(Actor.get()); Pit && Pit->ContainsBody(GetTransform()->GetPosition2D(), GetTransform()->GetScale2D() * 0.5))
            {
                Level->DestroyActor(this);
                SetEnabled(false);
                return;
            }
    GetComponent<UCollider>()->SetEnabled(__ColliderBeforeCarry);
}
