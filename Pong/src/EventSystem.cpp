#include "EventSystem.h"

namespace Pong
{
	std::map<EventType, std::vector<bool(*)(EventData)>> EventSystem::m_Listeners;

	void EventSystem::Dispatch(EventType type, EventData data)
	{
		auto listeners = m_Listeners[type];
		for (auto listener : listeners)
			if (listener(data))
				return;
	}

	void EventSystem::Listen(EventType type, bool(*eventCallback)(EventData))
	{
		m_Listeners[type].push_back(eventCallback);
	}

	void EventSystem::StopListening(EventType type, bool(*eventCallback)(EventData))
	{
		m_Listeners[type].erase(std::find(m_Listeners[type].begin(), m_Listeners[type].end(), eventCallback));
	}
}