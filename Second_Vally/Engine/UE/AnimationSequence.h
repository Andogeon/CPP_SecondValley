#pragma once

#include "define.h"
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

class AnimationClip;

// Each image contributes a Sprite key to the same immutable AnimationClip.
namespace AnimationSequence
{
    ENGINE_API bool NaturalLess(const std::filesystem::path& _Left, const std::filesystem::path& _Right);
    // Enumerate immediate image files only; omit subfolders and metadata.
    // Failure leaves the caller's previous list intact.
    ENGINE_API bool ScanFolder(const std::filesystem::path& _Folder,
        std::vector<std::filesystem::path>& _Files, std::string& _Error);
    // StartIndex is zero-based; caller-provided order is preserved.
    // Build loads only files inside registered Content roots; failure returns nullptr.
    ENGINE_API std::shared_ptr<const AnimationClip> Build(const std::vector<std::filesystem::path>& _Files,
        size_t _StartIndex, size_t _Count, double _FPS, std::string& _Error);
}
