#pragma once

#include "Common.h"

#include "Event.h"

#include "Surface.h"

namespace Pong
{
	// Abstract class / Interface to be defined per platform
	// _ prefix to avoid name clashes with platform specific functions
	class PlatformAPI
	{
	public:
		virtual ~PlatformAPI() = default;

		virtual std::unique_ptr<Surface> _CreateSurface(const SurfaceProperties& surfaceProps) = 0;

		virtual void _PollEvents() = 0;
		virtual void _SetEventCallback(bool(*callback)(Event event));

		virtual double _GetTime() = 0;

		virtual void _Sleep(uint64_t milliseconds) = 0;

		static std::unique_ptr<PlatformAPI> Create();
	};
}