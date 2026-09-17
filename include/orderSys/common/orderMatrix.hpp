#pragma once
// ============================================================
// 状态转移矩阵（State Transition Matrix）
//
// 本系统是一个表驱动（Table-Driven）的业务状态机引擎，用于管理订单从创建到完成的生命周期
// 本文件即为状态转移规则表
// 行：当前状态（orderState）
// 列：触发事件（orderEvent）
// 值：目标状态；Invalid 表示该转移非法
//
// 设计意图：用二维数组查表代替 if-else/switch，状态转移时间复杂度O(1)
// 新增状态或事件只需修改此矩阵，引擎（OrderSM）无需改动。
// ============================================================
#include "orderEvent.hpp"
#include "orderState.hpp"
#include <array>

namespace orderSys::common
{
	constexpr const std::array<std::array<orderState, 5>, 6> orderMatrix = 
	{{
		{orderState::Paid, orderState::Invalid, orderState::Invalid, orderState::Cancelled, orderState::Invalid},
		{orderState::Invalid, orderState::Shipped, orderState::Invalid, orderState::Cancelled, orderState::Cancelled},
		{orderState::Invalid, orderState::Invalid, orderState::Completed, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid}
	}};
}
