#include "pch.h"
#include "PlayCloneContext.h"
#include "Character.h"

ACharacter::ACharacter()
{
}

ACharacter::~ACharacter()
{
}

void ACharacter::Tick(float _DeltaTime)
{
}

void ACharacter::TG_PostUpdateWork(float _DeltaTime)
{
}

void ACharacter::Render()
{
}

std::unique_ptr<AActor> ACharacter::CreatePlayInstance() const
{
    return nullptr;
}

void ACharacter::CopyPlayStateTo(AActor& _Target, FPlayCloneContext& _Context) const
{
    APawn::CopyPlayStateTo(_Target, _Context);
}
