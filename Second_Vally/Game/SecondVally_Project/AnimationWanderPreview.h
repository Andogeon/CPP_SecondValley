#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>

// A small gameplay-time state machine; it has no dependency on rendering or input.
class FAnimationWanderPreview final
{
public:
    enum class EPhase { Idle, Walking };
    inline static constexpr std::array<const char*, 4> Names{ "down", "right", "up", "left" };
    static constexpr double IdleSeconds = 3.0;
    static constexpr double MinWalkSeconds = 2.0;
    static constexpr double MaxWalkSeconds = 4.0;
    static constexpr double Speed = 32.0;
    static constexpr double Radius = 80.0;
    static constexpr double MaxAdvanceSeconds = 60.0;

    void Reset(std::uint32_t _Seed)
    {
        __Random.seed(_Seed);
        __Phase = EPhase::Idle;
        __RemainingSeconds = IdleSeconds;
        __Direction = 0;
        __OffsetX = __OffsetY = 0.0;
    }

    bool Advance(double _DeltaTime, bool _CanAdvance = true)
    {
        // Engine gameplay frames are <= 0.1 seconds. Reject corrupt/extreme inputs so work stays bounded.
        if (!_CanAdvance || !std::isfinite(_DeltaTime) || _DeltaTime <= 0.0 ||
            _DeltaTime > MaxAdvanceSeconds) return false;
        // Consume the part on each side of a phase boundary, including long frames.
        while (_DeltaTime > 0.0)
        {
            const double Step = (std::min)(_DeltaTime, __RemainingSeconds);
            if (IsWalking()) Move(Step);
            _DeltaTime -= Step;
            __RemainingSeconds -= Step;
            if (__RemainingSeconds > 0.0) continue;
            if (IsWalking())
            {
                __Phase = EPhase::Idle;
                __RemainingSeconds = IdleSeconds;
            }
            else
            {
                __Phase = EPhase::Walking;
                __Direction = std::uniform_int_distribution<std::size_t>(0, Names.size() - 1)(__Random);
                __RemainingSeconds = std::uniform_real_distribution<double>(MinWalkSeconds, MaxWalkSeconds)(__Random);
                // At an edge, start toward the inside instead of facing out of bounds.
                TurnInward();
            }
        }
        return true;
    }

    EPhase GetPhase() const { return __Phase; }
    bool IsWalking() const { return __Phase == EPhase::Walking; }
    std::size_t GetDirectionIndex() const { return __Direction; }
    const char* GetDirectionName() const { return Names[__Direction]; }
    double GetRemainingSeconds() const { return __RemainingSeconds; }
    double GetOffsetX() const { return __OffsetX; }
    double GetOffsetY() const { return __OffsetY; }

private:
    void TurnInward()
    {
        const double Coordinate = (__Direction % 2 == 0) ? __OffsetY : __OffsetX;
        if ((__Direction < 2 && Coordinate >= Radius) || (__Direction >= 2 && Coordinate <= -Radius))
            __Direction = (__Direction + 2) % Names.size();
    }

    void Move(double _Seconds)
    {
        // Direction order: +Y, +X, -Y, -X. Reflection keeps all movement in the sample area.
        double& Coordinate = (__Direction % 2 == 0) ? __OffsetY : __OffsetX;
        const double Sign = __Direction < 2 ? 1.0 : -1.0;
        Coordinate += Sign * Speed * _Seconds;
        // One walking phase travels at most 128 units; the box is 160 units wide.
        if (Coordinate >= Radius)
        {
            Coordinate = 2.0 * Radius - Coordinate;
            __Direction = (__Direction + 2) % Names.size();
        }
        else if (Coordinate <= -Radius)
        {
            Coordinate = -2.0 * Radius - Coordinate;
            __Direction = (__Direction + 2) % Names.size();
        }
    }

    std::mt19937 __Random{ 0 };
    EPhase __Phase = EPhase::Idle;
    double __RemainingSeconds = IdleSeconds;
    std::size_t __Direction = 0;
    double __OffsetX = 0.0;
    double __OffsetY = 0.0;
};
