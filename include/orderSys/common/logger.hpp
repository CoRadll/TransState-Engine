#pragma once

#include <string>
#include <cstdint>

namespace orderSys::common::logger 
{
void init(const std::string& filePath, const std::string& logLevel);

void info(uint32_t orderID, const std::string& message);
void info(const std::string& message);
void error(uint32_t orderID, const std::string& message);
void error(const std::string& message);
void system(const std::string& message);
}