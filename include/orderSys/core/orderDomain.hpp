#pragma once

#include "orderSys/core/orderSM.hpp"
#include "orderSys/common/actionReturn.hpp"
#include <memory>
#include <string>

using namespace orderSys;
namespace orderSys::core
{
	class OrderDomain
	{
	private:
		core::orderSM& sm;
		common::ActionReturn transition(uint32_t id, common::orderEvent event, const std::string& actionName);
		
	public:
		explicit OrderDomain(core::orderSM& sm);
		//static std::string stateToString(common::orderState state);
		
		common::ActionReturn doCreate(uint32_t id);
		common::ActionReturn doPay(uint32_t id);
		common::ActionReturn doShip(uint32_t id);
		common::ActionReturn doConfirm(uint32_t id);
		common::ActionReturn doCancel(uint32_t id);
		common::ActionReturn doRefund(uint32_t id);
		common::ActionReturn doStatus(uint32_t id);
		common::ActionReturn doRemove(uint32_t id);
		common::ActionReturn doListAll();
	};
}
