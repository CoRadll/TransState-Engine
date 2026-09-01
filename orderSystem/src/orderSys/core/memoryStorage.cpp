#include "orderSys/core/memoryStorage.hpp"

using namespace orderSys;
namespace orderSys::core
{
	common::orderState memoryStorage::load(uint32_t orderID) const 
	{
		auto itState = this->data.find(orderID);
		if(itState == this->data.end())
			return common::orderState::Invalid;
		else
			return itState->second;
	}
	
	void memoryStorage::save(uint32_t orderID, common::orderState state) 
	{
		auto itState = this->data.find(orderID);
		if(itState != this->data.end())
			itState->second = state;
	}
	
	bool memoryStorage::create(uint32_t orderID, common::orderState state) 
	{
		auto [it, inserted] = data.insert({orderID, state});
		return inserted;
	}

}
