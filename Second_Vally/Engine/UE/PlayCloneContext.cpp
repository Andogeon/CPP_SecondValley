#include "pch.h"
#include "PlayCloneContext.h"
#include "Collider.h"
#include "Material.h"

void FPlayCloneContext::Add(const UObject* _Source, UObject* _Clone)
{
    if (!_Source || !_Clone) throw std::runtime_error("Cannot register an empty Play clone.");
    const auto [Found, Added] = __Objects.emplace(_Source, _Clone);
    if (!Added && Found->second != _Clone) throw std::runtime_error("Duplicate Play clone mapping.");
    if (const auto* SourceCollider = dynamic_cast<const UCollider*>(_Source))
    {
        const auto* CloneCollider = dynamic_cast<const UCollider*>(_Clone);
        if (!CloneCollider) throw std::runtime_error("Collider clone type mismatch.");
        __ColliderIds[SourceCollider->GetID()] = CloneCollider->GetID();
    }
}

std::shared_ptr<Material> FPlayCloneContext::CloneMaterial(const std::shared_ptr<Material>& _Source)
{
    if (!_Source) return nullptr;
    if (const auto Found = __Materials.find(_Source.get()); Found != __Materials.end()) return Found->second;
    auto Result = std::make_shared<Material>();
    Result->SetTexture(_Source->GetTexture());
    Result->SetTint(_Source->GetTint());
    Result->SetOpacity(_Source->GetOpacity());
    if (_Source->UsesColorKey()) Result->SetColorKey(_Source->GetColorKey());
    __Materials.emplace(_Source.get(), Result);
    return Result;
}

uint64_t FPlayCloneContext::RemapColliderId(uint64_t _Source) const
{
    if (const auto Found = __ColliderIds.find(_Source); Found != __ColliderIds.end()) return Found->second;
    return 0;
}