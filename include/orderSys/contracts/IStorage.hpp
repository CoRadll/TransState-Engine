#pragma once

#include <cstdint>
#include "orderSys/common/orderState.hpp"
#include <map>

namespace orderSys::contracts
{
	class IStorage
	{
	public:
		virtual ~IStorage() = default;
		virtual orderSys::common::orderState load(uint32_t orderID) const = 0;
		virtual void save(uint32_t orderID, orderSys::common::orderState state) = 0;
		virtual bool create(uint32_t orderID, orderSys::common::orderState state = orderSys::common::orderState::Pending) = 0;
		virtual const std::map<uint32_t, common::orderState>& getData() const = 0;
		virtual bool remove(uint32_t orderID) = 0;
	};
}
