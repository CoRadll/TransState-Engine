#pragma once
// ============================================================
// 业务翻译层（OrderDomain）
//
// 本类负责把用户可理解的业务操作翻译为 OrderSM 能处理的事件，
// 隔离上层调用者与引擎内部细节。
//
// 对外提供的业务方法：
//   doCreate / doPay / doShip / doConfirm / doCancel
//   doRefund / doStatus / doRemove / doListAll
// ============================================================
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
		core::OrderSM& sm;
		common::ActionReturn transition(uint32_t id, common::orderEvent event, const std::string& actionName);
		
	public:
		explicit OrderDomain(core::OrderSM& sm);
		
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
