#pragma once

#include "Core/Entity.hpp"

namespace sw::core
{
	class PositionComponent;
	class ActiveComponent;
}

namespace sw::features
{
	class HealthComponent;
	class MeleeAttackComponent;
	class RangedAttackComponent;
	class PoisonAbilityComponent;

	class HunterBehavior final : public core::ComponentBase<core::UpdateOrder::Behavior>
	{
	public:
		static constexpr uint32_t TypeId = 5;

		using ComponentBase::ComponentBase;

		void init() override;
		void update() override;

	private:
		core::PositionComponent* _posComp{nullptr};
		HealthComponent* _healthComp{nullptr};
		MeleeAttackComponent* _meleeComp{nullptr};
		RangedAttackComponent* _rangedComp{nullptr};
		PoisonAbilityComponent* _poisonComp{nullptr};
		core::ActiveComponent* _activeComp{nullptr};
	};
}
