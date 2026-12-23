#include "pch.h"
#include "Player.h"
#include "PlayerAcce.h"
#include "PlayerBody.h"

#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"
#include "UE/Texture.h"

APlayerAcce::APlayerAcce(ACharacter* _Character, APlayerBody* _PlayerBody)
	:AAnimationPart(_Character), __PlayerBody(_PlayerBody)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(8);
}

void APlayerAcce::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	const int _AcceWidth = 16, _AcceHeight = 17;
	const char _szDirection[] = { 'D', 'R', 'L' };

	for (auto i = 0; i < eAcce_Type::ACCE_COUNT; ++i)
	{
		std::vector<FAnimationKeyframe> _AnimationKeyFrames;
		_AnimationKeyFrames.clear();

		for (auto j = 0; j < ARRAY_LENGTH(_szDirection); ++j)
		{
			const int _iYIndex = j < ARRAY_LENGTH(_szDirection) - 1 ? j : j - 1;

			FAnimationFrame _AnimaionFrame;
			ZeroMemory(&_AnimaionFrame, sizeof(FAnimationFrame));

			_AnimaionFrame.__Duration = 1 / 7.0f;
			_AnimaionFrame.__OriginalSize = FVector2D(_AcceWidth, _AcceHeight);
			_AnimaionFrame.__Pivot = FVector2D(0.5f, 0.5f);
			const long _X = i * _AcceWidth, _Y = _iYIndex * _AcceHeight;
			_AnimaionFrame.__Source = RECT(_X, _Y, _X + _AcceWidth, _Y + _AcceHeight);

			auto _AcceSprite = Sprite::Create(_Texture, _AnimaionFrame, _szDirection[j] == 'L');

			FAnimationKeyframe _AnimationKeyFrame;
			_AnimationKeyFrame.__Duration = _AnimaionFrame.__Duration;
			_AnimationKeyFrame.__Sprite = std::move(_AcceSprite);

			_AnimationKeyFrames.push_back(_AnimationKeyFrame);

			std::string _ClipName = GetStringAcceType(static_cast<eAcce_Type>(i)) + std::string(1, _szDirection[j]);
			__PartAnimator->AddClip(_ClipName, AnimationClip::Create(_AnimationKeyFrames));
			_AnimationKeyFrames.clear();
		}
	}
}

void APlayerAcce::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr)
		return;

	switch (__eAcceType)
	{
	case ACCE_DEFAULT:
		DefaultAccSetWorldPosition(_Player);
		break;
	default:
		return;
	}
}

void APlayerAcce::Play(std::string _PlayName)
{
	std::string _Direction = GetStringDireciton(_PlayName);

	if (_Direction == "U" || __eAcceType == ACCE_NONE)
	{
		if(!__PartAnimator->IsPaused())
			__PartAnimator->Stop();
		
		return;
	}

	std::string _AniPlayName = GetStringAcceType(__eAcceType) + _Direction;

	__PartAnimator->Play(_AniPlayName);
}

std::string APlayerAcce::GetStringAcceType(eAcce_Type _eAcceType)
{
	std::string _stdAcceName;

	switch (_eAcceType)
	{
	case eAcce_Type::ACCE_DEFAULT:
		_stdAcceName = std::string("DEFAULT_");
		break;
	}

	return _stdAcceName;
}

void APlayerAcce::DefaultAccSetWorldPosition(APlayer* _Player)
{
	switch (_Player->GetState())
	{
	case APlayer::eState::D_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -26.0f));
		break;
	case APlayer::eState::D_RUN:
		__PlayerBody->PlayAniClip_FrameCount() % 2 == 0 ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -26.0f)) : 
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -23.0f));
		break;
	case APlayer::eState::L_IDLE: case APlayer::eState::R_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, -26.0f));
		break;
	case APlayer::eState::L_RUN: case APlayer::eState::R_RUN:
		__PlayerBody->PlayAniClip_FrameCount() % 2 == 0 ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, -26.0f)) :
			__PartRenderer->SetWorldOffset(FVector2D(0.0f, -23.0f));
		break;
	}
}