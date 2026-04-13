#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class HealthComponent;

	class RendingAbilityComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 9;

		RendingAbilityComponent(core::Entity& entity, uint32_t chance, uint32_t rending) :
				ComponentBase(entity),
				chance(chance),
				rending(rending)
		{}

		bool tryTrigger(core::Entity& target);

		uint32_t chance{};
		uint32_t rending{};
	};
}
