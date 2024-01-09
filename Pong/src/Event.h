#pragma once

namespace Pong
{
	struct Event
	{
		enum class Type
		{
			WindowClose,

			KeyPressed, KeyReleased
		};
	};
}