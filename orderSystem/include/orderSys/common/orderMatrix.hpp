#pragma once

#include "orderEvent.hpp"
#include "orderState.hpp"
#include <array>

namespace orderSys::common
{
	constexpr const std::array<std::array<orderState, 5>, 6> orderMatrix = 
	{{
		{orderState::Paid, orderState::Invalid, orderState::Invalid, orderState::Cancelled, orderState::Invalid},
		{orderState::Invalid, orderState::Shipped, orderState::Invalid, orderState::Cancelled, orderState::Cancelled},
		{orderState::Invalid, orderState::Invalid, orderState::Completed, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid}
	}};
}
