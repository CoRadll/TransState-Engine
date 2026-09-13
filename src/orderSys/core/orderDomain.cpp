#include "orderSys/core/orderDomain.hpp"

#include <string>

using namespace orderSys;
namespace orderSys::core
{
	//private
	common::ActionReturn OrderDomain::transition(uint32_t id, common::orderEvent event, const std::string& actionName)
	{
		bool result = sm.processorAction(id, event);
		if(result)
			return {true, "Order " + std::to_string(id) + " " + actionName+ " successfully."};
		else
			return {false, "Order " + std::to_string(id) + " " + actionName+ " failed."};
	}
	//public
	OrderDomain::OrderDomain(core::orderSM& sm)
	:sm(sm)
	{

	}

	std::string OrderDomain::stateToString(common::orderState state)
	{
		std::string stateString;
		switch (state) 
		{
		case common::orderState::Pending:
			stateString = "Pending";
			break;
		case common::orderState::Paid:
			stateString = "Paid";
			break;
		case common::orderState::Shipped:
			stateString = "Shipped";
			break;
		case common::orderState::Completed:
			stateString = "Completed";
			break;
		case common::orderState::Cancelled:
			stateString = "Cancelled";
			break;
		case common::orderState::Invalid:
			stateString = "Invalid";
			break;
		default:
			stateString = "Unknown";
			break;
		}
		return stateString;
	}
	
	common::ActionReturn OrderDomain::doCreate(uint32_t id)
	{
		if(sm.hasOrder(id))
			return {false, "Order " + std::to_string(id) + " already exists."};
		else
		{
			sm.createOrder(id);
			return {true, "Order " + std::to_string(id) + " created successfully."};
		}
	}
	
	common::ActionReturn OrderDomain::doPay(uint32_t id)
	{
		return transition(id, common::orderEvent::Pay, "paid");
	}
	
	common::ActionReturn OrderDomain::doShip(uint32_t id)
	{
		return transition(id, common::orderEvent::Ship, "shipped");
	}
	
	common::ActionReturn OrderDomain::doConfirm(uint32_t id)
	{
		return transition(id, common::orderEvent::Confirm, "confirmed");
	}
	
	common::ActionReturn OrderDomain::doCancel(uint32_t id)
	{
		return transition(id, common::orderEvent::Cancel, "cancelled");
	}
	
	common::ActionReturn OrderDomain::doRefund(uint32_t id)
	{
		return transition(id, common::orderEvent::Refund, "refunded");
	}
	
	common::ActionReturn OrderDomain::doStatus(uint32_t id)
	{
		common::orderState state = sm.getState(id);
		std::string stateName = stateToString(state);
		if(state == common::orderState::Invalid)
			return {false, "Order "+ std::to_string(id)+ " not found."};
		else
			return {true, "Order "+ std::to_string(id)+ " is "+ stateName+ "."};
	}
    common::ActionReturn OrderDomain::doRemove(uint32_t id)
    {
        if(sm.hasOrder(id))
		{
			if(sm.removeOrder(id))
				return {true, "Order "+ std::to_string(id)+ " is removed."};
			else
				return {false, "Failed to remove order "+ std::to_string(id)+ "."};
		}
		else
			return {false, "Order "+ std::to_string(id)+ " not found."};
    }
    common::ActionReturn OrderDomain::doListAll()
    {
        const auto& allOrders = sm.getAllOrders();
		if(allOrders.empty())
			return {true, "No orders."};
		else
		{
			std::string message;
			for (const auto& [id, state] : allOrders)
			{
				message = message + std::to_string(id) + " " + stateToString(state) + "\n";
			}
			return{true, message+ "Total "+ std::to_string(allOrders.size())+ " orders."};
		}
    }
}
