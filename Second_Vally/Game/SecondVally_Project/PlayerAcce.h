#pragma once

enum eAcce_Type
{
	ACCE_DEFAULT,
	ACCE_COUNT,
	ACCE_NONE
};

#include "AnimationPart.h"

class APlayerAcce : public AAnimationPart
{
private:
	APlayerAcce();

public:
	APlayerAcce(class ACharacter* _Character, class APlayerBody* _PlayerBody);
	virtual ~APlayerAcce() = default;

public:
	virtual void	LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void	Tick_Part(float _DetlaTime) override;
	virtual void	Play(std::string _PlayName) override;

private:
	std::string		GetStringAcceType(eAcce_Type _eAcceType);

private:
	void			DefaultAccSetWorldPosition(class APlayer* _Player);

private:
	eAcce_Type		   __eAcceType = eAcce_Type::ACCE_NONE;

private:
	class APlayerBody* __PlayerBody = nullptr;
};