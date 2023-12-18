#pragma once

#include "Common.h"

#include "Keycodes.h"
#include "MouseButtons.h"

#include <map>
#include <vector>

namespace Pong
{
	enum class EventType
	{
		WindowClose, WindowResize, WindowFocus, WindowLostFocus,
		KeyPressed, KeyReleased,
		MouseButtonPressed, MouseButtonReleased, MouseMoved
	};

	struct ResizeData
	{
		uint32_t Width;
		uint32_t Height;
	};

	struct KeyData
	{
		Key Key;
	};

	struct MouseButtonData
	{
		MouseButton MouseButton;
	};

	struct MouseMovedData
	{
		uint32_t X;
		uint32_t Y;
	};

	struct EventData
	{
		union
		{
			ResizeData ResizeData;
			KeyData KeyData;
			MouseButtonData MouseButtonData;
			MouseMovedData MouseMovedData;
		};
	};

	class EventSystem
	{
	public:
		static void Dispatch(EventType type, EventData data);

		static void Listen(EventType type, bool(*eventCallback)(EventData));
		static void StopListening(EventType type, bool(*eventCallback)(EventData));

	private:
		static std::map<EventType, std::vector<bool(*)(EventData)>> m_Listeners;
	};
}