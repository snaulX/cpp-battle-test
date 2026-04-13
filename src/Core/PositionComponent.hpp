#pragma once

#include "Core/Entity.hpp"

#include <optional>

namespace sw::core
{
	class PositionComponent final : public ComponentBase<UpdateOrder::None>
	{
	public:
		PositionComponent(Entity& entity, game::Position pos) : ComponentBase(entity), position(pos) {}

		static constexpr uint32_t TypeId = 1;

		game::Position position{};
		std::optional<game::Position> target{};
	};
}