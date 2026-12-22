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

template <typename ComponentType>
ComponentType* AActor::GetDuplicatedComponent(const AActor& _SourceActor, const ComponentType* _SourceComponent) const
{
	static_assert(std::is_base_of_v<UActorComponent, ComponentType>);
	if (_SourceComponent == nullptr) return nullptr;
	for (size_t Index = 0; Index < _SourceActor.__Components.size() && Index < __Components.size(); ++Index)
		if (_SourceActor.__Components[Index].get() == _SourceComponent)
			return dynamic_cast<ComponentType*>(__Components[Index].get());
	return nullptr;
}
