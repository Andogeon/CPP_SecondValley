#pragma once

#include "UE/Character.h"
#include "UE/define.h"

#include "AnimationPart.h"

class APlayer final : public ACharacter
{
	friend class ULevel;

public:
	enum eState
	{
		D_IDLE, D_RUN,

		U_IDLE, U_RUN,

		L_IDLE, L_RUN,

		R_IDLE, R_RUN
	};

private:
	APlayer();
	APlayer(const APlayer& _Source);

public:
	DECLARE_DUPLICATE(APlayer)
	virtual ~APlayer() override;

protected:
	virtual void		Tick(float _DeltaTime) override;
	virtual void		TG_PostUpdateWork(float _DeltaTime) override;
	virtual void		Render() override;

public:
	virtual void		OnCollisionEnter(UCollider* _Other) override;
	virtual void		OnCollisionStay(UCollider* _Other) override;
	virtual void		OnCollisionExit(UCollider* _Other) override;

public:
	std::unique_ptr<AActor> CreatePlayInstance() const override;
	void					CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const override;

public:
	APlayer::eState		GetState() { return __State; }
	std::string			GetStateString();
	
private:
	void				Initialize();
	void				InitializeAnimation();
	
private:
	void				Tick_Animator(float _DeltaTime);
	void				PlayAnimation();
	APlayer::eState		GetDirection_Idle();

private:
	std::array<std::unique_ptr<AAnimationPart>, PART_COUNT> __PlayerAniParts;

private:
	const float						__MoveSpeed = 300.0f;
	FVector							__AniDirection = FVector(0.0f, 0.0f, 0.0f);
	APlayer::eState					__State = eState::D_IDLE;
};



//#include "UE/Character.h"
//#include "UE/define.h"
//
//#include "AnimationPart.h"
//
//class APlayer final : public ACharacter
//{
//public:
//	enum eState
//	{
//		D_IDLE, D_RUN,
//
//		U_IDLE, U_RUN,
//
//		L_IDLE, L_RUN,
//
//		R_IDLE, R_RUN
//	};
//
//public:
//	APlayer();
//	virtual ~APlayer() override;
//
//protected:
//	virtual void		Tick(float _DeltaTime) override;
//	virtual void		TG_PostUpdateWork(float _DeltaTime) override;
//	virtual void		Render() override;
//
//public:
//	virtual void		OnCollisionEnter(UCollider* _Other) override;
//	virtual void		OnCollisionStay(UCollider* _Other) override;
//	virtual void		OnCollisionExit(UCollider* _Other) override;
//
//public:
//	APlayer::eState		GetState() { return __State; }
//	std::string			GetStateString();
//
//private:
//	void				Initialize();
//	void				InitializeAnimation();
//
//private:
//	void				Tick_Animator(float _DeltaTime);
//	void				PlayAnimation();
//	APlayer::eState		GetDirection_Idle();
//
//private:
//	std::array<std::unique_ptr<AAnimationPart>, PART_COUNT> __PlayerAniParts;
//
//private:
//	const float						__MoveSpeed = 300.0f;
//	FVector							__AniDirection = FVector(0.0f, 0.0f, 0.0f);
//	APlayer::eState					__State = eState::D_IDLE;
//};