#pragma once

// ============================================================
// 核心执行层（OrderSM）
//
// 系统的底层操作部分，所有状态变更必须经过这里
// 上层（OrderDomain）翻译业务语义，下层（IStorage）负责数据存取，本层负责构建系统的对外接口
//
// 核心机制 —— 动作注入：
//   通过 setAction 注入事件动作（eventActions）和状态入口动作（stateActions）
//
// 基本操作：
//   查询   —— getState / hasOrder / getAllOrders
//   转移   —— processorAction（唯一合法的状态变更入口）
//   增删   —— createOrder / removeOrder
// ============================================================

#include "orderSys/common/orderState.hpp"
#include "orderSys/common/orderEvent.hpp"
#include "orderSys/common/orderMatrix.hpp"
#include "orderSys/contracts/IStorage.hpp"

#include <map>
#include <functional>
#include <memory>
#include <array>

using namespace orderSys;
namespace orderSys::core
{
	class OrderSM
	{
	private:
		
		const std::array<std::array<orderSys::common::orderState, 5>, 6>& matrixRef = orderSys::common::orderMatrix; 
		std::map<orderSys::common::orderState, std::function<void()>> stateActions;
		std::map<orderSys::common::orderEvent, std::function<void()>> eventActions;
		std::shared_ptr<contracts::IStorage> storage = nullptr;
		
	public:
		
		explicit OrderSM(std::shared_ptr<contracts::IStorage> storage);
		
		void setAction(std::map<orderSys::common::orderState, std::function<void()>> actions);

		void setAction(std::map<orderSys::common::orderEvent, std::function<void()>> actions);
		
		orderSys::common::orderState getState(uint32_t orderID) const;
		
		bool processorAction(uint32_t orderID, orderSys::common::orderEvent event);
		
		bool hasOrder(uint32_t orderID) const;
		
		bool createOrder(uint32_t orderID);

		const std::map<uint32_t, common::orderState>& getAllOrders() const;

		bool removeOrder(uint32_t orderID);
	};
}
