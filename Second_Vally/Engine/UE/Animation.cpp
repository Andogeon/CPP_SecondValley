#include "pch.h"
#include "Animation.h"
#include <cmath>

bool FAnimationFrame::IsValid(unsigned int _TextureWidth, unsigned int _TextureHeight) const
{
    const double Width = static_cast<double>(__Source.right) - __Source.left;
    const double Height = static_cast<double>(__Source.bottom) - __Source.top;
    const double Values[] = { __OriginalSize.X, __OriginalSize.Y, __TrimOffset.X, __TrimOffset.Y,
        __Pivot.X, __Pivot.Y, __Offset.X, __Offset.Y, __Duration };
    
    for (double Value : Values) if (!std::isfinite(Value)) return false;
    
    return Width > 0 && Height > 0 && __Source.left >= 0 && __Source.top >= 0 &&
        static_cast<unsigned int>(__Source.right) <= _TextureWidth &&
        static_cast<unsigned int>(__Source.bottom) <= _TextureHeight &&
        __OriginalSize.X > 0 && __OriginalSize.Y > 0 && __TrimOffset.X >= 0 && __TrimOffset.Y >= 0 &&
        __TrimOffset.X + Width <= __OriginalSize.X && __TrimOffset.Y + Height <= __OriginalSize.Y &&
        __Duration >= 0.000001;
}
