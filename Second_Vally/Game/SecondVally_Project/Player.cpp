#include "pch.h"
#include "Player.h"
#include "PlayerBody.h"
#include "PlayerHand.h"
#include "PlayerHair.h"

APlayer::APlayer()
{
	Initialize();

	InitializeAnimation();
}

APlayer::APlayer(const APlayer& _Source)
{
}

std::unique_ptr<AActor> APlayer::CreatePlayInstance() const
{
	return std::unique_ptr<AActor>(new APlayer());
}

void APlayer::CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const
{
}

APlayer::~APlayer()
{
}

void APlayer::Tick(float _DeltaTime)
{
	APlayer::eState _PlayerState = GetDirection_Idle();

	FVector _Position = GetTransform()->GetPosition();

	if (KEY_REPEAT(EKey::Up))
	{
		__AniDirection = FVector(0.0f, -1.0f, 0.0f);
		_Position = _Position + __AniDirection * __MoveSpeed * _DeltaTime;
		_PlayerState = APlayer::eState::U_RUN;
	}

	if (KEY_REPEAT(EKey::Down))
	{
		__AniDirection = FVector(0.0f, 1.0f, 0.0f);
		_Position = _Position + __AniDirection * __MoveSpeed * _DeltaTime;
		_PlayerState = APlayer::eState::D_RUN;
	}

	if (KEY_REPEAT(EKey::Left))
	{
		__AniDirection = FVector(-1.0f, 0.0f, 0.0f);
		_Position = _Position + __AniDirection * __MoveSpeed * _DeltaTime;
		_PlayerState = APlayer::eState::L_RUN;
	}

	if (KEY_REPEAT(EKey::Right))
	{
		__AniDirection = FVector(1.0f, 0.0f, 0.0f);
		_Position = _Position + __AniDirection * __MoveSpeed * _DeltaTime;
		_PlayerState = APlayer::eState::R_RUN;
	}

	__State = _PlayerState;

	GetTransform()->SetPosition(_Position);
	
	Tick_Animator(_DeltaTime);
	PlayAnimation();
}

void APlayer::TG_PostUpdateWork(float _DeltaTime)
{
}

// 각 엑터의 랜더링은 엑터에서 랜더를 직접적 호출이 아닌 스프라이트 랜더러를 통해 이미지를 그리고 있음
void APlayer::Render()
{
}

// 최초 충돌 
void APlayer::OnCollisionEnter(UCollider* _Other)
{
}

// 충돌이 지속되어 있을 경우..
void APlayer::OnCollisionStay(UCollider* _Other)
{
}

// 충돌에서 벗어난 경우
void APlayer::OnCollisionExit(UCollider* _Other)
{
}

// 플레이어 초기화를 진행하기 위한 함수
void APlayer::Initialize()
{
	UTransformComponent* _Transform = GetTransform();
	
	if (_Transform == nullptr)
		return;

	// 플레이어의 위치, 크기 설정
	_Transform->SetPosition2D(FVector2D(0.0f, 0.0f));
	_Transform->SetScale2D(FVector2D(1.0f, 1.0f));

	FVector _Scale = GetTransform()->GetScale();

	// 충돌체 크기 설정(X축의 크기가 없거나, Y축의 크기가 없다면 -> 어짜피 이미지가 보이지 않는데.. -> 충돌체를 만들 필요가 없음)
	if (_Scale.X > 0.0f && _Scale.Y > 0.0f)
		CreateDefaultSubobject<UCollider>()->SetScale(FVector2D(70.0f, 140.0f));
		
	// 몸체, 팔 애니메이션 부위를 조정하기 객체를 생성한다.
	__PlayerAniParts[ePART_TYPE::BODY] = std::make_unique<APlayerBody>(this);
	__PlayerAniParts[ePART_TYPE::HAND] = std::make_unique<APlayerHand>(this);
	__PlayerAniParts[ePART_TYPE::HAIR] = std::make_unique<APlayerHair>(this, dynamic_cast<APlayerBody*>(__PlayerAniParts[ePART_TYPE::BODY].get()));
}

void APlayer::InitializeAnimation()
{
	// 애니메이션의 적용할 텍스처를 불러온다.. -> 머테리얼을 통해 텍스처 생성이 아닌 다이렉트 경로로 텍스처를 만든다.
	std::shared_ptr<Texture> _FarmerTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/farmer_base"));
	std::shared_ptr<Texture> _HairTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/hairstyles"));
	std::shared_ptr<Texture> _HairColorTexture = ResourceEngineSystem::GetInstance()->LoadTexture(TEXT("Num/Characters/Farmer/skinColors"));

	std::string _StateString = GetStateString();

	for (int i = 0; i < PART_COUNT; ++i)
	{
		ePART_TYPE _ePartType = (ePART_TYPE)i;

		switch (_ePartType)
		{
		case ePART_TYPE::BODY:
		case ePART_TYPE::HAND:
			__PlayerAniParts[i]->LoadAnimation(_FarmerTexture);
			break;
		case ePART_TYPE::HAIR:
			APlayerHair* _PlayerHair = dynamic_cast<APlayerHair*>(__PlayerAniParts[i].get());
			_PlayerHair->CreateHairColorTexture(_HairColorTexture.get());
			_PlayerHair->LoadAnimation(_HairTexture);
			break;
		}

		__PlayerAniParts[i]->Play(_StateString);
	}
}

// 플레이어 상태 값에 따른 문자열 반환(애니메이션 플레이에서 사용됨)
std::string APlayer::GetStateString()
{
	std::string _StateString;

	switch (__State)
	{
	case APlayer::D_IDLE: _StateString = std::string("D_IDLE"); break;
	case APlayer::D_RUN: _StateString = std::string("D_RUN"); break;
	case APlayer::L_IDLE: _StateString = std::string("L_IDLE"); break;
	case APlayer::L_RUN: _StateString = std::string("L_RUN"); break;
	case APlayer::R_IDLE: _StateString = std::string("R_IDLE"); break;
	case APlayer::R_RUN: _StateString = std::string("R_RUN"); break;
	case APlayer::U_IDLE: _StateString = std::string("U_IDLE"); break;
	case APlayer::U_RUN: _StateString = std::string("U_RUN"); break;
	}

	return _StateString;
}

void APlayer::Tick_Animator(float _DeltaTime)
{
	for (int i = 0; i < PART_COUNT; ++i)
		__PlayerAniParts[i]->Tick_Part(_DeltaTime);
}

// 애니메이션 플레이 함수
void APlayer::PlayAnimation()
{
	std::string _StateString = GetStateString();

	for (int i = 0; i < PART_COUNT; ++i)
		__PlayerAniParts[i]->Play(_StateString);
}

APlayer::eState APlayer::GetDirection_Idle()
{
	APlayer::eState _State = D_IDLE;

	if(__AniDirection == FVector(0.0f, -1.0f, 0.0f))
		_State = U_IDLE;
	else if(__AniDirection == FVector(0.0f, 0.0f, 0.0f) || __AniDirection == FVector(0.0f, 1.0f, 0.0f))
		_State = D_IDLE;
	else if (__AniDirection == FVector(1.0f, 0.0f, 0.0f))
		_State = R_IDLE;
	else if (__AniDirection == FVector(-1.0f, 0.0f, 0.0f))
		_State = L_IDLE;

	return _State;
}
