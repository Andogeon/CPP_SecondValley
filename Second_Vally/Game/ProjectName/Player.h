#pragma once

#include "UE/Character.h"
#include "UE/define.h"

class APlayer final : public ACharacter
{
public:
	APlayer();
	virtual ~APlayer() override = default;

protected:
	virtual void Tick(float _DeltaTime) override;
	virtual void TG_PostUpdateWork(float _DeltaTime) override;
	virtual void Render() override;

public:
	virtual void OnCollisionEnter(UCollider* _Other) override;
	virtual void OnCollisionStay(UCollider* _Other) override;
	virtual void OnCollisionExit(UCollider* _Other) override;

private:
	const float  __MoveSpeed = 300.0f;
};





//#pragma once
//
//#include "CombatCharacter.h"
//#include "UE/define.h"
//
//
//
//class UAnimatorComponent;
//class USpriteRendererComponent;
//
//class APlayer final : public ACombatCharacter
//{
//	friend class ULevel;
//
//private:
//	APlayer();
//
//public:
//	~APlayer() override = default;
//
//protected:
//	void Tick(float _DeltaTime) override;
//
//private:
//	void OpenNextLevel();
//	void UpdateChargeShot(float _DeltaTime);
//	void CreateBullet(float _ChargeRatio);
//	void UpdateChargingBullet(float _ChargeRatio);
//	void UpdateBodyRotation(float _DeltaTime);
//	void UpdateFlightAnimation(float _DeltaTime, float _Horizontal);
//	void UpdateAim(float _DeltaTime);
//	FVector2D GetAimDirection() const;
//	void Render() override;
//
//	UAnimatorComponent* __FlightAnimator = nullptr;
//	USpriteRendererComponent* __FlightRenderer = nullptr;
//	int __FlightBank = 3;
//	double __FlightBankTime = 0.0;
//
//	float __MoveSpeed = 300.0f;
//	static constexpr float __ChargeStartDelay = 0.5f;
//	static constexpr float __MaxChargeTime = 1.4f;
//	static constexpr float __MaxBulletScale = 30.0f;
//	static constexpr double __BodyRotateSpeed = 90.0;
//	float __AimTheta = 90.0f;
//	static constexpr float __AimRotateSpeed = 90.0f;
//};