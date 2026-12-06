#pragma once
#include <array>
#include <cmath>
#include <cstddef>

// Teaching sample: each direction lasts ten seconds of the engine's gameplay time.
// This selects an existing Clip; it does not rotate the Actor or move its position.
class FAnimationPreviewCycle final
{
public:
    inline static constexpr std::array<const char*, 4> Names{ "down", "right", "up", "left" };
    static constexpr double SecondsPerDirection = 10.0;
    static constexpr double CycleSeconds = SecondsPerDirection * Names.size();

    void Reset() { __ElapsedSeconds = 0.0; }
    bool Advance(double _DeltaTime)
    {
        if (!std::isfinite(_DeltaTime) || _DeltaTime <= 0.0) return false;
        const size_t Previous = GetIndex();
        __ElapsedSeconds = std::fmod(__ElapsedSeconds + std::fmod(_DeltaTime, CycleSeconds), CycleSeconds);
        return GetIndex() != Previous;
    }
    size_t GetIndex() const { return static_cast<size_t>(__ElapsedSeconds / SecondsPerDirection); }
    const char* GetName() const { return Names[GetIndex()]; }
private:
    double __ElapsedSeconds = 0.0;
};
