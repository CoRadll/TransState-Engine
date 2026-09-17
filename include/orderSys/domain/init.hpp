#pragma once
// ============================================================
// 系统组装入口（init）
//
// 本文件是程序启动的唯一入口，负责按配置装配整个系统：
//   读取配置文件 → 初始化日志 → 创建存储后端 → 构造引擎 → 返回业务层
//
// createOrderSystem() 是外部唯一需要调用的函数，在main开头构建即可
// ============================================================
#include "orderSys/core/orderDomain.hpp"

using namespace orderSys;
namespace orderSys::domain 
{

core::OrderDomain createOrderSystem();

}