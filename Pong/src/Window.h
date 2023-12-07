#pragma once

#include "Common.h"

#include <Windows.h>

namespace Pong
{
	class Window
	{
	public:
		static bool Create();
		static void Destory();
		static void PollEvents();

	private:
		static LRESULT ProcessMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	private:
		static HWND m_Handle;
	};
}
