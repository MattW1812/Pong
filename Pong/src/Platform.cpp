#include "Platform.h"

namespace Pong
{
	std::unique_ptr<PlatformAPI> Platform::s_PlatformAPI;

	bool Platform::Init()
	{
		s_PlatformAPI = PlatformAPI::Create();
		return false;
	}

	void Platform::Shutdown()
	{
	}

	std::unique_ptr<Surface> Platform::CreateSurface(const SurfaceProperties& surfaceProps)
	{
		return s_PlatformAPI->_CreateSurface(surfaceProps);
	}

	void Platform::PollEvents()
	{
		s_PlatformAPI->_PollEvents();
	}
	void Platform::SetEventCallback(bool(*callback)(Event event))
	{
		s_PlatformAPI->_SetEventCallback(callback);
	}

	float Platform::GetTime()
	{
		return s_PlatformAPI->_GetTime();
	}

	void Platform::Sleep(uint64_t milliseconds)
	{
		return s_PlatformAPI->_Sleep(milliseconds);
	}
}