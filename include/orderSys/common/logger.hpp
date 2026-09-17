#pragma once
// ============================================================
// 日志系统（logger）
//
// 将系统运行中的关键事件写入日志文件，支持三级过滤：
//   info  —— 记录所有动作（info + error + system）
//   error —— 仅记录出错操作（error + system）
//   none  —— 关闭日志
//
// 日志分两类：
//   订单相关 —— 带 orderID，记录具体订单的业务动作
//   系统相关 —— system()，记录存储类型、数据加载等全局事件，不受 info/error 级别限制
// ============================================================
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