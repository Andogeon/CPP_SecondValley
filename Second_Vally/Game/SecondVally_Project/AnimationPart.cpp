#include "pch.h"
#include "Player.h"
#include "AnimationPart.h"

#include "UE/Character.h"
#include "UE/AnimatorComponent.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"

AAnimationPart::AAnimationPart(ACharacter* _Character)
	:__Owner(_Character)
{
	__PartAnimator = __Owner->AddComponent<UAnimatorComponent>();
	__PartRenderer = __Owner->AddComponent<USpriteRendererComponent>();

	__PartAnimator->SetRenderer(__PartRenderer);
}

size_t AAnimationPart::PlayAniClip_FrameCount()
{
	return __PartAnimator->GetFrameIndex();
}

std::string AAnimationPart::GetStringDireciton(std::string _PlayName)
{
	return _PlayName.substr(0, 1);
}