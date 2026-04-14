#include "Entity.hpp"

namespace sw::core
{
	game::World& IComponent::getWorld() const
	{
		return _entity.getWorld();
	}

	void Entity::init()
	{
		for (auto& comp : _updateOrder)
		{
			comp->init();
		}
	}

	void Entity::update()
	{
		for (auto& comp : _updateOrder)
		{
			comp->update();
		}
	}
}
