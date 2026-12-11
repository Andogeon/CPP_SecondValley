#include "pch.h"
#include "Player.h"
#include "AnimationPart.h"

#include "UE/Character.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"

AAnimationPart::AAnimationPart(ACharacter* _Character)
	:__Owner(_Character), __TimeAcc(0.0f)
{
	__PartAnimator = __Owner->AddComponent<UAnimatorComponent>();
	__PartRenderer = __Owner->AddComponent<USpriteRendererComponent>();

	__PartAnimator->SetRenderer(__PartRenderer);
}

std::shared_ptr<const AnimationClip> AAnimationPart::CreateAnimationCilp(std::shared_ptr<Texture> _AniTexture, AnimationFrames::FGridSettings _Grid,
	FVector2D _Pivot, int _GridOffset, bool _bFlipX)
{
	std::string _StrErrorMessage;
	std::vector<FAnimationFrame> _Frames;

	if (!AnimationFrames::BuildGrid(_AniTexture->GetWidth(), _AniTexture->GetHeight(), _Grid, _Frames, _StrErrorMessage))
		return nullptr;

	for (auto& Frame : _Frames)
	{
		Frame.__Pivot = _Pivot;

		for (int i = 0; i < _GridOffset; ++i)
		{
			Frame.__Source.top += _Grid.CellHeight;
			Frame.__Source.bottom += _Grid.CellHeight;
		}
	}

	if (!_bFlipX)
		return AnimationClip::FromFrames(_AniTexture, _Frames);

	std::vector<FAnimationKeyframe> _AniKeyFrame;

	for (auto& Frame : _Frames)
	{
		FAnimationKeyframe _KeyFrame;

		auto _Image = Sprite::Create(_AniTexture, Frame, _bFlipX);

		if (_Image == nullptr)
			continue;

		_KeyFrame.__Duration = Frame.__Duration;
		_KeyFrame.__Sprite = std::move(_Image);

		_AniKeyFrame.push_back(_KeyFrame);
	}

	return AnimationClip::Create(_AniKeyFrame);
}

size_t AAnimationPart::PlayAniClip_FrameCount()
{
	size_t _iFrameCount = __PartAnimator->GetPlayingClip()->SampleFrameIndex(__TimeAcc);

	if (__TimeAcc >= __PartAnimator->GetPlayingClip()->GetDuration())
		__TimeAcc = 0.0f;

	return _iFrameCount;
}
