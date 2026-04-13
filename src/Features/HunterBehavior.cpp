#include "HunterBehavior.hpp"

#include "Core/ActiveComponent.hpp"
#include "HealthComponent.hpp"
#include "MeleeAttackComponent.hpp"
#include "PoisonAbilityComponent.hpp"
#include "RangedAttackComponent.hpp"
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
	static std::mt19937 hunterRng(std::random_device{}());

	void HunterBehavior::init()
	{
		_posComp = &getEntity().getComponent<core::PositionComponent>();
		_healthComp = &getEntity().getComponent<HealthComponent>();
		_meleeComp = &getEntity().getComponent<MeleeAttackComponent>();
		_rangedComp = &getEntity().getComponent<RangedAttackComponent>();
		_poisonComp = &getEntity().getComponent<PoisonAbilityComponent>();
		_activeComp = &getEntity().getComponent<core::ActiveComponent>();
	}

	void HunterBehavior::update()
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

		auto filterAlive = [&world](std::vector<uint32_t>& ids)
		{
			std::erase_if(ids, [&world](const uint32_t id)
			{
				core::Entity* target = world.getEntity(id);
				return target == nullptr
					|| !target->hasComponent<HealthComponent>()
					|| !target->getComponent<HealthComponent>().isAlive();
			});
		};

		std::vector<uint32_t> adjacentIds;
		world.getMap().findTargets(myId, myPos, adjacentIds);
		filterAlive(adjacentIds);

		if (adjacentIds.empty())
		{
			std::vector<uint32_t> rangedIds;
			world.getMap().findTargetsInRange(myId, myPos, 2, _rangedComp->range, rangedIds);
			filterAlive(rangedIds);

			if (!rangedIds.empty())
			{
				std::uniform_int_distribution<size_t> idxDist(0, rangedIds.size() - 1);
				const uint32_t targetId = rangedIds[idxDist(hunterRng)];
				core::Entity& targetEntity = *world.getEntity(targetId);
				HealthComponent& targetHealth = targetEntity.getComponent<HealthComponent>();

				if (_poisonComp->tryTrigger(targetEntity, myId))
				{
					world.event(tick, io::UnitAbilityUsed{myId, "poison"});
				}
				else
				{
					targetHealth.applyDamage(_rangedComp->agility);
					world.event(tick, io::UnitAttacked{myId, targetId, _rangedComp->agility, targetHealth.getHp()});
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
		else
		{
			std::uniform_int_distribution<size_t> idxDist(0, adjacentIds.size() - 1);
			const uint32_t targetId = adjacentIds[idxDist(hunterRng)];
			HealthComponent& targetHealth = world.getEntity(targetId)->getComponent<HealthComponent>();

			targetHealth.applyDamage(_meleeComp->strength);
			world.event(tick, io::UnitAttacked{myId, targetId, _meleeComp->strength, targetHealth.getHp()});
			if (!targetHealth.isAlive())
			{
				world.event(tick, io::UnitDied{targetId});
			}

			_activeComp->setActive(true);
		}
	}
}
