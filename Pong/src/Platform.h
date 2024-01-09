#pragma once

#include "Common.h"

#include "Platform/PlatformAPI.h"
#include "Surface.h"

namespace Pong
{
	class Platform
	{
	public:
		static bool Init();
		static void Shutdown();

		static std::unique_ptr<Surface> CreateSurface(const SurfaceProperties& windowProps);

		static void PollEvents();
		static void SetEventCallback(bool(*callback)(Event event));

		static float GetTime();

		static void Sleep(uint64_t milliseconds);

	private:
		static std::unique_ptr<PlatformAPI> s_PlatformAPI;
	};
}