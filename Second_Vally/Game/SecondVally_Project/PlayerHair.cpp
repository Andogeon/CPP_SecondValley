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
	__PartRenderer->SetSortingOrder(6);
}

void APlayerHair::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	__PartRenderer->SetTint(__vecHairColors[0]);

	AnimationFrames::FStripSettings _StripSetting;
	ZeroMemory(&_StripSetting, sizeof(AnimationFrames::FStripSettings));
	_StripSetting.FrameCount = 1, _StripSetting.CellWidth = 16, _StripSetting.CellHeight = 20, _StripSetting.FPS = 10;

	const int _HairWidth = 16, _HairHeight = 32;

	for (auto i = 0; i < eHairType::HAIR_COUNT; ++i)
	{
		const char _szDirection[] = {'D', 'U', 'L', 'R'};

		for (int j = 0; j < sizeof(_szDirection) / sizeof(char); ++j)
		{
			bool _bIsFlipX = false;

			const std::string __strHairTypeName = GetStringHairType(static_cast<eHairType>(i)) + _szDirection[j];

			int _WidthIndex = i % 8, _iHeightIndex = (i / 8 > 0) ? (i / 8) + 2 : i / 8;

			switch (_szDirection[j])
			{
			case 'D':
				_StripSetting.StartX = _WidthIndex * _HairWidth;
				_StripSetting.StartY = _iHeightIndex * _HairHeight;
				break;
			case 'U':
				_StripSetting.StartX = _WidthIndex * _HairWidth;
				_StripSetting.StartY = _HairHeight * (_iHeightIndex + 2);
				break;
			case 'L':
				_StripSetting.StartX = _WidthIndex * _HairWidth;
				_StripSetting.StartY = _HairHeight * (_iHeightIndex + 1);
				_bIsFlipX = !_bIsFlipX;
				break;
			case 'R':
				_StripSetting.StartX = _WidthIndex * _HairWidth;
				_StripSetting.StartY = _HairHeight * (_iHeightIndex + 1);
				break;
			}

			auto _HairClip = __AnimationCreator.CreateStripAnimationCilp(_Texture, _StripSetting, FVector2D(0.5f, 0.5f), _bIsFlipX);
			__PartAnimator->AddClip(__strHairTypeName, _HairClip);
		}
	}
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
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -27.0f));
		break;
	case APlayer::eState::L_IDLE:
	case APlayer::eState::R_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -30.0f));
		break;
	case APlayer::eState::U_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -35.0f));
		break;
	case APlayer::eState::L_RUN:
	case APlayer::eState::R_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();

		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -30.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, -25.7f));
	}
	break;
	case APlayer::eState::D_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();

		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -27.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, -24.0f));
	}
	break;
	case APlayer::eState::U_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();

		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -35.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, -32.0f));
	}
	break;
	}
}

void APlayerHair::Play(std::string _PlayName)
{
	std::string _AniPlayName = GetStringHairType(__eHairType) + GetStringDireciton(_PlayName);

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

std::string APlayerHair::GetStringHairType(eHairType _eHairTpye)
{
	std::string _StrHairName;

	switch (_eHairTpye)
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
	case eHairType::WOLF:
		_StrHairName = std::string("WOLF_");
		break;
	case eHairType::SIDESWEEP:
		_StrHairName = std::string("SIDESWEEP_");
		break;
	case eHairType::MULLET:
		_StrHairName = std::string("MULLET_");
		break;
	case eHairType::CROPHAIR:
		_StrHairName = std::string("CROPHAIR_");
		break;
	case eHairType::SPIKY:
		_StrHairName = std::string("SPIKY_");
		break;
	case eHairType::MOHAWK:
		_StrHairName = std::string("MOHAWK_");
		break;
	case eHairType::MESSY:
		_StrHairName = std::string("MESSY_");
		break;
	case eHairType::TWINTAIL:
		_StrHairName = std::string("TWINTAIL_");
		break;
	case eHairType::BOB:
		_StrHairName = std::string("BOB_");
		break;
	case eHairType::QUIFF:
		_StrHairName = std::string("QUIFF_");
		break;
	case eHairType::BUZZ:
		_StrHairName = std::string("BUZZ_");
		break;
	case eHairType::SHAG:
		_StrHairName = std::string("SHAG_");
		break;
	}

	return _StrHairName;
}

