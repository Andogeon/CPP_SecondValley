#pragma once
#include "Object.h"
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <unordered_map>

class Material;

class ENGINE_API FPlayCloneContext final
{
public:
    void Add(const UObject* _Source, UObject* _Clone);
    template<typename T> T* Remap(const T* _Source) const
    {
        if (!_Source) return nullptr;
        const auto Found = __Objects.find(_Source);
        if (Found == __Objects.end()) throw std::runtime_error("Play clone references an object outside the cloned world.");
        auto* Result = dynamic_cast<T*>(Found->second);
        if (!Result) throw std::runtime_error("Play clone reference type mismatch.");
        return Result;
    }
    std::shared_ptr<Material> CloneMaterial(const std::shared_ptr<Material>& _Source);
    uint64_t RemapColliderId(uint64_t _Source) const;
private:
    std::unordered_map<const UObject*, UObject*> __Objects;
    std::unordered_map<const Material*, std::shared_ptr<Material>> __Materials;
    std::unordered_map<uint64_t, uint64_t> __ColliderIds;
};

