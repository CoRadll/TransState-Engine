#pragma once

#include <map>
#include <cstdint>
#include "orderSys/contracts/IStorage.hpp"

using namespace orderSys;
namespace orderSys::core
{
	class MemoryStorage : public contracts::IStorage
	{
	private:
		std::map<uint32_t, common::orderState> data;
		
	public:
		common::orderState load(uint32_t orderID) const override;
		void save(uint32_t orderID, common::orderState state) override;
		bool create(uint32_t orderID, common::orderState state = common::orderState::Pending) override;
		const std::map<uint32_t, common::orderState>& getData() const override;
		bool remove(uint32_t orderID) override;
	};
}
