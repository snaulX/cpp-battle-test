#include "HealthComponent.hpp"

#include "RendingMarkerComponent.hpp"
#include "Game/World.hpp"

namespace sw::features
{
	HealthComponent::HealthComponent(core::Entity& entity, const uint32_t hp) :
			ComponentBase(entity),
			_hp(hp)
	{}

	void HealthComponent::applyDamage(const uint32_t damage)
	{
		if (damage >= _hp)
		{
			_hp = 0;
		}
		else
		{
			_hp -= damage;
		}
	}

	void HealthComponent::update()
	{
		if (_hp == 0)
		{
			game::World& world = getWorld();
			world.getMap().remove(getEntity().getId());
			world.removeEntity(getEntity().getId());
		}
		else if (getEntity().hasComponent<RendingMarkerComponent>())
		{
			getEntity().removeComponent<RendingMarkerComponent>();
		}
	}
}
