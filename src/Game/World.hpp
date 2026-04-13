#pragma once

#include "Map.hpp"
#include "Core/Entity.hpp"
#include "IO/System/EventSystem.hpp"

#include <memory>
#include <unordered_set>
#include <vector>

namespace sw::game
{
	class World
	{
	public:
		explicit World(EventSystem& events);
		~World() = default;

		void createMap(uint32_t width, uint32_t height);
		void spawnSwordsman(
				uint32_t unitId,
				Position position,
				uint32_t hp,
				uint32_t strength,
				uint32_t chance,
				uint32_t rending);
		void spawnHunter(
				uint32_t unitId,
				Position position,
				uint32_t hp,
				uint32_t agility,
				uint32_t strength,
				uint32_t range,
				uint32_t chance,
				uint32_t poison);
		void march(uint32_t unitId, Position targetPosition);

		[[nodiscard]]
		bool isGameOver() const;
		void step();

		template<class TEvent>
		void event(const uint32_t tick, TEvent&& evt)
		{
			_events.event(tick, std::forward<TEvent>(evt));
		}

		[[nodiscard]]
		Map& getMap() { return _map; }

		[[nodiscard]]
		uint32_t getTick() const { return _tick; }

		core::Entity& addEntity(uint32_t id);

		[[nodiscard]]
		core::Entity* getEntity(uint32_t id) const;

		void removeEntity(uint32_t id);
		void removeEntityForce(uint32_t id);

	private:
		Map _map;
		EventSystem& _events;
		std::vector<std::unique_ptr<core::Entity>> _entities;
		std::unordered_set<uint32_t> _pendingRemovals;
		uint32_t _tick{0};
	};
}
