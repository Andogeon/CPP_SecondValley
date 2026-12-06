#pragma once

#include <utility>

template<typename T>
void UObject::AddTag(T&& _Tag)
{
	__Tag.emplace_back(std::forward<T>(_Tag));
}
