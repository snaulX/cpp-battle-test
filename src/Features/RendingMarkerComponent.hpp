#pragma once

#include "Core/Entity.hpp"

namespace sw::features
{
	class RendingMarkerComponent final : public core::ComponentBase<core::UpdateOrder::None>
	{
	public:
		static constexpr uint32_t TypeId = 11;

		using ComponentBase::ComponentBase;
	};
}
