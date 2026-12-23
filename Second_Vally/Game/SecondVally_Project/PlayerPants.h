#pragma once

enum ePantType
{
	PANT_DEFAULT,
	PANT_COUNT
};

#include "AnimationPart.h"

class APlayerPants : public AAnimationPart
{
private:
	APlayerPants() = default;

public:
	APlayerPants(class ACharacter* _Character, class AAnimationPart* _PlayerBody);
	virtual ~APlayerPants() = default;

public:
	virtual void	LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void	Tick_Part(float _DetlaTime) override;
	virtual void	Play(std::string _PlayName) override;

private:
	std::string		GetStringPantsType(ePantType _ePantType);

private:
	float			__AnimationSpeed = 7.0f;
	float			__AnimationRunSpeed = 7.0f;
	ePantType		__ePantType = ePantType::PANT_DEFAULT;

private:
	class AAnimationPart* __PlayerBody = nullptr;
	std::vector<COLORREF> __vecPantColors;
};