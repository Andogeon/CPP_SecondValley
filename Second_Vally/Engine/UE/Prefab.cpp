#include "pch.h"
#include "Prefab.h"
#include "Actor.h"
#include "Level.h"
#include <stdexcept>
#include <typeinfo>


UPrefab::UPrefab(const AActor& _Source)
    : __Prototype(_Source.Duplicate())
{
    if (!__Prototype) throw std::runtime_error("Prefab source Duplicate returned null.");
    if (typeid(*__Prototype) != typeid(_Source))
        throw std::logic_error("Prefab source Duplicate must preserve its concrete type.");
}

UPrefab::~UPrefab() = default;
UPrefab::UPrefab(UPrefab&& _Other) noexcept = default;
UPrefab& UPrefab::operator=(UPrefab&& _Other) noexcept = default;

AActor* UPrefab::Instantiate(ULevel& _Level, EActorGroup _Group) const
{
    return __Prototype ? _Level.Instantiate(*__Prototype, _Group) : nullptr;
}