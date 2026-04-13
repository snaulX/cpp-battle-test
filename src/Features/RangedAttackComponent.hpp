#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class RangedAttackComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 7;

		RangedAttackComponent(core::Entity& entity, uint32_t agility, uint32_t range) :
				ComponentBase(entity),
				agility(agility),
				range(range)
		{}

		uint32_t agility{};
		uint32_t range{};
	};
}
