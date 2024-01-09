#pragma once

#include "Common.h"

#include "Platform/PlatformAPI.h"

#include "WindowsWindow.h"

#include <Windows.h>

namespace Pong
{
	class WindowsAPI : public PlatformAPI
	{
	public:
		WindowsAPI();
		~WindowsAPI();

		std::unique_ptr<Surface> _CreateSurface(const SurfaceProperties& surfaceProps) override;

		void _PollEvents() override;
		void _SetEventCallback(bool(*callback)(Event event)) override;

		double _GetTime() override;

		void _Sleep(uint64_t milliseconds) override;

	private:
		HINSTANCE m_HInstance;
		uint64_t m_Frequency;
		uint64_t m_StartTime;

		bool(*m_EventCallback)(Event event);

	};
}