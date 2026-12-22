#pragma once

typedef struct __tagActorPart
{
	class USpriteRendererComponent* __PartRenderer = nullptr;
	class UAnimatorComponent*		__PartAnimator = nullptr;
}ACTORPART;