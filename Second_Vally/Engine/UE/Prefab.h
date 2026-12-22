#pragma once
#include "CoreMinimal.h"
#include <memory>

class AActor;
class ULevel;
enum class EActorGroup : uint8_t;

class ENGINE_API UPrefab final
{
public:
    explicit UPrefab(const AActor& _Source);
    ~UPrefab();
    UPrefab(const UPrefab&) = delete;
    UPrefab& operator=(const UPrefab&) = delete;
    UPrefab(UPrefab&& _Other) noexcept;
    UPrefab& operator=(UPrefab&& _Other) noexcept;

    const AActor* GetPrototype() const { return __Prototype.get(); }
    AActor* Instantiate(ULevel& _Level, EActorGroup _Group) const;

private:
    std::unique_ptr<AActor> __Prototype;
};