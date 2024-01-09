#include "PlatformAPI.h"

#include "Windows/WindowsAPI.h"

namespace Pong
{
	std::unique_ptr<PlatformAPI> PlatformAPI::Create()
	{
		return std::make_unique<WindowsAPI>();
	}
}