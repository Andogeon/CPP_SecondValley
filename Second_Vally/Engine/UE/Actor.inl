#pragma once

#include <type_traits>
#include <utility>

template <typename ComponentType, typename... Args>
ComponentType* AActor::CreateDefaultSubobject(Args&&... args)
{
	static_assert(std::is_base_of_v<UActorComponent, ComponentType>);
	if constexpr (std::is_same_v<ComponentType, UTransformComponent>)
	{
		if (__Transform != nullptr)
			return __Transform;
	}

	auto Component = std::make_unique<ComponentType>(std::forward<Args>(args)...);
	ComponentType* Pointer = Component.get();
	Pointer->SetOwner(this);
	__Components.push_back(std::move(Component));
	if constexpr (std::is_same_v<ComponentType, UTransformComponent>)
		__Transform = Pointer;
	if (__bComponentsInitialized) Pointer->InitializeComponent();
	if (__bComponentsBegun) Pointer->BeginPlay();
	return Pointer;
}

template <typename ComponentType>
ComponentType* AActor::GetComponent() const
{
	static_assert(std::is_base_of_v<UActorComponent, ComponentType>);
	for (const auto& Component : __Components)
		if (auto* Result = dynamic_cast<ComponentType*>(Component.get()))
			return Result;
	return nullptr;
}

template <typename ComponentType, typename... Args>
ComponentType* AActor::AddComponent(Args&&... _Args)
{
	return CreateDefaultSubobject<ComponentType>(std::forward<Args>(_Args)...);
}
