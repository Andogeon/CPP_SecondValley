#include "pch.h"
#include "Player.h"

APlayer::APlayer()
{

}

void APlayer::Tick(float _DeltaTime)
{
	FVector _Position = GetTransform()->GetPosition();

	if (KEY_REPEAT(EKey::Up))
		_Position = _Position + FVector(0.0f, -1.0f, 0.0f) * __MoveSpeed * _DeltaTime;

	if (KEY_REPEAT(EKey::Down))
		_Position = _Position + FVector(0.0f, 1.0f, 0.0f) * __MoveSpeed * _DeltaTime;

	if (KEY_REPEAT(EKey::Left))
		_Position = _Position + FVector(-1.0f, 0.0f, 0.0f) * __MoveSpeed * _DeltaTime;

	if (KEY_REPEAT(EKey::Right))
		_Position = _Position + FVector(1.0f, 0.0f, 0.0f) * __MoveSpeed * _DeltaTime;

	GetTransform()->SetPosition(_Position);
}

void APlayer::TG_PostUpdateWork(float _DeltaTime)
{
}

void APlayer::Render()
{
}

void APlayer::OnCollisionEnter(UCollider* _Other)
{
}

void APlayer::OnCollisionStay(UCollider* _Other)
{
}

void APlayer::OnCollisionExit(UCollider* _Other)
{
}

















//#include "pch.h"
//#include "Player.h"
//#include "UE/Collider.h"
//#include "UE/CameraEngineSystem.h"
//#include "UE/CameraComponent.h"
//#include "Bullet.h"
//
//#include "UE/InputEngineSystem.h"
//#include "UE/LevelEngineSystem.h"
//#include "UE/Level.h"
//#include "UE/LaunchEngineLoop.h"
//#include "UE/define.h"
//#include "UE/ResourceEngineSystem.h"
//#include "UE/AnimatorComponent.h"
//#include "UE/AnimationFrameBuilder.h"
//#include "UE/AnimationClip.h"
//#include "UE/SpriteRendererComponent.h"
//#include "UE/Texture.h"
//
//#include <algorithm>
//#include <cmath>
//#include <limits>
//
//namespace
//{
//	double RayToActor(const FVector2D& _Origin, const FVector2D& _Direction, const AActor& _Actor)
//	{
//		const FVector2D& Position = _Actor.GetTransform()->GetPosition2D();
//		const FVector2D& Scale = _Actor.GetTransform()->GetScale2D();
//		const double MinX = Position.X - Scale.X * 0.5;
//		const double MaxX = Position.X + Scale.X * 0.5;
//		const double MinY = Position.Y - Scale.Y * 0.5;
//		const double MaxY = Position.Y + Scale.Y * 0.5;
//		double Enter = 0.0;
//		double Exit = (std::numeric_limits<double>::max)();
//
//		const auto Slab = [&](double _Origin, double _Direction, double _Minimum, double _Maximum)
//			{
//				if (std::abs(_Direction) < 0.000001)
//					return _Origin >= _Minimum && _Origin <= _Maximum;
//				const double Inverse = 1.0 / _Direction;
//				double A = (_Minimum - _Origin) * Inverse;
//				double B = (_Maximum - _Origin) * Inverse;
//				if (A > B)
//					std::swap(A, B);
//				Enter = (std::max)(Enter, A);
//				Exit = (std::min)(Exit, B);
//				return Enter <= Exit;
//			};
//
//		if (!Slab(_Origin.X, _Direction.X, MinX, MaxX) ||
//			!Slab(_Origin.Y, _Direction.Y, MinY, MaxY) || Exit <= 1.0)
//			return (std::numeric_limits<double>::max)();
//		return Enter > 1.0 ? Enter : Exit;
//	}
//}
//
//APlayer::APlayer()
//{
//	GetTransform()->SetPosition2D({ 960.0f, 540.0f });
//	GetTransform()->SetScale2D({ 100.0f, 100.0f });
//	CreateDefaultSubobject<UCollider>()->SetScale({ GetTransform()->GetScale2D().X * 0.5, GetTransform()->GetScale2D().Y * 0.75 });
//	SetMaterial(ResourceEngineSystem::GetInstance()->LoadMaterial(TEXT("Materials/Player")));
//	__FlightRenderer = CreateDefaultSubobject<USpriteRendererComponent>();
//	__FlightAnimator = CreateDefaultSubobject<UAnimatorComponent>();
//	__FlightAnimator->SetRenderer(__FlightRenderer);
//	__FlightRenderer->SetPixelScale(2.5);
//	// This BMP uses RGB(248, 0, 248), not full-intensity magenta. Keep its pixels unchanged.
//	__FlightRenderer->SetColorKey(RGB(248, 0, 248));
//	const auto FlightTexture = ResourceEngineSystem::GetInstance()->LoadTexture(
//		TEXT("Animation/Strikers/F-22 Raptor/Animation/Player"));
//	constexpr LONG FrameWidth = 32, FrameHeight = 40;
//	constexpr int BankCount = 7;
//	if (!FlightTexture || FlightTexture->GetWidth() != FrameWidth * BankCount * 2 ||
//		FlightTexture->GetHeight() != FrameHeight) return;
//	// Each bank angle has two exhaust frames. The middle pair is straight flight.
//	for (int Bank = 0; Bank < BankCount; ++Bank)
//	{
//		AnimationFrames::FGridSettings Grid;
//		Grid.CellWidth = FrameWidth; Grid.CellHeight = FrameHeight;
//		Grid.StartCell = Bank * 2; Grid.FrameCount = 2; Grid.FPS = 10.0;
//		std::vector<FAnimationFrame> Frames;
//		std::string FrameError;
//		if (!AnimationFrames::BuildGrid(FlightTexture->GetWidth(), FlightTexture->GetHeight(), Grid, Frames, FrameError))
//		{
//			__FlightAnimator->ClearClips();
//			return;
//		}
//		for (auto& Frame : Frames) Frame.__Pivot = { 0.5, 0.5 };
//		const auto Clip = AnimationClip::FromFrames(FlightTexture, Frames);
//		if (!Clip || !__FlightAnimator->AddClip("flight.bank." + std::to_string(Bank), Clip))
//		{
//			__FlightAnimator->ClearClips();
//			return;
//		}
//	}
//	__FlightAnimator->Play("flight.bank.3");
//}
//
//void APlayer::Tick(float _DeltaTime)
//{
//	if (KEY_PRESSED(EKey::F8))
//		OpenNextLevel();
//
//	const float Horizontal =
//		(KEY_REPEAT(EKey::Right) ? 1.0f : 0.0f) -
//		(KEY_REPEAT(EKey::Left) ? 1.0f : 0.0f);
//
//	const float Vertical =
//		(KEY_REPEAT(EKey::Down) ? 1.0f : 0.0f) -
//		(KEY_REPEAT(EKey::Up) ? 1.0f : 0.0f);
//
//	FVector2D Position = GetTransform()->GetPosition2D();
//	Position.X += Horizontal * __MoveSpeed * _DeltaTime;
//	Position.Y += Vertical * __MoveSpeed * _DeltaTime;
//	GetTransform()->SetPosition2D(Position);
//
//	UpdateFlightAnimation(_DeltaTime, Horizontal);
//	UpdateBodyRotation(_DeltaTime);
//	UpdateAim(_DeltaTime);
//	UpdateChargeShot(_DeltaTime);
//}
//
//void APlayer::UpdateFlightAnimation(float _DeltaTime, float _Horizontal)
//{
//	if (!__FlightAnimator || !__FlightAnimator->GetPlayingClip()) return;
//	const int TargetBank = _Horizontal < 0.0f ? 0 : (_Horizontal > 0.0f ? 6 : 3);
//	if (__FlightBank == TargetBank) { __FlightBankTime = 0.0; return; }
//	if (!std::isfinite(_DeltaTime) || _DeltaTime <= 0.0f) return;
//	__FlightBankTime += _DeltaTime;
//	const int PreviousBank = __FlightBank;
//	constexpr double BankStepSeconds = 0.08;
//	while (__FlightBankTime >= BankStepSeconds && __FlightBank != TargetBank)
//	{
//		__FlightBankTime -= BankStepSeconds;
//		__FlightBank += TargetBank > __FlightBank ? 1 : -1;
//	}
//	if (__FlightBank == TargetBank) __FlightBankTime = 0.0;
//	if (__FlightBank != PreviousBank)
//		__FlightAnimator->Play("flight.bank." + std::to_string(__FlightBank));
//}
//
//void APlayer::UpdateBodyRotation(float _DeltaTime)
//{
//	const double RotationInput =
//		((KEY_PRESSED(EKey::S) || KEY_REPEAT(EKey::S)) ? 1.0 : 0.0) -
//		((KEY_PRESSED(EKey::A) || KEY_REPEAT(EKey::A)) ? 1.0 : 0.0);
//	double Rotation = std::fmod(GetTransform()->GetRotationZ() + RotationInput * __BodyRotateSpeed * _DeltaTime, 360.0);
//	if (Rotation < 0.0)
//		Rotation += 360.0;
//	GetTransform()->SetRotationZ(Rotation);
//}
//
//void APlayer::UpdateAim(float _DeltaTime)
//{
//	const float AimInput =
//		(KEY_REPEAT(EKey::Z) ? 1.0f : 0.0f) -
//		(KEY_REPEAT(EKey::X) ? 1.0f : 0.0f);
//
//	__AimTheta += AimInput * __AimRotateSpeed * _DeltaTime;
//	if (__AimTheta >= 360.0f)
//		__AimTheta -= 360.0f;
//	if (__AimTheta < 0.0f)
//		__AimTheta += 360.0f;
//}
//
//FVector2D APlayer::GetAimDirection() const
//{
//	constexpr float DegreesToRadians = 0.0174532925f;
//	const float Radian = __AimTheta * DegreesToRadians;
//	return FVector2D(std::cos(Radian), -std::sin(Radian));
//}
//
//void APlayer::UpdateChargeShot(float _DeltaTime)
//{
//	if (GetForegroundWindow() != FEngineLoop::GetInstance()->GetHandle())
//	{
//		CancelChargingBullet();
//		return;
//	}
//
//	if (KEY_PRESSED(EKey::NumpadEnter))
//	{
//		__bCharging = true;
//		__ChargeTime = 0.0f;
//	}
//
//	if (!__bCharging)
//		return;
//
//	if (KEY_PRESSED(EKey::NumpadEnter) || KEY_REPEAT(EKey::NumpadEnter))
//	{
//		__ChargeTime = std::clamp(
//			__ChargeTime + _DeltaTime, 0.0f, __ChargeStartDelay + __MaxChargeTime);
//
//		if (__ChargeTime >= __ChargeStartDelay)
//			UpdateChargingBullet(std::clamp(
//				(__ChargeTime - __ChargeStartDelay) / __MaxChargeTime, 0.0f, 1.0f));
//	}
//	else if (KEY_RELEASED(EKey::NumpadEnter))
//	{
//		const float ChargeRatio = std::clamp(
//			(__ChargeTime - __ChargeStartDelay) / __MaxChargeTime, 0.0f, 1.0f);
//		CreateBullet(ChargeRatio);
//		__bCharging = false;
//		__ChargeTime = 0.0f;
//	}
//}
//
//void APlayer::CreateBullet(float _ChargeRatio)
//{
//	UpdateChargingBullet(_ChargeRatio);
//	if (GetChargingBullet() == nullptr)
//		return;
//	ReleaseChargingBullet();
//}
//
//void APlayer::UpdateChargingBullet(float _ChargeRatio)
//{
//	if (!BeginChargingBullet(false))
//		return;
//	const float ScaleMultiplier = 1.0f + (__MaxBulletScale - 1.0f) * _ChargeRatio;
//	const FVector2D AimDirection = GetAimDirection();
//	ACombatCharacter::UpdateChargingBullet(AimDirection, ScaleMultiplier);
//}
//
//void APlayer::Render()
//{
//	HDC _DC = GetRenderTarget();
//	if (_DC == nullptr)
//		return;
//	const int SavedDC = SaveDC(_DC);
//	if (SavedDC == 0)
//		return;
//
//	const FVector2D& Position = GetTransform()->GetPosition2D();
//	const FVector2D& Scale = GetTransform()->GetScale2D();
//	HPEN GuidePen = CreatePen(PS_DOT, 1, RGB(255, 40, 40));
//	HGDIOBJ PreviousPen = SelectObject(_DC, GuidePen);
//	HGDIOBJ PreviousBrush = SelectObject(_DC, GetStockObject(NULL_BRUSH));
//
//	const FVector2D Direction = GetAimDirection();
//	double GuideLength = 2000.0;
//	if (ULevel* Level = LevelEngineSystem::GetInstance()->GetCurrentLevel())
//	{
//		for (size_t GroupIndex = 0; GroupIndex < static_cast<size_t>(EActorGroup::Count); ++GroupIndex)
//		{
//			for (const std::unique_ptr<AActor>& Actor : Level->GetActors(static_cast<EActorGroup>(GroupIndex)))
//			{
//				if (Actor == nullptr || Actor.get() == this || Actor.get() == __ChargingBullet
//					|| !Actor->IsEnabled() || !Actor->IsRenderable())
//					continue;
//				GuideLength = (std::min)(GuideLength, RayToActor(Position, Direction, *Actor));
//			}
//		}
//	}
//	const FVector2D RenderPosition = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D());
//	const FVector2D GuideEnd = GetRenderView().WorldToClientPoint(GetTransform()->GetPosition2D() + Direction * GuideLength);
//	MoveToEx(_DC, static_cast<int>(RenderPosition.X), static_cast<int>(RenderPosition.Y), nullptr);
//	LineTo(_DC, static_cast<int>(GuideEnd.X), static_cast<int>(GuideEnd.Y));
//
//	SelectObject(_DC, PreviousBrush);
//	SelectObject(_DC, PreviousPen);
//	DeleteObject(GuidePen);
//	SelectObject(_DC, GetStockObject(DC_BRUSH));
//	SelectObject(_DC, GetStockObject(NULL_PEN));
//	SetDCBrushColor(_DC, RGB(55, 145, 210));
//	// The Level draws SpriteRenderer after this Actor's guide line; do not draw the old material over it.
//	if (!__FlightRenderer || !__FlightRenderer->GetSprite())
//		if (!RenderMaterial()) GetRenderView().DrawWorldRectangle(_DC, GetTransform()->GetPosition2D(), GetTransform()->GetScale2D(), GetTransform()->GetRotationZ());
//	RestoreDC(_DC, SavedDC);
//}
//
//void APlayer::OpenNextLevel()
//{
//	LevelEngineSystem* LevelManager = LevelEngineSystem::GetInstance();
//	if (nullptr == LevelManager)
//		return;
//
//	const bool bIsMainLevel =
//		LevelManager->GetCurrentLevel() == LevelManager->GetLevel(TEXT("MainLevel"));
//	const bool bIsSecondLevel =
//		LevelManager->GetCurrentLevel() == LevelManager->GetLevel(TEXT("SecondLevel"));
//	LevelManager->OpenLevel(
//		bIsMainLevel ? TEXT("SecondLevel") :
//		bIsSecondLevel ? TEXT("Level3") : TEXT("FarmerLevel"));
//}


