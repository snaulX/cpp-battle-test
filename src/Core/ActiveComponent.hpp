#pragma once

#include "Core/Entity.hpp"

namespace sw::core
{
	class ActiveComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 8;

		using ComponentBase::ComponentBase;

		[[nodiscard]]
		bool isActive() const { return _active; }

		void setActive(const bool value) { _active = value; }

	private:
		bool _active{false};
	};
}
