#include "orderSys/common/toString.hpp"

namespace orderSys::common
{
    std::string stateToString(common::orderState state)
    {
        std::string stateString;
		switch (state) 
		{
            case common::orderState::Pending:
                stateString = "Pending";
                break;
            case common::orderState::Paid:
                stateString = "Paid";
                break;
            case common::orderState::Shipped:
                stateString = "Shipped";
                break;
            case common::orderState::Completed:
                stateString = "Completed";
                break;
            case common::orderState::Cancelled:
                stateString = "Cancelled";
                break;
            case common::orderState::Invalid:
                stateString = "Invalid";
                break;
            default:
                stateString = "Unknown";
                break;
		}
		return stateString;
    }

    std::string eventToString(common::orderEvent event)
    {
        std::string eventString;
        switch (event)
        {
            case common::orderEvent::Pay:
                eventString = "Pay";
                break;
            case common::orderEvent::Ship:
                eventString = "Ship";
                break;
            case common::orderEvent::Confirm:
                eventString = "Confirm";
                break;
            case common::orderEvent::Cancel:
                eventString = "Cancel";
                break;
            case common::orderEvent::Refund:
                eventString = "Refund";
                break;
            default:
                eventString = "Unknown";
                break;
        }
        return eventString;
    }
}