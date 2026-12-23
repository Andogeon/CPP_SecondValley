#include "pch.h"
#include "PlayerBody.h"

#include "UE/AnimationClip.h"
#include "UE/AnimatorComponent.h"
#include "UE/AnimationFrameBuilder.h"
#include "UE/SpriteRendererComponent.h"
#include "UE/Sprite.h"

#include "PlayerShirt.h"
#include "PlayerPants.h"
#include "PlayerHat.h"
#include "PlayerAcce.h"

APlayerBody::APlayerBody(ACharacter* _Character)
	:AAnimationPart(_Character)
{
	__PartRenderer->SetPixelScale(4.5f);
	__PartRenderer->SetSortingOrder(5);
}

void APlayerBody::LoadAnimation(std::shared_ptr<class Texture> _Texture)
{
	AnimationFrames::FGridSettings Grid;
	ZeroMemory(&Grid, sizeof(AnimationFrames::FGridSettings));
	Grid.CellWidth = 16; Grid.CellHeight = 33;

	char _szDirection[] = { 'D', 'L', 'R', 'U' };

	// 대기
	for (auto i = 0; i < sizeof(_szDirection) / sizeof(char); ++i)
	{
		int _iIndex = i <= 1 ? i : i - 1;

		Grid.FrameCount = 1, Grid.FPS = 1;
		auto _IdleClip = __AnimationCreator.CreateRowAnimationCilp(_Texture, Grid, FVector2D(0.5f, 0.5f), _iIndex, _szDirection[i] == 'L');
		__PartAnimator->AddClip(std::string(1, _szDirection[i]) + "_IDLE", _IdleClip);
	}

	// 이동
	const int _SpriteWidth = 16, _SpriteHeight = 33;

	for (auto i = 0; i < sizeof(_szDirection) / sizeof(char); ++i)
	{
		int iStartIndex[4] = { 0, 1, 0, 2 };

		std::vector<FAnimationKeyframe> _AniKeyFrames;
		_AniKeyFrames.clear();

		for (auto j = 0; j < 4; ++j)
		{
			FAnimationFrame _AniFrame;
			ZeroMemory(&_AniFrame, sizeof(FAnimationFrame));

			const int _iYIndex = i <= 1 ? i : i - 1;

			_AniFrame.__Duration = 1.0f / 7.0f;
			_AniFrame.__Pivot = FVector2D(0.5f, 0.5f);
			_AniFrame.__OriginalSize = FVector2D(_SpriteWidth, _SpriteHeight);

			const long X = iStartIndex[j] * _SpriteWidth, Y = _iYIndex * _SpriteHeight;
			_AniFrame.__Source = RECT(X, Y, X + _SpriteWidth, Y + _SpriteHeight);

			auto _RunSprite = Sprite::Create(_Texture, _AniFrame, _szDirection[i] == 'L');

			FAnimationKeyframe _AniKeyFrame;
			_AniKeyFrame.__Duration = _AniFrame.__Duration;
			_AniKeyFrame.__Sprite = std::move(_RunSprite);
			_AniKeyFrames.push_back(_AniKeyFrame);
		}
		
		auto _RunAniClip = AnimationClip::Create(_AniKeyFrames);
		__PartAnimator->AddClip(std::string(1, _szDirection[i]) + "_RUN", _RunAniClip);
	}

	LoadBodyItemsAnimation();
}

void APlayerBody::Tick_Part(float _DetlaTime)
{
	for (auto i = 0; i < ARRAY_LENGTH(__ItemParts); ++i)
		__ItemParts[i]->Tick_Part(_DetlaTime);
}

void APlayerBody::Play(std::string _PlayName)
{
	if (__PartAnimator == nullptr || _PlayName.empty())
		return;

	__PartAnimator->Play(_PlayName);

	for (auto i = 0; i < ARRAY_LENGTH(__ItemParts); ++i)
		__ItemParts[i]->Play(_PlayName);
}

void APlayerBody::LoadBodyItemsAnimation()
{
	auto _ShirtTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/shirts"));
	auto _PantTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/pants"));
	auto _HatTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/hats"));
	auto _AccessoriesTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/accessories"));

	__ItemParts[eItemParts::SHIRT] = std::make_unique<APlayerShirt>(__Owner, this);
	__ItemParts[eItemParts::HAT] = std::make_unique<APlayerHat>(__Owner, this);
	__ItemParts[eItemParts::PANT] = std::make_unique<APlayerPants>(__Owner, this);
	__ItemParts[eItemParts::ACCESS] = std::make_unique<APlayerAcce>(__Owner, this);
	
	__ItemParts[eItemParts::SHIRT]->LoadAnimation(_ShirtTexture);
	__ItemParts[eItemParts::PANT]->LoadAnimation(_PantTexture);
	__ItemParts[eItemParts::HAT]->LoadAnimation(_HatTexture);
	__ItemParts[eItemParts::ACCESS]->LoadAnimation(_AccessoriesTexture);
}