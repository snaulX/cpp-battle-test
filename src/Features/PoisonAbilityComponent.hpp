#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class PoisonAbilityComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 10;

		PoisonAbilityComponent(core::Entity& entity, uint32_t chance, uint32_t poison) :
				ComponentBase(entity),
				chance(chance),
				poison(poison)
		{}

		bool tryTrigger(core::Entity& target, uint32_t sourceId);

		uint32_t chance{};
		uint32_t poison{};
	};
}
