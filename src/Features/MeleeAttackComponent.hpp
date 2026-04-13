#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class MeleeAttackComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 6;

		MeleeAttackComponent(core::Entity& entity, uint32_t strength) :
				ComponentBase(entity),
				strength(strength)
		{}

		uint32_t strength{};
	};
}
