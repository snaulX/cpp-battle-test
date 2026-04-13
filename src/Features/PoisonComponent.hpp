#pragma once

#include "Core/Entity.hpp"

#include <vector>

namespace sw::features
{
	class PoisonComponent final : public core::ComponentBase<core::UpdateOrder::Effect>
	{
	public:
		static constexpr uint32_t TypeId = 4;

		using ComponentBase::ComponentBase;

		void addPoison(uint32_t totalDamage, uint32_t ticks, uint32_t sourceId);
		void update() override;

	private:
		struct Stack
		{
			uint32_t damagePerTick;
			uint32_t remainingTicks;
			uint32_t sourceId;
		};

		std::vector<Stack> _stacks;
	};
}
