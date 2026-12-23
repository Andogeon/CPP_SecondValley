#include "pch.h"
#include "Player.h"
#include "PlayerBody.h"
#include "PlayerShirt.h"

#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"
#include "UE/Texture.h"

APlayerShirt::APlayerShirt(ACharacter* _Character, AAnimationPart* _PlayerBody)
	:AAnimationPart(_Character), __PlayerBody(_PlayerBody)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(7);
}

void APlayerShirt::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	const char _szDirection[] = { 'D', 'R', 'L', 'U' };

	for (auto i = 0; i < eShirtType::SHIRT_COUNT; ++i)
	{
		std::vector<FAnimationKeyframe> _AniKeyFrames;
		_AniKeyFrames.clear();

		for (auto j = 0; j < ARRAY_LENGTH(_szDirection); ++j)
		{
			FAnimationFrame _AnimationFrame;
			ZeroMemory(&_AnimationFrame, sizeof(FAnimationFrame));

			_AnimationFrame.__Pivot = FVector2D(0.5f, 0.5f);
			_AnimationFrame.__OriginalSize = FVector2D(8.0f, 8.0f);
			_AnimationFrame.__Duration = 1.0f / __AnimationSpeed;
			
			const long _X = i * _AnimationFrame.__OriginalSize.X, _Y = j * _AnimationFrame.__OriginalSize.Y;
			_AnimationFrame.__Source = RECT(_X, _Y, _X + _AnimationFrame.__OriginalSize.X, _Y + _AnimationFrame.__OriginalSize.Y);
			auto _RunShirtTexture = Sprite::Create(_Texture, _AnimationFrame);

			FAnimationKeyframe _AniKeyFrame;
			_AniKeyFrame.__Duration = _AnimationFrame.__Duration;
			_AniKeyFrame.__Sprite = std::move(_RunShirtTexture);

			_AniKeyFrames.push_back(_AniKeyFrame);

			std::string _ClipName = GetStringShirtType(static_cast<eShirtType>(i)) + std::string(1, _szDirection[j]);
			__PartAnimator->AddClip(_ClipName, AnimationClip::Create(_AniKeyFrames));
			_AniKeyFrames.clear();
		}
	}
}

void APlayerShirt::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr)
		return;

	APlayer::eState _ePlayerState = _Player->GetState();

	switch (_ePlayerState)
	{
	case APlayer::eState::D_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, 11.0f));
		break;
	case APlayer::eState::U_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, 1.0f));
		break;
	case APlayer::eState::D_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();
		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, 11.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, 13.5f));
	}
	break;
	case APlayer::eState::U_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();
		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, 1.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, 2.5f));
	}
	break;
	case APlayer::eState::L_IDLE: case APlayer::eState::R_IDLE:
		__PartRenderer->SetWorldOffset(FVector2D(0.0f, 7.0f));
		break;
	case APlayer::eState::L_RUN:
	case APlayer::eState::R_RUN:
	{
		size_t _iFrameCount = __PlayerBody->PlayAniClip_FrameCount();
		(_iFrameCount % 2 == 0) ? __PartRenderer->SetWorldOffset(FVector2D(0.0f, 7.0f)) : __PartRenderer->SetWorldOffset(FVector2D(0.0f, 10.0f));
	}
	break;
	}
}

void APlayerShirt::Play(std::string _PlayName)
{
	std::string _AniPlayName = GetStringShirtType(__eShirtType) + GetStringDireciton(_PlayName);

	__PartAnimator->Play(_AniPlayName);
}

std::string APlayerShirt::GetStringShirtType(eShirtType _eShirType)
{
	std::string _stdShirtName;

	switch (_eShirType)
	{
	case eShirtType::SHIRT_DEFAULT:
		_stdShirtName = std::string("DEFAULT_");
		break;
	}
	
	return _stdShirtName;
}
