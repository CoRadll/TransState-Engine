#pragma once
// ============================================================
// 存储抽象接口（IStorage）
//
// 本接口定义所有存储实现必须提供的能力
// 对外提供的基础操作有：
// load / save / create / remove / getData
// 所有存储实现必须要有这些操作
// ============================================================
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
