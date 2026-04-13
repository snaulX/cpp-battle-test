#include "RendingAbilityComponent.hpp"

#include "HealthComponent.hpp"
#include "RendingMarkerComponent.hpp"
#include "Core/Entity.hpp"

#include <random>

namespace sw::features
{
	static std::mt19937 rendingRng(std::random_device{}());

	bool RendingAbilityComponent::tryTrigger(core::Entity& target)
	{
		if (!target.hasComponent<HealthComponent>())
		{
			return false;
		}

		std::uniform_int_distribution<uint32_t> chanceDist(1, 1000);
		if (chanceDist(rendingRng) >= chance)
		{
			return false;
		}

		auto& health = target.getComponent<HealthComponent>();
		health.applyDamage(rending);

		if (!target.hasComponent<RendingMarkerComponent>())
		{
			target.addComponent<RendingMarkerComponent>();
		}

		return true;
	}
}
