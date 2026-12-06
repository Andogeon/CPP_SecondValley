#include "pch.h"
#include "AnimationSequence.h"
#include "AnimationClip.h"
#include "ResourceEngineSystem.h"
#include "Sprite.h"
#include "Texture.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace
{
    bool Digit(wchar_t C) { return C >= L'0' && C <= L'9'; }
    wchar_t Fold(wchar_t C) { return C >= L'A' && C <= L'Z' ? C + (L'a' - L'A') : C; }
    std::string Utf8(const std::filesystem::path& Path)
    {
        const auto Text = Path.generic_u8string();
        return std::string(reinterpret_cast<const char*>(Text.data()), Text.size());
    }
}

bool AnimationSequence::NaturalLess(const std::filesystem::path& Left, const std::filesystem::path& Right)
{
    const auto A = Left.filename().wstring(), B = Right.filename().wstring();
    size_t I = 0, J = 0;
    while (I < A.size() && J < B.size())
    {
        if (Digit(A[I]) && Digit(B[J]))
        {
            const size_t BeginA = I, BeginB = J;
            while (I < A.size() && Digit(A[I])) ++I;
            while (J < B.size() && Digit(B[J])) ++J;
            size_t SignificantA = BeginA, SignificantB = BeginB;
            while (SignificantA < I && A[SignificantA] == L'0') ++SignificantA;
            while (SignificantB < J && B[SignificantB] == L'0') ++SignificantB;
            const size_t DigitsA = I - SignificantA, DigitsB = J - SignificantB;
            if (DigitsA != DigitsB) return DigitsA < DigitsB;
            const int Order = A.compare(SignificantA, DigitsA, B, SignificantB, DigitsB);
            if (Order) return Order < 0;
            // Equal numbers: fewer leading zeros first. No integer conversion/overflow.
            if (I - BeginA != J - BeginB) return I - BeginA < J - BeginB;
        }
        else
        {
            const auto CA = Fold(A[I]), CB = Fold(B[J]);
            if (CA != CB) return CA < CB;
            ++I; ++J;
        }
    }
    if (I != A.size() || J != B.size()) return I == A.size();
    if (A != B) return A < B;
    return Left.native() < Right.native();
}

bool AnimationSequence::ScanFolder(const std::filesystem::path& Folder,
    std::vector<std::filesystem::path>& Files, std::string& Error)
{
    std::error_code EC;
    if (!std::filesystem::is_directory(Folder, EC) || EC)
    { Error = "Image folder is not readable."; return false; }
    std::filesystem::directory_iterator It(Folder, EC), End;
    if (EC) { Error = "Cannot enumerate the image folder."; return false; }
    std::vector<std::filesystem::path> Result;
    for (; It != End; It.increment(EC))
    {
        if (EC) break;
        const bool Regular = It->is_regular_file(EC);
        if (EC) break;
        if (!Regular || !ResourceEngineSystem::IsSupportedTextureFile(It->path())) continue;
        Result.push_back(It->path());
        if (Result.size() > 4096)
        { Error = "A sequence folder may contain at most 4096 images."; return false; }
    }
    if (EC) { Error = "Folder enumeration failed; the previous list is unchanged."; return false; }
    if (Result.empty()) { Error = "No supported images exist directly in this folder."; return false; }
    std::sort(Result.begin(), Result.end(), NaturalLess);
    Files = std::move(Result);
    Error.clear();
    return true;
}

std::shared_ptr<const AnimationClip> AnimationSequence::Build(const std::vector<std::filesystem::path>& Files,
    size_t StartIndex, size_t Count, double FPS, std::string& Error)
{
    if (!std::isfinite(FPS) || FPS < 0.1 || FPS > 240.0)
    { Error = "FPS must be between 0.1 and 240."; return nullptr; }
    if (Count == 0 || Count > 4096 || StartIndex >= Files.size() || Count > Files.size() - StartIndex)
    { Error = "Select 1 to 4096 frames within the list."; return nullptr; }
    std::vector<FAnimationKeyframe> Keys;
    Keys.reserve(Count);
    for (size_t Index = StartIndex; Index < StartIndex + Count; ++Index)
    {
        FString Detail;
        auto Image = ResourceEngineSystem::GetInstance()->LoadTextureFile(Files[Index], &Detail);
        if (!Image)
        { Error = "Image loading failed: " + Utf8(Files[Index].filename()) + " / " + Detail.ToUtf8(); return nullptr; }
        const auto W = Image->GetWidth(), H = Image->GetHeight();
        if (!W || !H || W > 16384 || H > 16384)
        { Error = "Image dimensions must be within 1 to 16384 pixels: " + Utf8(Files[Index].filename()); return nullptr; }
        FAnimationFrame Frame;
        Frame.__Source = { 0, 0, static_cast<LONG>(W), static_cast<LONG>(H) };
        Frame.__OriginalSize = { static_cast<double>(W), static_cast<double>(H) };
        Frame.__Pivot = { 0.5, 1.0 };
        Frame.__Duration = 1.0 / FPS;
        auto ImageSprite = Sprite::Create(std::move(Image), Frame);
        if (!ImageSprite)
        { Error = "Sprite creation failed: " + Utf8(Files[Index].filename()); return nullptr; }
        Keys.push_back({ Frame.__Duration, std::move(ImageSprite), {} });
    }
    auto Clip = AnimationClip::Create(Keys);
    if (!Clip) { Error = "Image sequence AnimationClip creation failed."; return nullptr; }
    Error.clear();
    return Clip;
}
