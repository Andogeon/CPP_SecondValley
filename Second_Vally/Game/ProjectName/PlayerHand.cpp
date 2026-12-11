#include "pch.h"
#include "PlayerHand.h"
#include "Player.h"

#include "UE/AnimationClip.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"

#include "UE/Sprite.h"

APlayerHand::APlayerHand(ACharacter* _Character)
	:AAnimationPart(_Character)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(0);
	__PartRenderer->SetWorldOffset(FVector2D(0.0f, -8.5f));
}

void APlayerHand::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	AnimationFrames::FGridSettings Grid;
	ZeroMemory(&Grid, sizeof(AnimationFrames::FGridSettings));
	Grid.CellWidth = 16; Grid.CellHeight = 30; // 이미지의 가로, 세로 길이
	Grid.StartCell = 6; Grid.FrameCount = 1; Grid.FPS = 10.0; // 시작 지점, 애니메이션을 돌릴 이미지 장수, 애니메이션을 돌릴 시간

	// 아래
	auto _BodyDownIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_IDLE", _BodyDownIdleClip);

	Grid.StartCell = 7; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyDownRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_RUN", _BodyDownRunClip);


	// 좌
	Grid.StartCell = 6; Grid.FrameCount = 1; Grid.FPS = 10.0;
	auto _BodyLeftIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1, true);
	__PartAnimator->AddClip("L_IDLE", _BodyLeftIdleClip);

	Grid.StartCell = 6; Grid.FrameCount = 3; Grid.FPS = 7.0;
	auto _BodyLeftRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1, true);
	__PartAnimator->AddClip("L_RUN", _BodyLeftRunClip);

	// 우
	Grid.StartCell = 6; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyRightIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	__PartAnimator->AddClip("R_IDLE", _BodyRightIdleClip);

	Grid.StartCell = 6; Grid.FrameCount = 3; Grid.FPS = 7.0;
	auto _BodyRightRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	__PartAnimator->AddClip("R_RUN", _BodyRightRunClip);

	// 위
	Grid.StartCell = 6; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyUpIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_IDLE", _BodyUpIdleClip);

	Grid.StartCell = 7; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyUpRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_RUN", _BodyUpRunClip);
}

void APlayerHand::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr)
		return;

	APlayer::eState _PlayerState = _Player->GetState();

	switch (_PlayerState)
	{
	case APlayer::eState::D_IDLE:
	case APlayer::eState::D_RUN:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -8.5f));
		break;
	case APlayer::eState::U_IDLE:
	case APlayer::eState::U_RUN:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -35.0f));
		break;
	case APlayer::eState::L_IDLE:
	case APlayer::eState::L_RUN:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -20.0f));
		break;
	case APlayer::eState::R_IDLE:
	case APlayer::eState::R_RUN:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -20.0f));
		break;
	}
}

void APlayerHand::Play(std::string _PlayName)
{
	if (__PartAnimator == nullptr || _PlayName.empty())
		return;

	__PartAnimator->Play(_PlayName);
}


