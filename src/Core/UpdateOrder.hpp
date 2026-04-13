#pragma once

#include <cstdint>

namespace sw::core
{
	// Note: Since we don't have any mechanism to determine the order of component execution
	// (e.g. reflection), components should use this enum
	enum class UpdateOrder : uint8_t
	{
		None,
		Behavior, // executes unit's behavior
		Effect, // applies effects to the unit
		UnitState, // updates unit state, e.g. health

		Begin = Behavior,
		End = UnitState
	};

	inline UpdateOrder& operator++(UpdateOrder& order)
	{
		order = static_cast<UpdateOrder>(static_cast<uint8_t>(order) + 1);
		return order;
	}
}