#include "orderSys/core/memoryStorage.hpp"

using namespace orderSys;
namespace orderSys::core
{
	common::orderState MemoryStorage::load(uint32_t orderID) const 
	{
		auto itState = this->data.find(orderID);
		if(itState == this->data.end())
			return common::orderState::Invalid;
		else
			return itState->second;
	}
	
	void MemoryStorage::save(uint32_t orderID, common::orderState state) 
	{
		auto itState = this->data.find(orderID);
		if(itState != this->data.end())
			itState->second = state;
	}
	
	bool MemoryStorage::create(uint32_t orderID, common::orderState state) 
	{
		auto [it, inserted] = this->data.insert({orderID, state});
		return inserted;
	}

    const std::map<uint32_t, common::orderState> &MemoryStorage::getData() const
    {
        return data;
    }
    bool MemoryStorage::remove(uint32_t orderID)
    {

        return this->data.erase(orderID) > 0;
    }
}
