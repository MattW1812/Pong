#include "WindowsAPI.h"

namespace Pong
{
	WindowsAPI::WindowsAPI()
	{
		m_HInstance = GetModuleHandleA(NULL);

		// Setup the clock
		LARGE_INTEGER frequency;
		QueryPerformanceFrequency(&frequency);
		m_Frequency = frequency.QuadPart;

		LARGE_INTEGER time;
		QueryPerformanceCounter(&time);
		m_StartTime = time.QuadPart;
	}

	WindowsAPI::~WindowsAPI()
	{

	}

	std::unique_ptr<Surface> WindowsAPI::_CreateSurface(const SurfaceProperties& surfaceProps)
	{
		return std::make_unique<WindowsWindow>(m_HInstance, surfaceProps);
	}

	void WindowsAPI::_PollEvents()
	{
		MSG msg = {};

		// See PeekMessage vs GetMessage below
		while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessageA(&msg);

			if (msg.message == WM_QUIT)
			{
				// Application should quit
			}
		}
	}

	void WindowsAPI::_SetEventCallback(bool(*callback)(Event event))
	{
		m_EventCallback = callback;
	}

	double WindowsAPI::_GetTime()
	{
		// https://learn.microsoft.com/en-us/windows/win32/sysinfo/acquiring-high-resolution-time-stamps
		LARGE_INTEGER time;
		QueryPerformanceCounter(&time);

		// We have to multiply first to keep the precision
		double microseconds = ((time.QuadPart - m_StartTime) * 1'000'000) / m_Frequency;

		return microseconds / 1'000;  // We're using milliseconds
	}

	void WindowsAPI::_Sleep(uint64_t milliseconds)
	{
		Sleep(milliseconds);
	}
}