#include "pch.h"
#include "PlayerHair.h"
#include "PlayerBody.h"

#include "UE/Texture.h"
#include "UE/AnimationClip.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"

APlayerHair::APlayerHair(ACharacter* _Character, APlayerBody* _PlayerBody)
	:AAnimationPart(_Character), __PlayerBody(_PlayerBody)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(0);
}

void APlayerHair::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	__PartRenderer->SetTint(__vecHairColors[0]);


	AnimationFrames::FStripSettings _StripSetting;
	ZeroMemory(&_StripSetting, sizeof(AnimationFrames::FStripSettings));

	// 기본 헤어 스타일 위, 아래, 왼쪽, 오른쪽 애니메이션 클립 생성
	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10;

	auto _DefaultDownCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("DEFAULT_D", _DefaultDownCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 4;

	auto _DefaultUpCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("DEFAULT_U", _DefaultUpCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 7, _StripSetting.StartY = 16 * 2;
	
	auto _DefaultLeftCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f), true);
	__PartAnimator->AddClip("DEFAULT_L", _DefaultLeftCilp);

	auto _DefaultRightCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("DEFAULT_R", _DefaultRightCilp);



	// 가르마 헤어 스타일 위, 아래, 왼쪽, 오른쪽 애니메이션 클립 생성
	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartX = 16, _StripSetting.StartY = 0;

	auto _GaleumaDownCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("GALEUMA_D", _GaleumaDownCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 4;

	auto _GaleumaUpCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("GALEUMA_U", _GaleumaUpCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 2;

	auto _GaleumaLeftCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f), true);
	__PartAnimator->AddClip("GALEUMA_L", _GaleumaLeftCilp);

	auto _GaleumaRightCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("GALEUMA_R", _GaleumaRightCilp);


	// 포마드 헤어 스타일 위, 아래, 왼쪽, 오른쪽 애니메이션 클립 생성
	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartX = 16 * 2, _StripSetting.StartY = 0;

	auto _PomadeDownCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("POMADE_D", _PomadeDownCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 4;

	auto _PomadeUpCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("POMADE_U", _PomadeUpCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 2;

	auto _PomadeLeftCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f), true);
	__PartAnimator->AddClip("POMADE_L", _PomadeLeftCilp);

	auto _PomadeRightCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("POMADE_R", _PomadeRightCilp);


	// 아프로 헤어 스타일 위, 아래, 왼쪽, 오른쪽 애니메이션 클립 생성
	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartX = 16 * 3, _StripSetting.StartY = 0;

	auto _AfroDownCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("AFRO_D", _AfroDownCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 4;

	auto _AfroUpCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("AFRO_U", _AfroUpCilp);

	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20;
	_StripSetting.FPS = 10, _StripSetting.StartY = 16 * 2;

	auto _AfroLeftCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f), true);
	__PartAnimator->AddClip("AFRO_L", _AfroLeftCilp);

	auto _AfroRightCilp = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f));
	__PartAnimator->AddClip("AFRO_R", _AfroRightCilp);
}

void APlayerHair::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr)
		return;

	APlayer::eState _ePlayerState = _Player->GetState();

	switch (_ePlayerState)
	{
	case APlayer::eState::D_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -28.0f));
		break;
	case APlayer::eState::L_IDLE:
	case APlayer::eState::R_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -30.0f));
		break;
	case APlayer::eState::U_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -35.0f));
		break;
	case APlayer::eState::L_RUN: case APlayer::eState::R_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();

		switch (_iFrameCount)
		{
		case 0:
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -30.0f));
			break;
		case 1:
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -25.7f));
			break;
		case 2:
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -30.0f));
			break;
		case 3:
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -25.7f));
			break;
		}
	}
	break;
	case APlayer::eState::D_RUN:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -25.0f));
		break;
	case APlayer::eState::U_RUN: 
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -32.0f));
		break;
	}
}

void APlayerHair::Play(std::string _PlayName)
{
	std::string _AniPlayName = GetStringHairType() + GetStringDireciton(_PlayName);

	__PartAnimator->Play(_AniPlayName);
}

void APlayerHair::CreateHairColorTexture(Texture* _ColorTexture)
{
	__vecHairColors.clear();

	// 가로 3개, 세로 24개
	for (int i = 0; i < 24; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			std::uint32_t _HairColor = 0;

			if (!_ColorTexture->TryGetPixel(j, i, _HairColor))
				continue;
			else
				__vecHairColors.push_back(COLORREF(_HairColor));
		}
	}
}

std::string APlayerHair::GetStringHairType()
{
	std::string _StrHairName;

	switch (__eHairType)
	{
	case eHairType::DEFAULT:
		_StrHairName = std::string("DEFAULT_");
		break;
	case eHairType::GALEUMA:
		_StrHairName = std::string("GALEUMA_");
		break;
	case eHairType::POMADE:
		_StrHairName = std::string("POMADE_");
		break;
	case eHairType::AFRO:
		_StrHairName = std::string("AFRO_");
		break;
	}

	return _StrHairName;
}

std::string APlayerHair::GetStringDireciton(std::string _PlayName)
{
	return _PlayName.substr(0, 1);
}