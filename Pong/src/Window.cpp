#include "Window.h"

namespace Pong
{
	HWND Window::m_Handle = NULL;  // See links below for explanation
	// https://stackoverflow.com/questions/185844/how-to-initialize-private-static-data-members-in-a-header-file
	// https://stackoverflow.com/questions/70054587/why-c-static-data-members-are-needed-to-define-but-non-static-data-members-do

	bool Window::Create()
	{
		HINSTANCE instance = GetModuleHandleA(NULL);

		WNDCLASSEXA windowClass = {};
		windowClass.cbSize = sizeof(WNDCLASSEXA);
		windowClass.lpfnWndProc = ProcessMessage;
		windowClass.hInstance = instance;
		windowClass.hIcon = LoadIcon(instance, IDI_APPLICATION);
		windowClass.lpszClassName = "PongWindow";

		RegisterClassExA(&windowClass);

		DWORD style = WS_SYSMENU | WS_CAPTION;
		m_Handle = CreateWindowExA(
			NULL,  // No Ex Styles
			"PongWindow",
			"Pong",
			style,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			640,
			640,
			NULL,  // No parent window
			NULL,  // No window menu
			instance,
			NULL
		);

		if (!m_Handle)
			return false;

		ShowWindow(m_Handle, SW_NORMAL);

		return true;
	}

	void Window::Destory()
	{
		if (m_Handle)
		{
			DestroyWindow(m_Handle);
			m_Handle = NULL;
		}
	}

	void Window::PollEvents()
	{
		if (m_Handle)
		{
			MSG msg;

			// See PeekMessage vs GetMessage below
			while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
			{
				TranslateMessage(&msg);
				DispatchMessageA(&msg);
			}
		}
	}

	LRESULT Window::ProcessMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		return DefWindowProcA(hwnd, msg, wParam, lParam);
	}
}


// --- PeekMessage vs GetMessage ---
// GetMessage and PeekMessage do two different things.
// GetMessage gets the message at the top of the queue or waits until there is one to get.
// PeekMessage with PM_REMOVE option looks to see if there is a message if there is, it gets it otherwise it return false.
// We use PeekMessage with PM_REMOVE option so we don't sit and wait around for a message to appear.
// We also don't PeekMessage first and then GetMessage if PeekMessage is true because using PeekMessage with PM_REMOVE option is one 
// function call and therefore faster :).
// We pass NULL so we get all messages on the thread rather than the one just for our window because WM_QUIT does not have a specific window
// so we pass NULL so we can still get that message
// https://www.gamedev.net/forums/topic/580218-peekmessage-and-getmessage-not-quitting-the-message-loop/