#pragma once

#include "AnimationPart.h"

class APlayerHand final : public AAnimationPart
{
private:
	APlayerHand() = default;

public:
	APlayerHand(ACharacter* _Character);
	virtual ~APlayerHand() = default;

public:
	virtual void LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void Tick_Part(float _DetlaTime) override;
	virtual void Play(std::string _PlayName) override;

private:
	float _TimeAcc = 0.0f;
};

