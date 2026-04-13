#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class HealthComponent final : public core::ComponentBase<core::UpdateOrder::UnitState>
	{
	public:
		static constexpr uint32_t TypeId = 3;

		HealthComponent(core::Entity& entity, uint32_t hp);

		[[nodiscard]]
		uint32_t getHp() const { return _hp; }

		[[nodiscard]]
		bool isAlive() const { return _hp > 0; }

		void applyDamage(uint32_t damage);
		void update() override;

	private:
		uint32_t _hp;
	};
}
