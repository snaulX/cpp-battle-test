#include "PoisonAbilityComponent.hpp"

#include "PoisonComponent.hpp"
#include "Core/Entity.hpp"

#include <random>

namespace sw::features
{
	static std::mt19937 poisonRng(std::random_device{}());

	bool PoisonAbilityComponent::tryTrigger(core::Entity& target, uint32_t sourceId)
	{
		std::uniform_int_distribution<uint32_t> chanceDist(1, 1000);
		if (chanceDist(poisonRng) >= chance)
		{
			return false;
		}

		if (!target.hasComponent<PoisonComponent>())
		{
			target.addComponent<PoisonComponent>();
		}
		target.getComponent<PoisonComponent>().addPoison(poison, 5, sourceId);

		return true;
	}
}
