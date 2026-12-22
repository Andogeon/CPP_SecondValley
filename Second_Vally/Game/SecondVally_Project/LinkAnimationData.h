#pragma once
#include "UE/Animation.h"
#include <string>
#include <vector>

namespace LinkAnimationData
{
    bool AlignFrames(const std::string& _Name, bool _Trimmed, std::vector<FAnimationFrame>& _Frames);
}
