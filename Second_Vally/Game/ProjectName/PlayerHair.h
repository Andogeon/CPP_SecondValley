#pragma once

#include "AnimationPart.h"
#include "Player.h"

enum eHairType
{
	DEFAULT, GALEUMA, POMADE,
	AFRO, WOLF, SIDESWEEP,
	MULLET, CROPHAIR, SPIKY,
	MOHAWK, MESSY, TWINTAIL,  
	BOB, QUIFF, BUZZ, SHAG,
	HAIR_COUNT
};

class APlayerHair final : public AAnimationPart
{
private:
	APlayerHair() = default;

public:
	APlayerHair(ACharacter* _Character, class APlayerBody* _PlayerBody);
	virtual ~APlayerHair() = default;

public:
	virtual void	LoadAnimation(std::shared_ptr<class Texture> _Texture) override;
	virtual void	Tick_Part(float _DetlaTime) override;
	virtual void	Play(std::string _PlayName) override;

public:
	eHairType		GetHairType() const { return __eHairType; }
	void			SetHairType(eHairType _eHairType) { __eHairType = _eHairType; }
	void			CreateHairColorTexture(class Texture* _ColorTexture);

private:
	std::string		GetStringHairType(eHairType _eHairTpye);
	std::string		GetStringDireciton(std::string _PlayName);

private:
	eHairType				__eHairType = eHairType::SHAG;
	std::vector<COLORREF>	__vecHairColors;

private:
	class APlayerBody*		__PlayerBody = nullptr;
};

