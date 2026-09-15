#pragma once

#include "orderSys/common/orderState.hpp"
#include "orderSys/common/orderEvent.hpp"
#include <string>

namespace orderSys::common
{
    std::string stateToString(common::orderState state);
    std::string eventToString(common::orderEvent event);
}