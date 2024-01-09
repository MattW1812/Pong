#pragma once

#include "Common.h"

#include "Surface.h"

#include <Windows.h>

namespace Pong
{
	class WindowsWindow : public Surface
	{
	public:
		WindowsWindow(HINSTANCE hInstance, const SurfaceProperties& surfaceProps);
		~WindowsWindow();

		void Present() const override;

		inline uint32_t GetWidth() const { return m_SurfaceProps.Width; }
		inline uint32_t GetHeight() const { return m_SurfaceProps.Height; }

	private:
		HWND m_HWnd;
		HDC m_HDC;
		HGLRC m_HGLRC;

		SurfaceProperties m_SurfaceProps;
	};
}