#pragma once

#include "Define.h"
#include "UE/AnimationClip.h"
#include "UE/AnimationFrameBuilder.h"
#include "UE/Texture.h"
#include "AnimationCreator.h"

class AAnimationPart
{
private:
	AAnimationPart() = default;

public:
	AAnimationPart(class ACharacter* _Character);
	virtual ~AAnimationPart() = default;

public:
	virtual void LoadAnimation(std::shared_ptr<class Texture> _Texture) PURE;
	virtual void Tick_Part(float _DetlaTime) PURE;
	virtual void Play(std::string _PlayName) PURE;
	
protected:
	size_t		 PlayAniClip_FrameCount();

protected:
	class USpriteRendererComponent* __PartRenderer = nullptr;
	class UAnimatorComponent*		__PartAnimator = nullptr;
	class ACharacter*				__Owner = nullptr;
	AAnimationCreator				__AnimationCreator;
};



//#include "Define.h"
//#include "UE/AnimationClip.h"
//#include "UE/AnimationFrameBuilder.h"
//#include "UE/Texture.h"
//
//class AAnimationPart
//{
//private:
//	AAnimationPart() = default;
//
//public:
//	AAnimationPart(class ACharacter* _Character);
//	virtual ~AAnimationPart() = default;
//
//public:
//	virtual void LoadAnimation(std::shared_ptr<class Texture> _Texture) PURE;
//	virtual void Tick_Part(float _DetlaTime) PURE;
//	virtual void Play(std::string _PlayName) PURE;
//
//protected:
//	std::shared_ptr<const AnimationClip> CreateAnimationCilp(std::shared_ptr<Texture> _Texture, AnimationFrames::FGridSettings _Grid,
//		FVector2D _Pivot, int _GridOffset = 0, bool _bFlipX = false);
//
//	size_t		 PlayAniClip_FrameCount();
//
//protected:
//	class USpriteRendererComponent* __PartRenderer = nullptr;
//	class UAnimatorComponent* __PartAnimator = nullptr;
//	class ACharacter* __Owner = nullptr;
//	class AAnimationCreator			__AnimationCreator;
//
//private:
//	float							__TimeAcc;
//};