#pragma once

#include <map>
#include <string>
#include <cstdint>
#include <fstream>
#include "orderSys/contracts/IStorage.hpp"

using namespace orderSys;
namespace orderSys::core
{
	class FileStorage : public contracts::IStorage
	{
	private:
		std::map<uint32_t, common::orderState> data;
		std::string filePath;
		
		void writeData(std::ofstream& out, uint32_t id, common::orderState state);
		bool readData(std::ifstream& in, uint32_t& id, common::orderState& state);
		void flush();
		void loadFile();
		
	public:
		explicit FileStorage(const std::string& path);
		
		common::orderState load(uint32_t orderID) const override;
		void save(uint32_t orderID, common::orderState state) override;
		bool create(uint32_t orderID, common::orderState state = common::orderState::Pending) override;
		const std::map<uint32_t, common::orderState>& getData() const override;
		bool remove(uint32_t orderID) override;
	};
}
