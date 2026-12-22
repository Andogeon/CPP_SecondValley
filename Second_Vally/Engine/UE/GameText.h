#pragma once
#include "CoreMinimal.h"
#include "GamePresentation.h"
#include <string_view>

class ENGINE_API FGameText final
{
public:
    static constexpr int LogicalFontHeight = 18;
    static constexpr int MinimumFontHeight = 14;

    static void BeginFrame(bool _Deferred);
    static void Draw(HDC _DC, std::wstring_view _Text, const FVector2D& _Anchor,
        const FVector2D& _Offset = { 0.0, 0.0 }, const FVector2D& _Size = { 0.0, 0.0 },
        UINT _Flags = DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
    static void Draw(HDC _DC, std::string_view _Text, const FVector2D& _Anchor,
        const FVector2D& _Offset = { 0.0, 0.0 }, const FVector2D& _Size = { 0.0, 0.0 },
        UINT _Flags = DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
    static void Render(HDC _DC, const FGamePresentation& _Presentation);
};
