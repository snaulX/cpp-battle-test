#include "PoisonComponent.hpp"

#include "Core/ActiveComponent.hpp"
#include "HealthComponent.hpp"
#include "RendingMarkerComponent.hpp"
#include "Game/World.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "IO/Events/UnitDied.hpp"

namespace sw::features
{
	void PoisonComponent::addPoison(const uint32_t totalDamage, const uint32_t ticks, const uint32_t sourceId)
	{
		_stacks.push_back({totalDamage / ticks, ticks, sourceId});
	}

	void PoisonComponent::update()
	{
		if (!getEntity().hasComponent<HealthComponent>())
		{
			return;
		}

		auto& health = getEntity().getComponent<HealthComponent>();
		if (!health.isAlive())
		{
			_stacks.clear();
			return;
		}

		if (_stacks.empty())
		{
			return;
		}

		game::World& world = getWorld();
		const uint32_t targetId = getEntity().getId();
		const uint32_t tick = world.getTick();
		const bool hasRending = getEntity().hasComponent<RendingMarkerComponent>();

		for (auto it = _stacks.begin(); it != _stacks.end();)
		{
			const uint32_t damage = hasRending ? it->damagePerTick * 2 : it->damagePerTick;
			health.applyDamage(damage);
			world.event(tick, io::UnitAttacked{it->sourceId, targetId, damage, health.getHp()});

			if (!health.isAlive())
			{
				world.event(tick, io::UnitDied{targetId});
				_stacks.clear();
				return;
			}

			it->remainingTicks--;
			if (it->remainingTicks == 0)
			{
				it = _stacks.erase(it);
			}
			else
			{
				++it;
			}
		}

		if (!_stacks.empty() && getEntity().hasComponent<core::ActiveComponent>())
		{
			getEntity().getComponent<core::ActiveComponent>().setActive(true);
		}
	}
}
