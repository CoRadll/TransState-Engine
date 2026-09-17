#include "orderSys/core/orderSM.hpp"
#include "orderSys/common/logger.hpp"
#include "orderSys/common/toString.hpp"

using namespace orderSys;
namespace orderSys::core
{
	OrderSM::OrderSM(std::shared_ptr<contracts::IStorage> storage)
	{
		this->storage = storage;
	}
	
	void OrderSM::setAction(std::map<common::orderState, std::function<void()>> actions)
	{
		this->stateActions = actions;
	}
	
	void OrderSM::setAction(std::map<common::orderEvent, std::function<void()>> actions)
	{
		this->eventActions = actions;
	}
	
	common::orderState OrderSM::getState(uint32_t orderID) const
	{
		return storage->load(orderID);
	}
	
	bool OrderSM::processorAction(uint32_t orderID, common::orderEvent event)
	{	
		if (!storage)
		{
			common::logger::system("storage not found.");
			return false;
		}
		common::orderState state = getState(orderID);
		if(state == common::orderState::Invalid)
		{
			common::logger::error(orderID, "not found.");
			return false;
		}
			
		size_t row = static_cast<size_t>(state);
		size_t col = static_cast<size_t>(event);
		common::orderState nextState = matrixRef[row][col];
		
		if(nextState == common::orderState::Invalid)
		{
			common::logger::error(orderID, "invalid transition: " + common::stateToString(state) + " + " + common::eventToString(event));
			return false;
		}
			
		else
		{
			auto itEvent = eventActions.find(event);
			if(itEvent != eventActions.end())
				itEvent->second();
			
			auto itState = stateActions.find(nextState);
			if(itState != stateActions.end())
				itState->second();
			
			storage->save(orderID, nextState);
			common::logger::info(orderID, "from " + common::stateToString(state) + " to " + common::stateToString(nextState));
			return true;
		}
	}
	
	bool OrderSM::hasOrder(uint32_t orderID) const
	{
		return this->storage->load(orderID) != common::orderState::Invalid;
	}
	
	bool OrderSM::createOrder(uint32_t orderID)
	{
		bool result = this->storage->create(orderID);
		if(result)
			common::logger::info(orderID, "created.");
		else
			common::logger::error(orderID, "failed to create.");
		return result;
	}

    const std::map<uint32_t, common::orderState> &OrderSM::getAllOrders() const
    {
        return this->storage->getData();
    }
    bool OrderSM::removeOrder(uint32_t orderID)
    {
		bool result = this->storage->remove(orderID);
		if(result)
			common::logger::info(orderID, "removed.");
		else
			common::logger::error(orderID, "failed to remove.");
        return result;
    }
}
