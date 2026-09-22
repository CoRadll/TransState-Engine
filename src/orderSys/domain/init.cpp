#include "orderSys/domain/init.hpp"
#include "orderSys/core/fileStorage.hpp"
#include "orderSys/core/memoryStorage.hpp"
#include "orderSys/common/logger.hpp"
#include "orderSys/domain/exampleActions.hpp"

#include <fstream>
#include <string>
#include <map>
#include <algorithm>
#include <memory>

namespace orderSys::domain {
namespace {

// 读取配置文件，返回键值对 map
std::map<std::string, std::string> readConfig()
{
    std::map<std::string, std::string> config;
    std::ifstream file("configs/system.conf");
    
    if (!file.is_open()) {
        return config;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        line.erase(line.begin(), std::find_if(line.begin(), line.end(), 
            [](unsigned char ch) { return !std::isspace(ch); }));
        line.erase(std::find_if(line.rbegin(), line.rend(), 
            [](unsigned char ch) { return !std::isspace(ch); }).base(), line.end());
        
        if (line.empty()) continue;
        if (line[0] == '#') continue;
        
        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) continue;
        
        std::string key = line.substr(0, eqPos);
        std::string value = line.substr(eqPos + 1);
        
        key.erase(key.begin(), std::find_if(key.begin(), key.end(), 
            [](unsigned char ch) { return !std::isspace(ch); }));
        key.erase(std::find_if(key.rbegin(), key.rend(), 
            [](unsigned char ch) { return !std::isspace(ch); }).base(), key.end());
        value.erase(value.begin(), std::find_if(value.begin(), value.end(), 
            [](unsigned char ch) { return !std::isspace(ch); }));
        value.erase(std::find_if(value.rbegin(), value.rend(), 
            [](unsigned char ch) { return !std::isspace(ch); }).base(), value.end());
        
        config[key] = value;
    }
    
    return config;
}

} // unnamed namespace

core::OrderDomain createOrderSystem()
{
    auto config = readConfig();
    
    // ---------- 日志配置 ----------
    std::string logFile = "logs/system.log";
    auto itLogFile = config.find("log_file");
    if (itLogFile != config.end()) {
        logFile = itLogFile->second;
    }
    
    std::string logLevel = "info";
    auto itLogLevel = config.find("log_level");
    if (itLogLevel != config.end()) {
        logLevel = itLogLevel->second;
    }
    
    common::logger::init(logFile, logLevel);
    
    // ---------- 存储配置 ----------
    std::string storageType = "file";
    auto itStorage = config.find("storage");
    if (itStorage != config.end()) {
        storageType = itStorage->second;
    }
    
    std::string dataFile = "orders.dat";
    auto itDataFile = config.find("data_file");
    if (itDataFile != config.end()) {
        dataFile = itDataFile->second;
    }
    
    // ---------- 创建存储对象 ----------
    std::shared_ptr<contracts::IStorage> storage;
    if (storageType == "memory") {
        storage = std::make_shared<core::MemoryStorage>();
        common::logger::system("Storage backend: memory");
    } else {
        storage = std::make_shared<core::FileStorage>(dataFile);
        common::logger::system("Storage backend: file (" + dataFile + ")");
    }
    
    static core::OrderSM sm(storage);
    sm.setAction(getExampleEventActions());
    common::logger::system("System initialized.");
    return core::OrderDomain(sm);
}

} // namespace orderSys::domain