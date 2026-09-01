#include "orderSys/domain/init.hpp"
#include "orderSys/core/fileStorage.hpp"
#include "orderSys/core/memoryStorage.hpp"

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
        return config;  // 文件不存在，返回空 map，调用方使用默认值
    }
    
    std::string line;
    while (std::getline(file, line)) {
        // 去除行首尾空白（简单处理）
        line.erase(line.begin(), std::find_if(line.begin(), line.end(), 
            [](unsigned char ch) { return !std::isspace(ch); }));
        line.erase(std::find_if(line.rbegin(), line.rend(), 
            [](unsigned char ch) { return !std::isspace(ch); }).base(), line.end());
        
        // 跳过空行
        if (line.empty()) continue;
        
        // 跳过注释行（# 开头）
        if (line[0] == '#') continue;
        
        // 查找 '='
        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) continue;
        
        // 提取键和值
        std::string key = line.substr(0, eqPos);
        std::string value = line.substr(eqPos + 1);
        
        // 去除键和值的首尾空白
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
    
    // 读取 storage 配置，默认 file
    std::string storageType = "file";
    auto itStorage = config.find("storage");
    if (itStorage != config.end()) {
        storageType = itStorage->second;
    }
    
    // 读取 data_file 配置，默认 orders.dat
    std::string dataFile = "orders.dat";
    auto itDataFile = config.find("data_file");
    if (itDataFile != config.end()) {
        dataFile = itDataFile->second;
    }
    
    // 根据配置创建存储对象
    std::shared_ptr<contracts::IStorage> storage;
    if (storageType == "memory") {
        storage = std::make_shared<core::memoryStorage>();
    } else {
        // 默认使用 fileStorage
        storage = std::make_shared<core::fileStorage>(dataFile);
    }
    
    static core::orderSM sm(storage);
    return core::OrderDomain(sm);
}

} // namespace orderSys::domain