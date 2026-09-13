#include "orderSys/core/orderSM.hpp"

using namespace orderSys;
namespace orderSys::core
{
	orderSM::orderSM(std::shared_ptr<contracts::IStorage> storage)
	{
		this->storage = storage;
	}
	
	void orderSM::setAction(std::map<common::orderState, std::function<void()>> actions)
	{
		this->stateActions = actions;
	}
	
	void orderSM::setAction(std::map<common::orderEvent, std::function<void()>> actions)
	{
		this->eventActions = actions;
	}
	
	common::orderState orderSM::getState(uint32_t orderID) const
	{
		return storage->load(orderID);
	}
	
	bool orderSM::processorAction(uint32_t orderID, common::orderEvent event)
	{	
		if (!storage) return false; // 或 return common::orderState::Invalid;
		common::orderState state = getState(orderID);
		if(state == common::orderState::Invalid)
			return false;
		
		size_t row = static_cast<size_t>(state);
		size_t col = static_cast<size_t>(event);
		common::orderState nextState = matrixRef[row][col];
		
		if(nextState == common::orderState::Invalid)
			return false;
		else
		{
			auto itEvent = eventActions.find(event);
			if(itEvent != eventActions.end())
				itEvent->second();
			
			auto itState = stateActions.find(nextState);
			if(itState != stateActions.end())
				itState->second();
			
			storage->save(orderID, nextState);
			return true;
		}
	}
	
	bool orderSM::hasOrder(uint32_t orderID) const
	{
		return this->storage->load(orderID) != common::orderState::Invalid;
	}
	
	bool orderSM::createOrder(uint32_t orderID)
	{
		return this->storage->create(orderID);
	}

    const std::map<uint32_t, common::orderState> &orderSM::getAllOrders() const
    {
        return this->storage->getData();
    }
    bool orderSM::removeOrder(uint32_t orderID)
    {
        return this->storage->remove(orderID);
    }
}
