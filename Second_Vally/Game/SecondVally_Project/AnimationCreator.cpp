#include "pch.h"
#include "AnimationCreator.h"

#include "UE/Texture.h"
#include "UE/Sprite.h"
#include "UE/AnimationClip.h"

// 가로 선상 이미지들로 애니메이션 클립 생성 함수
std::shared_ptr<const AnimationClip> AAnimationCreator::CreateRowAnimationCilp(std::shared_ptr<Texture> _AniTexture, AnimationFrames::FGridSettings _Grid,
	FVector2D _Pivot, int _GridOffset, bool _bFlipX)
{
	std::string _StrErrorMessage;
	std::vector<FAnimationFrame> _Frames;
	_Frames.clear();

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

	_Frames.clear();

	return AnimationClip::Create(_AniKeyFrame);	
}

// 가로 선상 이미지들로 애니메이션 클립 생성 함수 
// Overlord
std::shared_ptr<const class AnimationClip> AAnimationCreator::CreateRowAnimationCilp(std::shared_ptr<Texture> _Texture, std::vector<FAnimationFrame> _Frames, bool _bFlipX)
{
	if (!_bFlipX)
		return AnimationClip::FromFrames(_Texture, _Frames);
	else
	{
		std::vector<FAnimationKeyframe> _AniKeyFrame;

		for (auto& Frame : _Frames)
		{
			FAnimationKeyframe _KeyFrame;

			auto _Image = Sprite::Create(_Texture, Frame, _bFlipX);

			if (_Image == nullptr)
				continue;

			_KeyFrame.__Duration = Frame.__Duration;
			_KeyFrame.__Sprite = std::move(_Image);

			_AniKeyFrame.push_back(_KeyFrame);
		}

		_Frames.clear();

		return AnimationClip::Create(_AniKeyFrame);
	}
}

std::shared_ptr<const class AnimationClip> AAnimationCreator::CreateStripAnimationCilp(std::shared_ptr<Texture> _Texture, AnimationFrames::FStripSettings _Strip, FVector2D _Pivot, bool _bFlipX)
{
	std::string _StrErrorMessage;
	std::vector<FAnimationFrame> _Frames;
	_Frames.clear();

	if (!AnimationFrames::BuildStrip(_Texture->GetWidth(), _Texture->GetHeight(), _Strip, _Frames, _StrErrorMessage))
		return nullptr;

	for (auto& Frame : _Frames)
		Frame.__Pivot = _Pivot;

	if(!_bFlipX)
		return AnimationClip::FromFrames(_Texture, _Frames);
	else
	{
		std::vector<FAnimationKeyframe> _AniKeyFrame;

		for (auto& Frame : _Frames)
		{
			FAnimationKeyframe _KeyFrame;

			auto _Image = Sprite::Create(_Texture, Frame, _bFlipX);

			if (_Image == nullptr)
				continue;

			_KeyFrame.__Duration = Frame.__Duration;
			_KeyFrame.__Sprite = std::move(_Image);

			_AniKeyFrame.push_back(_KeyFrame);
		}

		_Frames.clear();

		return AnimationClip::Create(_AniKeyFrame);
	}
}

// 가로 축 애니메이션 프레임을 생성하기 위한 함수
std::vector<FAnimationFrame> AAnimationCreator::CreateRowAnimationFrames(std::shared_ptr<Texture> _Texture, AnimationFrames::FGridSettings _Grid, FVector2D _Pivot, 
	int _GridOffset)
{
	std::string _StrErrorMessage;
	std::vector<FAnimationFrame> _Frames;
	_Frames.clear();

	AnimationFrames::BuildGrid(_Texture->GetWidth(), _Texture->GetHeight(), _Grid, _Frames, _StrErrorMessage);

	for (auto& Frame : _Frames)
	{
		Frame.__Pivot = _Pivot;

		for (int i = 0; i < _GridOffset; ++i)
		{
			Frame.__Source.top += _Grid.CellHeight;
			Frame.__Source.bottom += _Grid.CellHeight;
		}
	}

	return _Frames;
}

// 2개의 프레임을 합치게 도와주는 함수
std::vector<FAnimationFrame> AAnimationCreator::MixFrames(std::vector<FAnimationFrame>& _LhsFrames, std::vector<FAnimationFrame>& _RhsFrames)
{
	std::vector<FAnimationFrame> _MixFrames;
	_MixFrames.insert(_MixFrames.end(), _LhsFrames.begin(), _LhsFrames.end());
	_MixFrames.insert(_MixFrames.end(), _RhsFrames.begin(), _RhsFrames.end());

	_LhsFrames.clear();
	_RhsFrames.clear();

	return _MixFrames;
}
