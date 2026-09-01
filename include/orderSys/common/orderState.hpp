#pragma once

namespace orderSys::common
{
	enum class orderState
	{
		Pending,
		Paid,
		Shipped,
		Completed,
		Cancelled,
		Invalid
	};
}

