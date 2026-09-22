#pragma once

#include "orderSys/common/orderEvent.hpp"

#include <map>
#include <functional>

using namespace orderSys;
namespace orderSys::domain
{
    std::map<common::orderEvent, std::function<void()>> getExampleEventActions();
}