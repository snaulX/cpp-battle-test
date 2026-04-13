#pragma once

#include "Game/Map.hpp"
#include "UpdateOrder.hpp"

#include <cstdint>
#include <memory>
#include <type_traits>
#include <vector>
#include <unordered_map>
#include <memory>
#include <algorithm>

namespace sw::game
{
	class World;
}

namespace sw::core
{
	class IComponent;
	class Entity;

	template<typename T>
	concept IsComponent = std::derived_from<T, IComponent> && requires
	{
		{ T::Order } -> std::convertible_to<UpdateOrder>;
		{ T::TypeId } -> std::convertible_to<uint32_t>;
	};

	class IComponent
	{
	public:
		explicit IComponent(Entity& entity) : _entity(entity) {}
		virtual ~IComponent() = default;

		virtual void init() {}
		virtual void update() {}

		[[nodiscard]]
		virtual UpdateOrder getOrder() const = 0;

	protected:
		[[nodiscard]]
		Entity& getEntity() const { return _entity; }

		[[nodiscard]]
		game::World& getWorld() const;

	private:
		Entity& _entity;
	};

	class Entity
	{
	public:
		Entity(game::World& world, uint32_t id) : _id(id), _world(&world)
		{}
		~Entity() = default;

		Entity(const Entity&) = delete;
		Entity(Entity&&) noexcept = delete;
		Entity& operator=(const Entity&) = delete;
		Entity& operator=(Entity&&) noexcept = delete;

		[[nodiscard]]
		uint32_t getId() const
		{
			return _id;
		}

		[[nodiscard]]
		game::World& getWorld() const
		{
			return *_world;
		}

		template<IsComponent T, typename... Args>
		void addComponent(Args&&... args)
		{
			constexpr uint32_t id = T::TypeId;
			if (_lookup.contains(id)) return;

			auto component = std::make_unique<T>(*this, std::forward<Args>(args)...);

			// Add to both storage structures
			_lookup[id] = component.get();
			_updateOrder.push_back(std::move(component));

			// Re-sort the update list based on Order enum value
			std::ranges::sort(_updateOrder, [](const auto& a, const auto& b)
			{
				return static_cast<uint32_t>(a->getOrder()) < static_cast<uint32_t>(b->getOrder());
			});
		}

		template<IsComponent T>
		[[nodiscard]]
		bool hasComponent() const
		{
			return _lookup.contains(T::TypeId);
		}

		template<IsComponent T>
		T& getComponent()
		{
			return static_cast<T&>(*_lookup.at(T::TypeId));
		}

		template<IsComponent T>
		void removeComponent()
		{
			constexpr uint32_t id = T::TypeId;
			if (!_lookup.contains(id)) return;

			IComponent* toRemove = _lookup[id];
			_lookup.erase(id);
			std::erase_if(_updateOrder, [toRemove](const auto& component)
			{
				return component.get() == toRemove;
			});
		}

		void init();
		void update();
		void updatePhase(UpdateOrder phase);

	private:
		const uint32_t _id{0};
		game::World* _world;
		// For O(1) retrieval
		std::unordered_map<uint32_t, IComponent*> _lookup;
		// For ordered execution
		std::vector<std::unique_ptr<IComponent>> _updateOrder;
	};

	template<UpdateOrder O>
	class ComponentBase : public IComponent
	{
	public:
		using IComponent::IComponent;

		static constexpr UpdateOrder Order = O;
		[[nodiscard]]
		UpdateOrder getOrder() const override { return O; }
	};
}
