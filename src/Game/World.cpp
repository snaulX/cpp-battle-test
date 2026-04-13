#include "World.hpp"

#include "Core/PositionComponent.hpp"
#include "Core/UpdateOrder.hpp"
#include "Core/ActiveComponent.hpp"
#include "Features/HealthComponent.hpp"
#include "Features/HunterBehavior.hpp"
#include "Features/MeleeAttackComponent.hpp"
#include "Features/RangedAttackComponent.hpp"
#include "Features/RendingAbilityComponent.hpp"
#include "Features/PoisonAbilityComponent.hpp"
#include "Features/SwordsmanBehavior.hpp"
#include "IO/Events/MapCreated.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/UnitSpawned.hpp"
#include "IO/System/EventSystem.hpp"

#include <algorithm>

namespace sw::game
{
	World::World(EventSystem& events) :
			_map(0, 0),
			_events(events)
	{}

	void World::createMap(const uint32_t width, const uint32_t height)
	{
		_map = Map(width, height);
		_events.event(_tick, io::MapCreated{width, height});
	}

	void World::spawnSwordsman(
			const uint32_t unitId,
			const Position position,
			const uint32_t hp,
			const uint32_t strength,
			const uint32_t chance,
			const uint32_t rending)
	{
		core::Entity& entity = addEntity(unitId);
		entity.addComponent<core::PositionComponent>(position);
		entity.addComponent<features::HealthComponent>(hp);
		entity.addComponent<features::MeleeAttackComponent>(strength);
		entity.addComponent<features::RendingAbilityComponent>(chance, rending);
		entity.addComponent<core::ActiveComponent>();
		entity.addComponent<features::SwordsmanBehavior>();
		entity.init();
		_map.move(unitId, position);
		_events.event(_tick, io::UnitSpawned{unitId, "swordsman", position.x, position.y});
	}

	void World::spawnHunter(
			const uint32_t unitId,
			const Position position,
			const uint32_t hp,
			const uint32_t agility,
			const uint32_t strength,
			const uint32_t range,
			const uint32_t chance,
			const uint32_t poison)
	{
		core::Entity& entity = addEntity(unitId);
		entity.addComponent<core::PositionComponent>(position);
		entity.addComponent<features::HealthComponent>(hp);
		entity.addComponent<features::MeleeAttackComponent>(strength);
		entity.addComponent<features::RangedAttackComponent>(agility, range);
		entity.addComponent<features::PoisonAbilityComponent>(chance, poison);
		entity.addComponent<core::ActiveComponent>();
		entity.addComponent<features::HunterBehavior>();
		entity.init();
		_map.move(unitId, position);
		_events.event(_tick, io::UnitSpawned{unitId, "hunter", position.x, position.y});
	}

	void World::march(const uint32_t unitId, const Position targetPosition)
	{
		core::Entity* entity = getEntity(unitId);
		if (entity == nullptr)
		{
			return;
		}
		auto& posComp = entity->getComponent<core::PositionComponent>();
		const Position current = posComp.position;
		posComp.target = targetPosition;
		entity->getComponent<core::ActiveComponent>().setActive(true);
		_events.event(_tick, io::MarchStarted{unitId, current.x, current.y, targetPosition.x, targetPosition.y});
	}

	bool World::isGameOver() const
	{
		if (!_map.isValid())
		{
			return true;
		}
		return !std::ranges::any_of(_entities, [](const auto& entity)
		{
			return entity->hasComponent<core::ActiveComponent>()
				&& entity->getComponent<core::ActiveComponent>().isActive();
		});
	}

	void World::step()
	{
		_tick++;

		std::vector<core::Entity*> snapshot;
		snapshot.reserve(_entities.size());
		for (auto& entity : _entities)
		{
			snapshot.push_back(entity.get());
		}

		for (core::Entity* entity : snapshot)
		{
			for (auto phase = core::UpdateOrder::Begin; phase <= core::UpdateOrder::End; ++phase)
			{
				entity->updatePhase(phase);
			}
		}

		for (const uint32_t id : _pendingRemovals)
		{
			removeEntityForce(id);
		}
		_pendingRemovals.clear();
	}

	core::Entity& World::addEntity(const uint32_t id)
	{
		return *_entities.emplace_back(std::make_unique<core::Entity>(*this, id));
	}

	core::Entity* World::getEntity(const uint32_t id) const
	{
		for (auto& entity : _entities)
		{
			if (entity->getId() == id)
			{
				return entity.get();
			}
		}
		return nullptr;
	}

	void World::removeEntity(const uint32_t id)
	{
		_pendingRemovals.insert(id);
	}

	void World::removeEntityForce(const uint32_t id)
	{
		std::erase_if(_entities, [id](const auto& entity) { return entity->getId() == id; });
	}
}
