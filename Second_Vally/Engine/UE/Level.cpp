#include "pch.h"
#include "Level.h"
#include "EventEngineSystem.h"
#include "PlayCloneContext.h"
#include <typeinfo>
#include "CollisionEngineSystem.h"
#include "CameraEngineSystem.h"

#include <algorithm>
#include <stdexcept>
#include <typeinfo>

ULevel::ULevel(const FName& _LevelName)
    : UObject(_LevelName)
{
}

ULevel::~ULevel()
{
    Deactivate();
    ClearActors();
}

AActor* ULevel::Instantiate(const AActor& _Prototype, EActorGroup _Group)
{
    ToGroupIndex(_Group);
    if (__bClearingActors) return nullptr;
    std::unique_ptr<AActor> Actor(_Prototype.Duplicate());
    if (!Actor) return nullptr;
    if (typeid(*Actor) != typeid(_Prototype))
        throw std::logic_error("Actor Duplicate must preserve its concrete type.");
    return RegisterActor(std::move(Actor), _Group);
}

AActor* ULevel::RegisterActor(std::unique_ptr<AActor> _Actor, EActorGroup _Group)
{
    if (__bClearingActors) return nullptr;
    if (__bActive)
        return EventEngineSystem::GetInstance()->RequestCreateActor(*this, std::move(_Actor), _Group);
    return AddActorImmediate(std::move(_Actor), _Group);
}

AActor* ULevel::AddActorImmediate(std::unique_ptr<AActor> _Actor, EActorGroup _Group)
{
    if (!_Actor || __bClearingActors) return nullptr;
    const size_t GroupIndex = ToGroupIndex(_Group);
    AActor* Actor = _Actor.get();
    __ActorGroups[GroupIndex].push_back(std::move(_Actor));
    if (__bActive)
    {
        Actor->PreInitializeComponents();
        Actor->InitializeComponents();
        Actor->PostInitializeComponents();
        Actor->BeginPlay();
        Actor->BeginPlayComponents();
    }
    return Actor;
}

bool ULevel::ContainsActor(const AActor* _Actor) const
{
    for (const auto& Group : __ActorGroups)
        for (const auto& Actor : Group)
            if (Actor.get() == _Actor) return true;
    return false;
}

bool ULevel::DestroyActor(AActor* _Actor)
{
    return EventEngineSystem::GetInstance()->RequestDestroyActor(*this, _Actor);
}

std::unique_ptr<AActor> ULevel::ExtractActor(AActor* _Actor)
{
    if (!_Actor || __bClearingActors) return nullptr;
    for (auto& Group : __ActorGroups)
    {
        const auto Found = std::find_if(Group.begin(), Group.end(),
            [_Actor](const auto& _Owned) { return _Owned.get() == _Actor; });
        if (Found == Group.end()) continue;
        auto Actor = std::move(*Found);
        Group.erase(Found);
        Actor->SetEnabled(false);
        CollisionEngineSystem::GetInstance()->RemoveActor(Actor.get());
        if (__bActive) { Actor->EndPlayComponents(); Actor->EndPlay(); }
        Actor->Destroy();
        Actor->Destroyed();
        return Actor;
    }
    return nullptr;
}

void ULevel::ClearActors()
{
    if (__bClearingActors) return;
    __bClearingActors = true;
    ++*__EventLifetime;
    EventEngineSystem::GetInstance()->CancelLevelEvents(*this);
    auto Groups = std::move(__ActorGroups);
    __ActorGroups = {};
    for (auto& Group : Groups)
    {
        for (const auto& Actor : Group)
        {
            Actor->SetEnabled(false);
            CollisionEngineSystem::GetInstance()->RemoveActor(Actor.get());
            if (__bActive) { Actor->EndPlayComponents(); Actor->EndPlay(); }
            Actor->Destroy();
            Actor->Destroyed();
        }
    }
    Groups = {};
    __bClearingActors = false;
}

void ULevel::SetRuntimeObjectLoader(FRuntimeObjectLoader _Loader)
{
    __RuntimeObjectLoader = std::move(_Loader);
}

bool ULevel::LoadRuntimeObjects()
{
    if (!__RuntimeObjectLoader)
        return true;

    ClearActors();
    return __RuntimeObjectLoader(*this);
}

void ULevel::UnloadRuntimeObjects()
{
    Deactivate();
    ClearActors();
}

const std::vector<std::unique_ptr<AActor>>& ULevel::GetActors(EActorGroup _Group) const
{
    return __ActorGroups[ToGroupIndex(_Group)];
}

bool ULevel::IsActive() const
{
    return __bActive;
}

void ULevel::Tick(float _DeltaTime)
{
    if (!__bActive)
        return;

    for (const auto& ActorGroup : __ActorGroups)
    {
        for (const std::unique_ptr<AActor>& Actor : ActorGroup)
        {
            if (Actor->IsEnabled())
            {
                if (Actor->IsTickable() && Actor->IsGameplayTickEnabled()) Actor->Tick(_DeltaTime);
                Actor->TickComponents(_DeltaTime);
            }
        }
    }

}

void ULevel::TG_PostUpdateWork(float _DeltaTime)
{
    if (!__bActive)
        return;

    for (const auto& ActorGroup : __ActorGroups)
    {
        for (const std::unique_ptr<AActor>& Actor : ActorGroup)
        {
            if (Actor->IsEnabled() && Actor->IsTickable() && Actor->IsGameplayTickEnabled())
                Actor->TG_PostUpdateWork(_DeltaTime);
        }
    }
    for (const auto& ActorGroup : __ActorGroups)
        for (const auto& Actor : ActorGroup)
            if (Actor->IsEnabled()) Actor->LateUpdateComponents(_DeltaTime);
}

void ULevel::Render()
{
    if (!__bActive)
        return;

    // Sort a non-owning draw list only. Tick/collision and Actor ownership stay unchanged.
    std::vector<AActor*> RenderOrder;
    for (const auto& ActorGroup : __ActorGroups)
        for (const std::unique_ptr<AActor>& Actor : ActorGroup)
            if (Actor->IsEnabled() && Actor->IsRenderable() && GetRenderView().IncludesLayer(Actor->GetLayer()))
                RenderOrder.push_back(Actor.get());

    const FVector Axis = CameraEngineSystem::GetInstance()->GetTransparencySortAxis();
    std::stable_sort(RenderOrder.begin(), RenderOrder.end(), [&Axis](const AActor* _Left, const AActor* _Right)
        {
            const FVector& Left = _Left->GetTransform()->GetPosition();
            const FVector& Right = _Right->GetTransform()->GetPosition();
            if (_Left->GetSortingLayer() != _Right->GetSortingLayer()) return _Left->GetSortingLayer() < _Right->GetSortingLayer();
            return Left.X * Axis.X + Left.Y * Axis.Y + Left.Z * Axis.Z < Right.X * Axis.X + Right.Y * Axis.Y + Right.Z * Axis.Z;
        });
    for (AActor* Actor : RenderOrder)
    {
        Actor->Render();
        Actor->RenderComponents();
    }
}

void ULevel::Activate()
{
    if (__bActive)
        return;

    __bActive = true;

    for (const auto& ActorGroup : __ActorGroups)
    {
        for (const std::unique_ptr<AActor>& Actor : ActorGroup)
        {
            Actor->PreInitializeComponents();
            Actor->InitializeComponents();
            Actor->PostInitializeComponents();
            Actor->BeginPlay();
            Actor->BeginPlayComponents();
        }
    }

}

void ULevel::Deactivate()
{
    if (!__bActive)
        return;

    for (auto GroupIterator = __ActorGroups.rbegin();
        GroupIterator != __ActorGroups.rend();
        ++GroupIterator)
    {
        for (auto ActorIterator = GroupIterator->rbegin();
            ActorIterator != GroupIterator->rend();
            ++ActorIterator)
        {
            CollisionEngineSystem::GetInstance()->RemoveActor(ActorIterator->get());
            (*ActorIterator)->EndPlayComponents();
            (*ActorIterator)->EndPlay();
        }
    }

    __bActive = false;
}

size_t ULevel::ToGroupIndex(EActorGroup _Group)
{
    const size_t GroupIndex = static_cast<size_t>(_Group);

    if (GroupIndex >= GroupCount)
        throw std::out_of_range("Invalid actor group.");

    return GroupIndex;
}

std::unique_ptr<ULevel> ULevel::CreatePlayShell(FPlayCloneContext& _Context) const
{
    if (typeid(*this) != typeid(ULevel)) throw std::runtime_error("Derived Level does not support Play cloning.");
    auto Clone = std::make_unique<ULevel>(GetFName());
    Clone->__RuntimeObjectLoader = __RuntimeObjectLoader;
    _Context.Add(this, Clone.get());
    return Clone;
}

void ULevel::CreatePlayActors(ULevel& _Target, FPlayCloneContext& _Context) const
{
    for (size_t Group = 0; Group < GroupCount; ++Group)
        for (const auto& Source : __ActorGroups[Group])
        {
            auto Clone = Source->CreatePlayInstance();
            if (!Clone || typeid(*Source) != typeid(*Clone))
                throw std::runtime_error(std::string("Actor does not support Play cloning: ") + typeid(*Source).name());
            _Context.Add(Source.get(), Clone.get());
            Source->CreatePlayComponents(*Clone, _Context);
            _Target.__ActorGroups[Group].push_back(std::move(Clone));
        }
}

void ULevel::CopyPlayStateTo(ULevel& _Target, FPlayCloneContext& _Context) const
{
    CopyObjectStateTo(_Target);
    _Target.bCanEverRender = bCanEverRender;
    for (const auto& Group : __ActorGroups)
        for (const auto& Source : Group)
        {
            Source->CopyPlayStateTo(*_Context.Remap(Source.get()), _Context);
            for (const auto& Component : Source->GetComponents())
                Component->CopyPlayStateTo(*_Context.Remap(Component.get()), _Context);
        }
}

void ULevel::DiscardPlayClone()
{
    __bActive = false;
    __ActorGroups = {};
}
