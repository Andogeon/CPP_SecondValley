#pragma once

#include "UE/AnimationFrameBuilder.h"

class AAnimationCreator
{
public:
	AAnimationCreator() = default;
	~AAnimationCreator() = default;

public:
	std::shared_ptr<const class AnimationClip> CreateRowAnimationCilp(std::shared_ptr<Texture> _Texture, AnimationFrames::FGridSettings _Grid,
		FVector2D _Pivot, int _GridOffset = 0, bool _bFlipX = false);

	std::shared_ptr<const class AnimationClip> CreateRowAnimationCilp(std::shared_ptr<Texture> _Texture, std::vector<FAnimationFrame> _Frames, bool _bFlipX = false);

	std::shared_ptr<const class AnimationClip> CreateStripAnimationCilp(std::shared_ptr<Texture> _Texture, AnimationFrames::FStripSettings _Strip, 
		FVector2D _Pivot, bool _bFlipX = false);

public:
	std::vector<FAnimationFrame> CreateRowAnimationFrames(std::shared_ptr<Texture> _Texture, AnimationFrames::FGridSettings _Grid, 
		FVector2D _Pivot, int _GridOffset = 0);
	std::vector<FAnimationFrame> MixFrames(std::vector<FAnimationFrame>& _LhsFrames, std::vector<FAnimationFrame>& _RhsFrames);
};

