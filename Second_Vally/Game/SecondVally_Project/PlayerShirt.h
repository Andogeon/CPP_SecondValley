#pragma once

enum eShirtType
{
	SHIRT_DEFAULT,
	SHIRT_COUNT
};

#include "AnimationPart.h"

class APlayerShirt : public AAnimationPart
{
private:
	APlayerShirt() = default;

public:
	APlayerShirt(class ACharacter* _Character, class AAnimationPart* _PlayerBody);
	virtual ~APlayerShirt() = default;

public:
	virtual void	LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void	Tick_Part(float _DetlaTime) override;
	virtual void	Play(std::string _PlayName) override;

private:
	std::string		GetStringShirtType(eShirtType _eShirType);

private:
	float			__AnimationSpeed = 7.0f;
	eShirtType		__eShirtType = eShirtType::SHIRT_DEFAULT;

private:
	class AAnimationPart* __PlayerBody = nullptr;
};