#include "pch.h"
#include "Player.h"
#include "PlayerHat.h"
#include "PlayerBody.h"

#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"
#include "UE/Texture.h"

APlayerHat::APlayerHat(ACharacter* _Charater, APlayerBody* _PlayerBody)
	:AAnimationPart(_Charater), __PlayerBody(_PlayerBody)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(7);
}

void APlayerHat::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	const int  _TextureWidth = 20, _TextureHeight = 20;
	const char _Direction[] = { 'D', 'L', 'R', 'U' };

	for (auto i = 0; i < eHat_Type::HAT_COUNT; ++i)
	{
		std::vector<FAnimationKeyframe> _AnimationKeyFrames;
		_AnimationKeyFrames.clear();

		for (auto j = 0; j < ARRAY_LENGTH(_Direction); ++j)
		{
			FAnimationFrame _AnimationFrame;
			ZeroMemory(&_AnimationFrame, sizeof(FAnimationFrame));

			_AnimationFrame.__Duration = 1 / __AnimationSpeed;
			_AnimationFrame.__Pivot = FVector2D(0.5f, 0.5f);
			_AnimationFrame.__OriginalSize = FVector2D(_TextureWidth, _TextureHeight);

			const long _X = i * _TextureWidth, _Y = j * _TextureHeight;
			_AnimationFrame.__Source = RECT(_X, _Y, _X + _TextureWidth, _Y + _TextureHeight);

			auto _HatSprite = Sprite::Create(_Texture, _AnimationFrame);

			FAnimationKeyframe _AnimationKeyFrame;
			_AnimationKeyFrame.__Duration = _AnimationFrame.__Duration;
			_AnimationKeyFrame.__Sprite = _HatSprite;

			_AnimationKeyFrames.push_back(_AnimationKeyFrame);

			std::string _CilpName = GetStringHatType(static_cast<eHat_Type>(i)) + std::string(1, _Direction[j]);
			auto _HatClip = AnimationClip::Create(_AnimationKeyFrames);
			_AnimationKeyFrames.clear();
			__PartAnimator->AddClip(_CilpName, _HatClip);
		}
	}
}

void APlayerHat::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr || __eHatType == eHat_Type::HAT_NONE)
		return;

	APlayer::eState _ePlayerState = _Player->GetState();

	float _FilpX = (_ePlayerState == APlayer::eState::R_IDLE || _ePlayerState == APlayer::eState::R_RUN) ? -1.0f : 1.0f;

	switch (_ePlayerState)
	{
	case APlayer::eState::D_IDLE: case APlayer::eState::U_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -45.0f));
		break;
	case APlayer::eState::D_RUN: case APlayer::eState::U_RUN:
		(__PlayerBody->PlayAniClip_FrameCount() % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -45.0f)) : 
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -40.0f));
		break;
	case APlayer::eState::L_IDLE: case APlayer::eState::R_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(3.0f * _FilpX, -45.0f));
		break;
	case APlayer::eState::L_RUN: case APlayer::eState::R_RUN:
		(__PlayerBody->PlayAniClip_FrameCount() % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(3.0f * _FilpX, -45.0f)) :
			__PartRenderer->SetWorldOffset(FVector2D(3.0f * _FilpX , -40.0f));
		break;	
	}
}

void APlayerHat::Play(std::string _PlayName)
{
	if (__eHatType == eHat_Type::HAT_NONE)
	{
		if (!__PartAnimator->IsPaused())
			__PartAnimator->Stop();

		return;
	}

	std::string _AniPlayName = GetStringHatType(__eHatType) + GetStringDireciton(_PlayName);

	__PartAnimator->Play(_AniPlayName);
}

std::string APlayerHat::GetStringHatType(eHat_Type _eHatType)
{
	std::string _stdHatName;

	switch (_eHatType)
	{
	case eHat_Type::HAT_DEFAULT:
		_stdHatName = std::string("DEFAULT_");
		break;
	}

	return _stdHatName;
}
