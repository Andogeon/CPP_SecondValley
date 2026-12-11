#include "pch.h"
#include "PlayerBody.h"

#include "UE/AnimationClip.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"

#include "UE/Sprite.h"

APlayerBody::APlayerBody(ACharacter* _Character)
	:AAnimationPart(_Character)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(0);
}

void APlayerBody::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	AnimationFrames::FGridSettings Grid;
	ZeroMemory(&Grid, sizeof(AnimationFrames::FGridSettings));
	Grid.CellWidth = 16; Grid.CellHeight = 33; // 이미지의 가로, 세로 길이
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 10.0; // 시작 지점, 애니메이션을 돌릴 이미지 장수, 애니메이션을 돌릴 시간

	// 아래
	auto _BodyDownIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_IDLE", _BodyDownIdleClip);

	Grid.StartCell = 1; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyDownRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_RUN", _BodyDownRunClip);

	// 좌
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 10.0;
	auto _BodyLeftIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1, true);
	__PartAnimator->AddClip("L_IDLE", _BodyLeftIdleClip);

	Grid.StartCell = 0; Grid.FrameCount = 3; Grid.FPS = 7.0;
	auto _BodyLeftRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1, true);
	__PartAnimator->AddClip("L_RUN", _BodyLeftRunClip);

	// 우
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyRightIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	__PartAnimator->AddClip("R_IDLE", _BodyRightIdleClip);

	Grid.StartCell = 0; Grid.FrameCount = 3; Grid.FPS = 7.0;
	auto _BodyRightRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	__PartAnimator->AddClip("R_RUN", _BodyRightRunClip);

	// 위
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyUpIdleClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_IDLE", _BodyUpIdleClip);

	Grid.StartCell = 1; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyUpRunClip = CreateAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_RUN", _BodyUpRunClip);
}

void APlayerBody::Tick_Part(float _DetlaTime)
{
}

void APlayerBody::Play(std::string _PlayName)
{
	if (__PartAnimator == nullptr || _PlayName.empty())
		return;

	__PartAnimator->Play(_PlayName);
}
