#include "pch.h"
#include "Object.h"
#include <algorithm>

UObject::UObject(const FName& _Name)
	: __Name(_Name)
{
}

UObject::~UObject()
{
}

const FName& UObject::GetFName() const
{
	return __Name;
}

FString UObject::GetName() const
{
	return __Name.ToString();
}

void UObject::RemoveTag(const std::string& _Tag)
{
    auto iter = std::remove(__Tag.begin(), __Tag.end(), _Tag);
    if (iter != __Tag.end())
        __Tag.erase(iter, __Tag.end());
}

bool UObject::HasTag(const std::string& _Tag) const
{
    return std::find(__Tag.begin(), __Tag.end(), _Tag) != __Tag.end();
}
