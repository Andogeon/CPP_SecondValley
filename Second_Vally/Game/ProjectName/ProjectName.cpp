#include "pch.h"
#include "ProjectName.h"

#include "Player.h"
#include "UE/CameraComponent.h"
#include "UE/Collider.h"
#include "UE/LevelEngineSystem.h"
#include "UE/CollisionEngineSystem.h"
#include "MainCamera.h"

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
			
			AMainCamera* _MainCamera = _Level.SpawnActor<AMainCamera>(EActorGroup::Effect);
			GProjectPlayer = _Level.SpawnActor<APlayer>(EActorGroup::Player);
			_MainCamera->SetCameraTarget(GProjectPlayer);

			return nullptr != GProjectPlayer;
		});

	return MainLevel != nullptr && LevelManager->OpenLevel(TEXT("MainLevel"));
}

void DeinitializeProject()
{
	GProjectPlayer = nullptr;
}

APlayer* GetProjectPlayer()
{
	return GProjectPlayer;
}