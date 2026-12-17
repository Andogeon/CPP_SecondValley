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
	auto _BodyDownIdleClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_IDLE", _BodyDownIdleClip);

	Grid.StartCell = 1; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyDownRunClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("D_RUN", _BodyDownRunClip);

	// 위
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyUpIdleClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_IDLE", _BodyUpIdleClip);

	Grid.StartCell = 1; Grid.FrameCount = 2; Grid.FPS = 5.0;
	auto _BodyUpRunClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 2);
	__PartAnimator->AddClip("U_RUN", _BodyUpRunClip);

	// 좌 대기
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 10.0;
	auto _BodyLeftIdleClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1, true);
	__PartAnimator->AddClip("L_IDLE", _BodyLeftIdleClip);

	// 우 대기 
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 5.0;
	auto _BodyRightIdleClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	__PartAnimator->AddClip("R_IDLE", _BodyRightIdleClip);


	// 달리기 순서 0번째 그림 -> 1번째 그림 -> 0번째 그림 -> 2번째 그림 이 순서로 진행됨
	// 최초 0, 1 프레임을 만듬
	Grid.StartCell = 0; Grid.FrameCount = 2; Grid.FPS = 7.0;
	std::vector<FAnimationFrame> _RunFrames = __AnimationCreator.CreateRowAnimationFrames(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	
	// 0번째 프레임 생성 
	Grid.StartCell = 0; Grid.FrameCount = 1; Grid.FPS = 7.0;
	std::vector<FAnimationFrame> _RunFirstFrames = __AnimationCreator.CreateRowAnimationFrames(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	// 2번째 프레임 생성
	Grid.StartCell = 2; Grid.FrameCount = 1; Grid.FPS = 7.0;
	std::vector<FAnimationFrame> _RunSecondFrames = __AnimationCreator.CreateRowAnimationFrames(_Texture, Grid, FVector2D(0.5f, 0.5f), 1);
	
	// 0 -> 2 프레임 합치기
	_RunFirstFrames = __AnimationCreator.MixFrames(_RunFirstFrames, _RunSecondFrames);

	// (0 -> 1)프레임 + (0 -> 2)프레임 합치기 = 최종 결과물
	std::vector<FAnimationFrame> _RunResultFrames = __AnimationCreator.MixFrames(_RunFrames, _RunFirstFrames);
	
	// 좌 달리기는 우측 달리기를 뒤집은 클립을 생성하고, 우측 달리기는 기존 프레임을 그대로 만든다 
	auto _BodyLeftRunClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, _RunResultFrames, true);
	__PartAnimator->AddClip("L_RUN", _BodyLeftRunClip);

	auto _BodyRightRunClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, _RunResultFrames);
	__PartAnimator->AddClip("R_RUN", _BodyRightRunClip);
}

void APlayerBody::Tick_Part(float _DetlaTime)
{
	UNREFERENCED_PARAMETER(_DetlaTime);
}

void APlayerBody::Play(std::string _PlayName)
{
	if (__PartAnimator == nullptr || _PlayName.empty())
		return;

	__PartAnimator->Play(_PlayName);
}