#include "SwordsmanBehavior.hpp"

#include "Core/ActiveComponent.hpp"
#include "HealthComponent.hpp"
#include "MeleeAttackComponent.hpp"
#include "RendingAbilityComponent.hpp"
#include "Core/PositionComponent.hpp"
#include "Game/World.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/UnitAbilityUsed.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "IO/Events/UnitDied.hpp"
#include "IO/Events/UnitMoved.hpp"

#include <algorithm>
#include <random>
#include <vector>

namespace sw::features
{
	static std::mt19937 swordsmanRng(std::random_device{}());

	void SwordsmanBehavior::init()
	{
		_posComp = &getEntity().getComponent<core::PositionComponent>();
		_healthComp = &getEntity().getComponent<HealthComponent>();
		_meleeComp = &getEntity().getComponent<MeleeAttackComponent>();
		_rendingComp = &getEntity().getComponent<RendingAbilityComponent>();
		_activeComp = &getEntity().getComponent<core::ActiveComponent>();
	}

	void SwordsmanBehavior::update()
	{
		_activeComp->setActive(false);

		if (!_healthComp->isAlive())
		{
			return;
		}

		const uint32_t myId = getEntity().getId();
		const game::Position myPos = _posComp->position;
		game::World& world = getWorld();
		const uint32_t tick = world.getTick();

		std::vector<uint32_t> targetIds;
		world.getMap().findTargets(myId, myPos, targetIds);

		std::erase_if(targetIds, [&world](const uint32_t id)
		{
			core::Entity* target = world.getEntity(id);
			return target == nullptr
				|| !target->hasComponent<HealthComponent>()
				|| !target->getComponent<HealthComponent>().isAlive();
		});

		if (!targetIds.empty())
		{
			std::uniform_int_distribution<size_t> idxDist(0, targetIds.size() - 1);
			const uint32_t targetId = targetIds[idxDist(swordsmanRng)];
			core::Entity& targetEntity = *world.getEntity(targetId);
			HealthComponent& targetHealth = targetEntity.getComponent<HealthComponent>();

			if (_rendingComp->tryTrigger(targetEntity))
			{
				world.event(tick, io::UnitAbilityUsed{myId, "rending"});
				if (!targetHealth.isAlive())
				{
					world.event(tick, io::UnitDied{targetId});
				}
			}
			else
			{
				targetHealth.applyDamage(_meleeComp->strength);
				world.event(tick, io::UnitAttacked{myId, targetId, _meleeComp->strength, targetHealth.getHp()});
				if (!targetHealth.isAlive())
				{
					world.event(tick, io::UnitDied{targetId});
				}
			}

			_activeComp->setActive(true);
		}
		else if (_posComp->target.has_value())
		{
			const game::Position targetPos = _posComp->target.value();
			if (game::Position nextPos; world.getMap().tryGetNextPosition(myPos, targetPos, nextPos))
			{
				_posComp->position = nextPos;
				world.getMap().move(myId, nextPos);
				world.event(tick, io::UnitMoved{myId, nextPos.x, nextPos.y});
			}
			if (_posComp->position == targetPos)
			{
				_posComp->target.reset();
				world.event(tick, io::MarchEnded{myId, targetPos.x, targetPos.y});
			}
			_activeComp->setActive(true);
		}
	}
}
