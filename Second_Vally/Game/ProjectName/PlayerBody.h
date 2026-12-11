#pragma once

#include "AnimationPart.h"

class APlayerBody final : public AAnimationPart
{
private:
	APlayerBody() = default;

public:
	APlayerBody(ACharacter* _Character);
	virtual ~APlayerBody() = default;

public:
	virtual void LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void Tick_Part(float _DetlaTime) override;
	virtual void Play(std::string _PlayName) override;
};

