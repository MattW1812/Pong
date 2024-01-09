#include "WindowsWindow.h"

#include <GL/glew.h>
#include <GL/wglew.h>  // Windows specific functions

namespace Pong
{
	static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		switch (msg)
		{
		case WM_CLOSE:
			// Application should close
			return 0;

		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		}

		return DefWindowProcA(hwnd, msg, wParam, lParam);
	}

	WindowsWindow::WindowsWindow(HINSTANCE hInstance, const SurfaceProperties& surfaceProps)
	{
		WNDCLASSEXA wc = {};
		wc.cbSize = sizeof(WNDCLASSEXA);
		wc.lpfnWndProc = WindowProc;
		wc.hInstance = hInstance;
		wc.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
		wc.hCursor = LoadCursor(hInstance, IDC_ARROW);
		wc.lpszClassName = "PongWindow";  // Window class string

		if (RegisterClassExA(&wc) == 0)
		{
			fprintf(stderr, "RegisterClassExA failed.\n");
			return;
		}

		m_HWnd = CreateWindowExA(
			NULL,					  // No extra styles
			"PongWindow",			  // Window class string. Must be the same as the one above
			surfaceProps.Title,	      // Window title
			WS_SYSMENU | WS_CAPTION,  // Window styles
			CW_USEDEFAULT,            // X position of the window
			CW_USEDEFAULT,			  // Y position of the window
			surfaceProps.Width,		  // Width
			surfaceProps.Height,      // Height
			NULL,					  // No parent window
			NULL,					  // No window menu
			hInstance,				  // The applications HINSTANCE
			NULL
		);

		if (m_HWnd == NULL)
		{
			fprintf(stderr, "CreateWindowExA failed.\n");
			return;
		}

		PIXELFORMATDESCRIPTOR pfd = {};
		pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
		pfd.nVersion = 1;
		pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL;
		pfd.iPixelType = LPD_TYPE_RGBA;
		pfd.cColorBits = 32;
		pfd.cDepthBits = 24;
		pfd.cStencilBits = 8;

		m_HDC = GetDC(m_HWnd);

		if (m_HDC == NULL)
		{
			fprintf(stderr, "GetDC failed.\n");
			return;
		}

		int32_t pfdn = ChoosePixelFormat(m_HDC, &pfd);
		if (pfdn == 0)
		{
			fprintf(stderr, "No pixel format that matches that description.\n");
			return;
		}

		if (SetPixelFormat(m_HDC, pfdn, &pfd) == FALSE)
		{
			fprintf(stderr, "SetPixelFormat failed.\n");
			return;
		}

		m_HGLRC = wglCreateContext(m_HDC);
		if (m_HGLRC == NULL)
		{
			fprintf(stderr, "wglCreateContext failed.\n");
			return;
		}

		if (wglMakeCurrent(m_HDC, m_HGLRC) == FALSE)
		{
			fprintf(stderr, "wglMakeCurrent failed.\n");
			return;
		}

		if (glewInit() != GLEW_OK)
		{
			fprintf(stderr, "glewInit failed.\n");
			return;
		}

		// Enables V-Sync, Use 0 to disable
		wglSwapIntervalEXT(1);

		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glEnable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);

		printf("GL_VENDOR: %s\n", glGetString(GL_VENDOR));
		printf("GL_RENDERER: %s\n", glGetString(GL_RENDERER));
		printf("GL_VERSION: %s\n", glGetString(GL_VERSION));
		printf("GL_SHADING_LANGUAGE_VERSION: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
		//printf("%s", glGetString(GL_EXTENSIONS));

		if (ShowWindow(m_HWnd, SW_NORMAL) != 0)
		{
			fprintf(stderr, "ShowWindow: Window was already visible.\n");
			return;
		}

		// Proabably went a bit mad with the if checks but its not like this is a piece of code that needs to be super performant.
	}

	WindowsWindow::~WindowsWindow()
	{
		if (m_HGLRC)
			wglDeleteContext(m_HGLRC);

		if (m_HWnd)
			DestroyWindow(m_HWnd);
	}

	void WindowsWindow::Present() const
	{
		if (SwapBuffers(m_HDC) == FALSE)
			fprintf(stderr, "SwapBuffers failed.\n");
	}
}