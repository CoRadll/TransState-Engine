#include "orderSys/core/fileStorage.hpp"
#include "orderSys/common/logger.hpp"
#include <fstream>
#include <stdexcept>

using namespace orderSys;
namespace orderSys::core
{
	//private
	void FileStorage::writeData(std::ofstream& out, uint32_t id, common::orderState state)
	{
		uint8_t rawState = static_cast<uint8_t>(state);
		out.write(reinterpret_cast<const char*>(&id), sizeof(id));
		out.write(reinterpret_cast<const char*>(&rawState), sizeof(rawState));
	}
	
	bool FileStorage::readData(std::ifstream& in, uint32_t& id, common::orderState& state)
	{
		uint8_t rawState;
		if(!in.read(reinterpret_cast<char*>(&id), sizeof(id)))
			return false;
		
		if(!in.read(reinterpret_cast<char*>(&rawState),sizeof(rawState)))
			return false;
		
		state = static_cast<common::orderState>(rawState);
		return (static_cast<int>(state) >=0 && static_cast<int>(state) <= 4);
	}
	
	void FileStorage::flush()
	{
		std::ofstream out(filePath, std::ios::binary);
		if(!out.is_open())
			throw std::runtime_error("flush error: "+ filePath);
		
		for(const auto& [id, state]: data)
			writeData(out, id, state);
		
		out.close();
	}
	
	void FileStorage::loadFile()
	{
		std::ifstream in(filePath, std::ios::binary);
		if(!in.is_open())
		{
			common::logger::system("No data file found, starting fresh.");
			return;
		}
			
		
		uint32_t id;
		common::orderState state;
		while(readData(in, id, state))
			data[id] = state;
		
		in.close();
		common::logger::system("Loaded " + std::to_string(data.size()) + " orders from " + filePath + ".");
	}
	//public
	FileStorage::FileStorage(const std::string& path)
	:filePath(path)
	{
		loadFile();
	}
	
	common::orderState FileStorage::load(uint32_t orderID) const
	{
		auto itState = this->data.find(orderID);
		if(itState == this->data.end())
			return common::orderState::Invalid;
		else
			return itState->second;
	}
	
	void FileStorage::save(uint32_t orderID, common::orderState state)
	{
		auto itState = this->data.find(orderID);
		if(itState != this->data.end())
		{
			itState->second = state;
			flush();
		}
	}
	
	bool FileStorage::create(uint32_t orderID, common::orderState state)
	{
		auto [it, inserted] = this->data.insert({orderID, state});
		if(inserted)
			flush();
		return inserted;
	}

	const std::map<uint32_t, common::orderState>& FileStorage::getData() const
	{
		return data;
	}
    bool FileStorage::remove(uint32_t orderID)
    {
        if(this->data.erase(orderID) > 0)
		{
			flush();
			return true;
		}
		else 
			return false;
    }
}
