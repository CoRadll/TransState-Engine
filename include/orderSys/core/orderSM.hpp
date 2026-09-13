#pragma once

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
	class orderSM
	{
	private:
		
		const std::array<std::array<orderSys::common::orderState, 5>, 6>& matrixRef = orderSys::common::orderMatrix; 
		std::map<orderSys::common::orderState, std::function<void()>> stateActions;
		std::map<orderSys::common::orderEvent, std::function<void()>> eventActions;
		std::shared_ptr<contracts::IStorage> storage = nullptr;
		
	public:
		
		explicit orderSM(std::shared_ptr<contracts::IStorage> storage);
		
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
