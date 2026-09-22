#include "orderSys/domain/exampleActions.hpp"

using namespace orderSys;
namespace orderSys::domain
{
    std::map<common::orderEvent, std::function<void()>> getExampleEventActions()
    {
        return {
            { common::orderEvent::Pay,     [](){} },
            { common::orderEvent::Ship,    [](){} },
            { common::orderEvent::Confirm, [](){} },
            { common::orderEvent::Cancel,  [](){} },
            { common::orderEvent::Refund,  [](){} },
        };
    }
}