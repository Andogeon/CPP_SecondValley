#pragma once

#include "CombatCharacter.h"
#include <string>
#include <cstdint>

class UAnimatorComponent;
class USpriteRendererComponent;
class AEnemy;

class AAnimatedLink final : public ACombatCharacter
{
    friend class ULevel;

private:
    AAnimatedLink();

public:
    bool Configure(bool _Trimmed, const std::string& _Direction, bool _Controlled = false);
    void Tick(float _DeltaTime) override;
    void Render() override;

protected:
    void EndPlay() override;

private:
    enum class EAction { Idle, Walk, Slash, Charge, Spin, Roll, Shield, Interact, Lift, Carry, Throw, Jump, Fall };
    bool SelectAtlas(bool _Trimmed);
    AEnemy* GetCarriedEnemy() const;
    bool BeginLift();
    void ReleaseCarriedEnemy(bool _Throw);
    void UpdateCarryPose();
    bool UpdateCarry(const FVector2D& _Movement, float _DeltaTime);
    void StartJump(const FVector2D& _Movement);
    void UpdateJump(const FVector2D& _Movement, float _DeltaTime);
    void ResolveJumpLanding();
    bool CheckPit();
    bool UpdateFall();
    void ResetTransientState();
    bool BuildActions();
    void UpdateControls(float _DeltaTime);
    void UpdateProjectile(float _DeltaTime);
    bool UpdateInteraction(const FVector2D& _Movement, float _DeltaTime);
    AEnemy* FindInteractionTarget() const;
    void StopInteraction();
    bool CanMove(const FVector2D& _Position, const AEnemy* _Ignore = nullptr) const;
    bool CanMoveEnemy(const AEnemy& _Enemy, const FVector2D& _Position) const;
    void Move(const FVector2D& _Delta);
    void Face(const FVector2D& _Direction);
    FVector2D Facing() const;
    FVector2D BodyPosition() const;
    std::string ActionName(const std::string& _Action) const;
    void Play(const std::string& _Action, bool _Repeat = true, bool _Restart = false);
    UAnimatorComponent* __Animator = nullptr;
    USpriteRendererComponent* __SpriteRenderer = nullptr;
    AEnemy* __InteractionTarget = nullptr;
    AEnemy* __CarriedEnemy = nullptr;
    uint64_t __CarriedColliderID = 0;
    FVector2D __LiftStart = {};
    FVector2D __RespawnPosition = {};
    FVector2D __JumpStart = {};
    double __Height = 0.0;
    float __ActionTime = 0.0f;
    bool __JumpEquipped = false;
    uint64_t __InteractionColliderID = 0;
    std::string __Direction = "down";
    bool __Trimmed = false;
    bool __Controlled = false;
    EAction __Action = EAction::Idle;
    FVector2D __RollDirection = { 0.0, 1.0 };
    float __RollRemaining = 0.0f;
    float __SwordHeldTime = 0.0f;
    static constexpr float __SwordChargeDuration = 1.0f;
};
