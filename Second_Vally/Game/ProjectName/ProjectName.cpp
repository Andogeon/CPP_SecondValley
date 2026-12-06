#include "pch.h"
#include "ProjectName.h"

#include "Player.h"
#include "CameraRig.h"
#include "AnimatedLink.h"
#include "CustomizableFarmer.h"
#include "SpriteAnimationSample.h"
#include "AnimationPit.h"
#include "UE/CameraComponent.h"
#include "UE/Collider.h"
#include "Enemy.h"
#include "StageBoss.h"
#include "EnemySpawner.h"
#include "FormationSpawner.h"
#include "UE/LevelEngineSystem.h"
#include "UE/CollisionEngineSystem.h"

#include <array>
#include <random>
#include <vector>

namespace
{
	APlayer* GProjectPlayer = nullptr;

	void ConfigureCollisionChannels()
	{
		auto* Collision = CollisionEngineSystem::GetInstance();
		Collision->InspectionOff();
		Collision->RequestInspection(EActorGroup::Player, EActorGroup::Monster);
		Collision->RequestInspection(EActorGroup::Player, EActorGroup::ProjectileEnemy);
		Collision->RequestInspection(EActorGroup::Monster, EActorGroup::ProjectilePlayer);
	}
}

bool InitializeProject()
{
	LevelEngineSystem* LevelManager = LevelEngineSystem::GetInstance();
	
	if (nullptr == LevelManager)
		return false;

	ULevel* MainLevel = LevelManager->CreateLevel(TEXT("MainLevel"), [](ULevel& _Level)
		{
			ConfigureCollisionChannels();
			
			GProjectPlayer = _Level.SpawnActor<APlayer>(EActorGroup::Player);
			
			if (nullptr != GProjectPlayer)
				GProjectPlayer->GetTransform()->SetPosition2D({ 480.0f, 540.0f });

			return nullptr != GProjectPlayer;
		});

	return MainLevel != nullptr;
}

void DeinitializeProject()
{
	GProjectPlayer = nullptr;
}

APlayer* GetProjectPlayer()
{
	return GProjectPlayer;
}




//#include "pch.h"
//#include "ProjectName.h"
//
//#include "Player.h"
//#include "CameraRig.h"
//#include "AnimatedLink.h"
//#include "CustomizableFarmer.h"
//#include "SpriteAnimationSample.h"
//#include "AnimationPit.h"
//#include "UE/CameraComponent.h"
//#include "UE/Collider.h"
//#include "Enemy.h"
//#include "StageBoss.h"
//#include "EnemySpawner.h"
//#include "FormationSpawner.h"
//#include "UE/LevelEngineSystem.h"
//#include "UE/CollisionEngineSystem.h"
//
//#include <array>
//#include <random>
//#include <vector>
//
//namespace
//{
//    APlayer* GProjectPlayer = nullptr;
//
//    void ConfigureCollisionChannels()
//    {
//        auto* Collision = CollisionEngineSystem::GetInstance();
//        Collision->InspectionOff();
//        Collision->RequestInspection(EActorGroup::Player, EActorGroup::Monster);
//        Collision->RequestInspection(EActorGroup::Player, EActorGroup::ProjectileEnemy);
//        Collision->RequestInspection(EActorGroup::Monster, EActorGroup::ProjectilePlayer);
//    }
//}
//
//bool InitializeProject()
//{
//    LevelEngineSystem* LevelManager = LevelEngineSystem::GetInstance();
//    if (nullptr == LevelManager)
//        return false;
//
//    ULevel* MainLevel = LevelManager->CreateLevel(
//        TEXT("MainLevel"),
//        [](ULevel& _Level)
//        {
//            ConfigureCollisionChannels();
//            GProjectPlayer = _Level.SpawnActor<APlayer>(EActorGroup::Player);
//            if (nullptr != GProjectPlayer)
//                GProjectPlayer->GetTransform()->SetPosition2D({ 480.0f, 540.0f });
//            _Level.SpawnActor<ACameraRig>(EActorGroup::Effect)->SetTarget(GProjectPlayer);
//
//            if (GProjectPlayer != nullptr)
//            {
//                AStageBoss* Boss = _Level.SpawnActor<AStageBoss>(EActorGroup::Monster, GProjectPlayer->GetTransform()->GetScale2D());
//                Boss->GetTransform()->SetPosition2D({ 960.0, 450.0 });
//            }
//
//            for (int EnemyIndex = 0; EnemyIndex < 3; ++EnemyIndex)
//            {
//                AEnemy* Enemy = _Level.SpawnActor<AEnemy>(EActorGroup::Monster);
//                Enemy->GetTransform()->SetPosition2D({ 480.0f + 480.0f * EnemyIndex, 270.0f });
//            }
//
//            return nullptr != GProjectPlayer;
//        });
//
//    if (nullptr == MainLevel)
//        return false;
//
//    ULevel* SecondLevel = LevelManager->CreateLevel(
//        TEXT("SecondLevel"),
//        [](ULevel& _Level)
//        {
//            ConfigureCollisionChannels();
//            GProjectPlayer = _Level.SpawnActor<APlayer>(EActorGroup::Player);
//            if (nullptr != GProjectPlayer)
//                GProjectPlayer->GetTransform()->SetPosition2D({ 1440.0f, 540.0f });
//            _Level.SpawnActor<ACameraRig>(EActorGroup::Effect)->SetTarget(GProjectPlayer);
//
//            if (GProjectPlayer != nullptr)
//            {
//                AStageBoss* Boss = _Level.SpawnActor<AStageBoss>(EActorGroup::Monster, GProjectPlayer->GetTransform()->GetScale2D());
//                Boss->GetTransform()->SetPosition2D({ 960.0, 450.0 });
//                Boss->StartRandomMovement();
//            }
//
//            _Level.SpawnActor<AEnemySpawner>(EActorGroup::Default);
//
//            return nullptr != GProjectPlayer;
//        });
//
//    if (nullptr == SecondLevel)
//        return false;
//
//    ULevel* Level3 = LevelManager->CreateLevel(
//        TEXT("Level3"),
//        [](ULevel& _Level)
//        {
//            ConfigureCollisionChannels();
//            GProjectPlayer = _Level.SpawnActor<APlayer>(EActorGroup::Player);
//            if (GProjectPlayer != nullptr)
//                GProjectPlayer->GetTransform()->SetPosition2D({ 960.0f, 850.0f });
//            _Level.SpawnActor<ACameraRig>(EActorGroup::Effect)->SetTarget(GProjectPlayer);
//
//            _Level.SpawnActor<AFormationSpawner>(EActorGroup::Default);
//            return GProjectPlayer != nullptr;
//        });
//    if (Level3 == nullptr)
//        return false;
//
//    ULevel* AnimationLevel = LevelManager->CreateLevel(
//        TEXT("AnimationLevel"),
//        [](ULevel& _Level)
//        {
//            GProjectPlayer = nullptr;
//            CollisionEngineSystem::GetInstance()->InspectionOff();
//            CollisionEngineSystem::GetInstance()->RequestInspection(EActorGroup::Monster, EActorGroup::ProjectilePlayer);
//            auto* Player = _Level.SpawnActor<AAnimatedLink>(EActorGroup::Player);
//            Player->GetTransform()->SetPosition2D({ 960.0, 760.0 });
//            if (!Player->Configure(false, "down", true)) return false;
//            auto* Camera = _Level.SpawnActor<ACameraRig>(EActorGroup::Effect);
//            Camera->SetTarget(Player);
//            Camera->GetCamera()->SetBackgroundColor(RGB(28, 34, 45));
//            const char* Directions[] = { "up", "down", "left", "right" };
//            for (int Row = 0; Row < 2; ++Row)
//                for (int Column = 0; Column < 4; ++Column)
//                {
//                    auto* Sample = _Level.SpawnActor<AAnimatedLink>(EActorGroup::Default);
//                    Sample->GetTransform()->SetPosition2D({ (Column < 2 ? 480.0 + Column * 240.0 : 1200.0 + (Column - 2) * 240.0), 480.0 + Row * 170.0 });
//                    if (!Sample->Configure(Row != 0, Directions[Column])) return false;
//                }
//            _Level.SpawnActor<AAnimationPit>(EActorGroup::Default);
//            for (const FVector2D Position : { FVector2D(760.0, 900.0), FVector2D(960.0, 900.0), FVector2D(1160.0, 900.0) })
//            {
//                auto* Enemy = _Level.SpawnActor<AEnemy>(EActorGroup::Monster);
//                Enemy->GetTransform()->SetPosition2D(Position);
//                Enemy->GetTransform()->SetScale2D({ 72.0, 72.0 });
//                Enemy->GetComponent<UCollider>()->SetUseActorScale(true);
//                Enemy->SetInteractionEnabled(true);
//            }
//            return true;
//        });
//    if (!AnimationLevel) return false;
//    ULevel* FarmerLevel = LevelManager->CreateLevel(TEXT("FarmerLevel"), [](ULevel& _Level)
//        {
//            GProjectPlayer = nullptr;
//            CollisionEngineSystem::GetInstance()->InspectionOff();
//            auto* Player = _Level.SpawnActor<ACustomizableFarmer>(EActorGroup::Player);
//            Player->GetTransform()->SetPosition2D({ 960.0, 730.0 });
//            if (!Player->Configure(true)) return false;
//            auto* OutfitSample = _Level.SpawnActor<ACustomizableFarmer>(EActorGroup::Default);
//            OutfitSample->GetTransform()->SetPosition2D({ 1260.0, 730.0 });
//            if (!OutfitSample->Configure(false) || !OutfitSample->SetAppearance(2, 1, 1, 2, 1)) return false;
//            auto* Camera = _Level.SpawnActor<ACameraRig>(EActorGroup::Effect);
//            Camera->SetTarget(Player);
//            Camera->GetCamera()->SetBackgroundColor(RGB(28, 34, 45));
//            // The first four rows are down/right/up/left. Idle art may be shared across directions.
//            const std::array<std::vector<int>, 4> WalkDirections{ {
//                { 0,1,2,3 }, { 4,5,6,7 }, { 8,9,10,11 }, { 12,13,14,15 }
//            } };
//            const auto SharedDirections = [](std::vector<int> _Frames)
//                {
//                    return std::array<std::vector<int>, 4>{ _Frames, _Frames, _Frames, _Frames };
//                };
//            const FSampleWanderAnimation Abigail{
//                SharedDirections({ 16,16,17,17,18,18,19,19 }), WalkDirections, 0.1, 0.15 };
//            const FSampleWanderAnimation Sam{
//                SharedDirections({ 20,20,20,21,21,21,22,22,22,23,23,23 }), WalkDirections, 0.1, 0.15 };
//            const FSampleWanderAnimation Chicken{
//                std::array<std::vector<int>, 4>{{ { 0 }, { 4 }, { 8 }, { 12 } }}, WalkDirections, 0.1, 0.13 };
//            // Bat has no four-direction artwork. Frame 4 rests; frames 0..3 fly, all with 16x24 cells.
//            const FSampleWanderAnimation Bat{
//                SharedDirections({ 4 }), SharedDirections({ 0,1,2,3 }), 0.1, 0.09 };
//            const auto WanderSample = [&](const FVector2D& _Position, const FString& _Texture,
//                int _Width, int _Height, const FSampleWanderAnimation& _Animation,
//                const wchar_t* _Label, const wchar_t* _IdleLabel)
//                {
//                    auto* Actor = _Level.SpawnActor<ASpriteAnimationSample>(EActorGroup::Default);
//                    Actor->GetTransform()->SetPosition2D(_Position);
//                    return Actor->ConfigureWander(_Texture, _Width, _Height, _Animation, 4.0, _Label, _IdleLabel);
//                };
//            return WanderSample({ 510.0, 430.0 }, TEXT("Num/Characters/Abigail"), 16, 32,
//                Abigail, TEXT("Abigail"), TEXT("플루트 연주")) &&
//                WanderSample({ 810.0, 430.0 }, TEXT("Num/Characters/Sam"), 16, 32,
//                    Sam, TEXT("Sam"), TEXT("기타 연주")) &&
//                WanderSample({ 1110.0, 430.0 }, TEXT("Num/Animals/White Chicken"), 16, 16,
//                    Chicken, TEXT("Chicken"), TEXT("대기")) &&
//                WanderSample({ 1410.0, 430.0 }, TEXT("Num/Characters/Monsters/Bat"), 16, 24,
//                    Bat, TEXT("Bat"), TEXT("날개 접기"));
//        });
//    return FarmerLevel != nullptr && LevelManager->OpenLevel(TEXT("FarmerLevel"));
//}
//
//void DeinitializeProject()
//{
//    GProjectPlayer = nullptr;
//}
//
//APlayer* GetProjectPlayer()
//{
//    return GProjectPlayer;
//}