#pragma once

enum eHat_Type
{
	HAT_DEFAULT,
	HAT_COUNT,
	HAT_NONE
};

#include "AnimationPart.h"

class APlayerHat : public AAnimationPart
{
private:
	APlayerHat();

public:
	APlayerHat(class ACharacter* _Charater, class APlayerBody* _PlayerBody);
	virtual ~APlayerHat() = default;

public:
	virtual void		LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void		Tick_Part(float _DetlaTime) override;
	virtual void		Play(std::string _PlayName) override;

private:
	std::string			GetStringHatType(eHat_Type _eHatType);

private:
	eHat_Type			__eHatType = eHat_Type::HAT_DEFAULT;
	float				__AnimationSpeed = 7.0f;

private:
	class APlayerBody* __PlayerBody = nullptr;
};

