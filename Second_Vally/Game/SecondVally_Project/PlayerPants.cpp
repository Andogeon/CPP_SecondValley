#include "pch.h"
#include "Player.h"
#include "PlayerPants.h"

#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"
#include "UE/Texture.h"

APlayerPants::APlayerPants(ACharacter* _Character, AAnimationPart* _PlayerBody)
	:AAnimationPart(_Character), __PlayerBody(_PlayerBody)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(6);
	__PartRenderer->SetWorldOffset(FVector2D(0.0f, 0.0f));
}

void APlayerPants::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	const char _szDirection[] = {'D', 'L', 'R', 'U'};

	const int _iWidth = 16, _iHeight = 33;

	// 대기
	for (auto i = 0; i < ePantType::PANT_COUNT; ++i)
	{
		std::vector<FAnimationKeyframe> _AnimationKeyFrames;
		_AnimationKeyFrames.clear();

		// 대기
		for (auto j = 0; j < ARRAY_LENGTH(_szDirection); ++j)
		{
			FAnimationFrame _AnimaionFrame;
			ZeroMemory(&_AnimaionFrame, sizeof(FAnimationFrame));

			int _iYIndex = (j > 1) ? j - 1 : j;

			_AnimaionFrame.__Duration = 1 / __AnimationSpeed;
			_AnimaionFrame.__OriginalSize = FVector2D(_iWidth, _iHeight);
			_AnimaionFrame.__Pivot = FVector2D(0.5f, 0.5f);
			const long _X = i * _iWidth, _Y = _iYIndex * _iHeight;
			_AnimaionFrame.__Source = RECT(_X, _Y, _X + _iWidth, _Y + _iHeight);

			auto _PantSprite = Sprite::Create(_Texture, _AnimaionFrame, _szDirection[j] == 'L');
			
			FAnimationKeyframe _AnimationKeyFrame;
			_AnimationKeyFrame.__Duration = _AnimaionFrame.__Duration;
			_AnimationKeyFrame.__Sprite = std::move(_PantSprite);

			_AnimationKeyFrames.push_back(_AnimationKeyFrame);

			std::string _ClipName = GetStringPantsType(static_cast<ePantType>(i)) + std::string(1, _szDirection[j]) + std::string("_IDLE");
			__PartAnimator->AddClip(_ClipName, AnimationClip::Create(_AnimationKeyFrames));
			_AnimationKeyFrames.clear();
		}

		// 백터를 다시 사용하기 위한 클리어
		_AnimationKeyFrames.clear();


		const int _iStartIndexs[] = { 0, 1, 0, 2 };
		// 이동
		for (auto i = 0; i < ePantType::PANT_COUNT; ++i)
		{
			std::vector<FAnimationKeyframe> _AnimationKeyFrames;
			_AnimationKeyFrames.clear();

			for (auto j = 0; j < ARRAY_LENGTH(_szDirection); ++j)
			{
				const int _iStartIndexs[] = { 0, 1, 0, 2 };

				for (int k = 0; k < ARRAY_LENGTH(_iStartIndexs); ++k)
				{
					FAnimationFrame _AnimaionFrame;
					ZeroMemory(&_AnimaionFrame, sizeof(FAnimationFrame));

					_AnimaionFrame.__Duration = 1 / __AnimationRunSpeed;
					_AnimaionFrame.__OriginalSize = FVector2D(_iWidth, _iHeight);
					_AnimaionFrame.__Pivot = FVector2D(0.5f, 0.5f);

					int _iYIndex = j > 1 ? j - 1 : j;

					const long _X = _iStartIndexs[k] * _iWidth, _Y = _iYIndex * _iHeight;
					_AnimaionFrame.__Source = RECT(_X, _Y, _X + _iWidth, _Y + _iHeight);

					auto _PantSprite = Sprite::Create(_Texture, _AnimaionFrame, _szDirection[j] == 'L');

					FAnimationKeyframe _AnimationKeyFrame;
					_AnimationKeyFrame.__Duration = _AnimaionFrame.__Duration;
					_AnimationKeyFrame.__Sprite = std::move(_PantSprite);

					_AnimationKeyFrames.push_back(_AnimationKeyFrame);
				}

				std::string _ClipName = GetStringPantsType(static_cast<ePantType>(i)) + std::string(1, _szDirection[j]) + std::string("_RUN");
				__PartAnimator->AddClip(_ClipName, AnimationClip::Create(_AnimationKeyFrames));
				_AnimationKeyFrames.clear();
			}
		}
	}
}

void APlayerPants::Tick_Part(float _DetlaTime)
{
	APlayer* _Player = dynamic_cast<APlayer*>(__Owner);

	if (_Player == nullptr)
		return;

	APlayer::eState _ePlayerState = _Player->GetState();
}

void APlayerPants::Play(std::string _PlayName)
{
	std::string _AniPlayName = GetStringPantsType(__ePantType) + _PlayName;

	__PartAnimator->Play(_AniPlayName);
}

std::string APlayerPants::GetStringPantsType(ePantType _ePantType)
{
	std::string _stdPantsName;

	switch (_ePantType)
	{
	case ePantType::PANT_DEFAULT:
		_stdPantsName = std::string("DEFAULT_");
		break;
	}

	return _stdPantsName;
}