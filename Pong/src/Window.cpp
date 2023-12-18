#include "Window.h"

#include "EventSystem.h"

#include <windowsx.h>

namespace Pong
{
	// See Private static members below
	HWND Window::m_HWND;

	bool Window::Create()
	{
		HINSTANCE instance = GetModuleHandleA(NULL);

		WNDCLASSEXA windowClass = {};
		windowClass.cbSize = sizeof(WNDCLASSEXA);
		windowClass.style = NULL;
		windowClass.lpfnWndProc = WindowProc;
		windowClass.cbClsExtra = NULL;
		windowClass.cbWndExtra = NULL;
		windowClass.hInstance = instance;
		windowClass.hIcon = LoadIcon(instance, IDI_APPLICATION);
		windowClass.hCursor = LoadCursor(instance, IDC_ARROW);
		windowClass.hbrBackground = NULL;
		windowClass.lpszMenuName = NULL;
		windowClass.lpszClassName = "PongWindow";

		if (RegisterClassExA(&windowClass) == 0)
		{
			fprintf(stderr, "RegisterClassExA failed.\n");
			return false;
		}

		DWORD style = WS_SYSMENU | WS_CAPTION;

		m_HWND = CreateWindowExA(
			NULL,  // No Ex Styles
			"PongWindow",  // Window class string must be the same as the one above
			"Pong",  // Window title
			style,
			CW_USEDEFAULT,  // X pos of the window
			CW_USEDEFAULT,  // Y pos of the window
			640,  // Width
			640,  // Height
			NULL,  // No parent window
			NULL,  // No window menu
			instance,
			NULL
		);

		if (m_HWND == NULL)
		{
			fprintf(stderr, "CreateWindowExA failed.\n");
			return false;
		}

		ShowWindow(m_HWND, SW_NORMAL);

		return true;
	}

	void Window::Destory()
	{
		if (m_HWND)
		{
			DestroyWindow(m_HWND);
			m_HWND = NULL;
		}
	}

	LRESULT Window::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		EventData data = EventData();

		switch (msg)
		{
			case WM_CLOSE:
				EventSystem::Dispatch(EventType::WindowClose, data);
				return 0;

			case WM_SIZE:
			{
				UINT width = LOWORD(lParam);
				UINT height = HIWORD(lParam);
				data.ResizeData.Width = width;
				data.ResizeData.Height = height;
				EventSystem::Dispatch(EventType::WindowResize, data);
				return 0;
			}

			case WM_SETFOCUS:
				EventSystem::Dispatch(EventType::WindowFocus, data);
				printf("DEBUG: Window gained focused\n");
				return 0;

			case WM_KILLFOCUS:
				EventSystem::Dispatch(EventType::WindowLostFocus, data);
				printf("DEBUG: Window lost focused\n");
				return 0;

			case WM_KEYDOWN:
			case WM_SYSKEYDOWN:
				switch (wParam)
				{
					case VK_BACK:
						data.KeyData.Key = Key::Backspace;
						break;

					case VK_TAB:
						data.KeyData.Key = Key::Tab;
						break;

					case VK_RETURN:
						data.KeyData.Key = Key::Enter;
						break;

					case VK_SHIFT:
						data.KeyData.Key = Key::Shift;
						break;

					case VK_CONTROL:
						data.KeyData.Key = Key::Control;
						break;

					case VK_MENU:
						data.KeyData.Key = Key::Alt;
						break;

					case VK_CAPITAL:
						data.KeyData.Key = Key::CapsLock;
						break;

					case VK_ESCAPE:
						data.KeyData.Key = Key::Escape;
						break;

					case VK_SPACE:
						data.KeyData.Key = Key::Spacebar;
						break;

					case VK_PRIOR:
						data.KeyData.Key = Key::PageUp;
						break;

					case VK_NEXT:
						data.KeyData.Key = Key::PageDown;
						break;

					case VK_END:
						data.KeyData.Key = Key::End;
						break;

					case VK_HOME:
						data.KeyData.Key = Key::Home;
						break;

					case VK_LEFT:
						data.KeyData.Key = Key::LeftArrow;
						break;

					case VK_UP:
						data.KeyData.Key = Key::UpArrow;
						break;

					case VK_RIGHT:
						data.KeyData.Key = Key::RightArrow;
						break;

					case VK_DOWN:
						data.KeyData.Key = Key::DownArrow;
						break;

					case VK_INSERT:
						data.KeyData.Key = Key::Insert;
						break;

					case VK_DELETE:
						data.KeyData.Key = Key::Delete;
						break;

					case 0x30:
						data.KeyData.Key = Key::Zero;
						break;

					case 0x31:
						data.KeyData.Key = Key::One;
						break;

					case 0x32:
						data.KeyData.Key = Key::Two;
						break;

					case 0x33:
						data.KeyData.Key = Key::Three;
						break;

					case 0x34:
						data.KeyData.Key = Key::Four;
						break;

					case 0x35:
						data.KeyData.Key = Key::Five;
						break;

					case 0x36:
						data.KeyData.Key = Key::Six;
						break;

					case 0x37:
						data.KeyData.Key = Key::Seven;
						break;

					case 0x38:
						data.KeyData.Key = Key::Eight;
						break;

					case 0x39:
						data.KeyData.Key = Key::Nine;
						break;

					case 0x41:
						data.KeyData.Key = Key::A;
						break;

					case 0x42:
						data.KeyData.Key = Key::B;
						break;

					case 0x43:
						data.KeyData.Key = Key::C;
						break;

					case 0x44:
						data.KeyData.Key = Key::D;
						break;

					case 0x45:
						data.KeyData.Key = Key::E;
						break;

					case 0x46:
						data.KeyData.Key = Key::F;
						break;

					case 0x47:
						data.KeyData.Key = Key::G;
						break;

					case 0x48:
						data.KeyData.Key = Key::H;
						break;

					case 0x49:
						data.KeyData.Key = Key::I;
						break;

					case 0x4A:
						data.KeyData.Key = Key::J;
						break;

					case 0x4B:
						data.KeyData.Key = Key::K;
						break;

					case 0x4C:
						data.KeyData.Key = Key::L;
						break;

					case 0x4D:
						data.KeyData.Key = Key::M;
						break;

					case 0x4E:
						data.KeyData.Key = Key::N;
						break;

					case 0x4F:
						data.KeyData.Key = Key::O;
						break;

					case 0x50:
						data.KeyData.Key = Key::P;
						break;

					case 0x51:
						data.KeyData.Key = Key::Q;
						break;

					case 0x52:
						data.KeyData.Key = Key::R;
						break;

					case 0x53:
						data.KeyData.Key = Key::S;
						break;

					case 0x54:
						data.KeyData.Key = Key::T;
						break;

					case 0x55:
						data.KeyData.Key = Key::U;
						break;

					case 0x56:
						data.KeyData.Key = Key::V;
						break;

					case 0x57:
						data.KeyData.Key = Key::W;
						break;

					case 0x58:
						data.KeyData.Key = Key::X;
						break;

					case 0x59:
						data.KeyData.Key = Key::Y;
						break;

					case 0x5A:
						data.KeyData.Key = Key::Z;
						break;

					case VK_LWIN:
						data.KeyData.Key = Key::LeftWindows;
						break;

					case VK_RWIN:
						data.KeyData.Key = Key::RightWindows;
						break;

					case VK_NUMPAD0:
						data.KeyData.Key = Key::Keypad0;
						break;

					case VK_NUMPAD1:
						data.KeyData.Key = Key::Keypad1;
						break;

					case VK_NUMPAD2:
						data.KeyData.Key = Key::Keypad2;
						break;

					case VK_NUMPAD3:
						data.KeyData.Key = Key::Keypad3;
						break;

					case VK_NUMPAD4:
						data.KeyData.Key = Key::Keypad4;
						break;

					case VK_NUMPAD5:
						data.KeyData.Key = Key::Keypad5;
						break;

					case VK_NUMPAD6:
						data.KeyData.Key = Key::Keypad6;
						break;

					case VK_NUMPAD7:
						data.KeyData.Key = Key::Keypad7;
						break;

					case VK_NUMPAD8:
						data.KeyData.Key = Key::Keypad8;
						break;

					case VK_NUMPAD9:
						data.KeyData.Key = Key::Keypad9;
						break;

					case VK_MULTIPLY:
						data.KeyData.Key = Key::Multiply;
						break;

					case VK_ADD:
						data.KeyData.Key = Key::Add;
						break;

					case VK_SUBTRACT:
						data.KeyData.Key = Key::Subtract;
						break;

					case VK_DIVIDE:
						data.KeyData.Key = Key::Divide;
						break;

					case VK_F1:
						data.KeyData.Key = Key::F1;
						break;

					case VK_F2:
						data.KeyData.Key = Key::F2;
						break;

					case VK_F3:
						data.KeyData.Key = Key::F3;
						break;

					case VK_F4:
						data.KeyData.Key = Key::F4;
						break;

					case VK_F5:
						data.KeyData.Key = Key::F5;
						break;

					case VK_F6:
						data.KeyData.Key = Key::F6;
						break;

					case VK_F7:
						data.KeyData.Key = Key::F7;
						break;

					case VK_F8:
						data.KeyData.Key = Key::F8;
						break;

					case VK_F9:
						data.KeyData.Key = Key::F9;
						break;

					case VK_F10:
						data.KeyData.Key = Key::F10;
						break;

					case VK_F11:
						data.KeyData.Key = Key::F11;
						break;

					case VK_F12:
						data.KeyData.Key = Key::F12;
						break;

					case VK_F13:
						data.KeyData.Key = Key::F13;
						break;
							
					case VK_F14:
						data.KeyData.Key = Key::F14;
						break;

					case VK_F15:
						data.KeyData.Key = Key::F15;
						break;

					case VK_F16:
						data.KeyData.Key = Key::F16;
						break;

					case VK_F17:
						data.KeyData.Key = Key::F17;
						break;

					case VK_F18:
						data.KeyData.Key = Key::F18;
						break;

					case VK_F19:
						data.KeyData.Key = Key::F19;
						break;

					case VK_F20:
						data.KeyData.Key = Key::F20;
						break;

					case VK_F21:
						data.KeyData.Key = Key::F21;
						break;

					case VK_F22:
						data.KeyData.Key = Key::F22;
						break;

					case VK_F23:
						data.KeyData.Key = Key::F23;
						break;

					case VK_F24:
						data.KeyData.Key = Key::F24;
						break;

					case VK_NUMLOCK:
						data.KeyData.Key = Key::NumLock;
						break;

					case VK_SCROLL:
						data.KeyData.Key = Key::ScrollLock;
						break;

					case VK_LSHIFT:
						data.KeyData.Key = Key::LeftShift;
						break;

					case VK_RSHIFT:
						data.KeyData.Key = Key::RightShift;
						break;

					case VK_LCONTROL:
						data.KeyData.Key = Key::LeftControl;
						break;

					case VK_RCONTROL:
						data.KeyData.Key = Key::RightControl;
						break;

					case VK_LMENU:
						data.KeyData.Key = Key::LeftAlt;
						break;

					case VK_RMENU:
						data.KeyData.Key = Key::RightAlt;
						break;
				}

				EventSystem::Dispatch(EventType::KeyPressed, data);
				return 0;

			case WM_KEYUP:
			case WM_SYSKEYUP:
				switch (wParam)
				{
				case VK_BACK:
					data.KeyData.Key = Key::Backspace;
					break;

				case VK_TAB:
					data.KeyData.Key = Key::Tab;
					break;

				case VK_RETURN:
					data.KeyData.Key = Key::Enter;
					break;

				case VK_SHIFT:
					data.KeyData.Key = Key::Shift;
					break;

				case VK_CONTROL:
					data.KeyData.Key = Key::Control;
					break;

				case VK_MENU:
					data.KeyData.Key = Key::Alt;
					break;

				case VK_CAPITAL:
					data.KeyData.Key = Key::CapsLock;
					break;

				case VK_ESCAPE:
					data.KeyData.Key = Key::Escape;
					break;

				case VK_SPACE:
					data.KeyData.Key = Key::Spacebar;
					break;

				case VK_PRIOR:
					data.KeyData.Key = Key::PageUp;
					break;

				case VK_NEXT:
					data.KeyData.Key = Key::PageDown;
					break;

				case VK_END:
					data.KeyData.Key = Key::End;
					break;

				case VK_HOME:
					data.KeyData.Key = Key::Home;
					break;

				case VK_LEFT:
					data.KeyData.Key = Key::LeftArrow;
					break;

				case VK_UP:
					data.KeyData.Key = Key::UpArrow;
					break;

				case VK_RIGHT:
					data.KeyData.Key = Key::RightArrow;
					break;

				case VK_DOWN:
					data.KeyData.Key = Key::DownArrow;
					break;

				case VK_INSERT:
					data.KeyData.Key = Key::Insert;
					break;

				case VK_DELETE:
					data.KeyData.Key = Key::Delete;
					break;

				case 0x30:
					data.KeyData.Key = Key::Zero;
					break;

				case 0x31:
					data.KeyData.Key = Key::One;
					break;

				case 0x32:
					data.KeyData.Key = Key::Two;
					break;

				case 0x33:
					data.KeyData.Key = Key::Three;
					break;

				case 0x34:
					data.KeyData.Key = Key::Four;
					break;

				case 0x35:
					data.KeyData.Key = Key::Five;
					break;

				case 0x36:
					data.KeyData.Key = Key::Six;
					break;

				case 0x37:
					data.KeyData.Key = Key::Seven;
					break;

				case 0x38:
					data.KeyData.Key = Key::Eight;
					break;

				case 0x39:
					data.KeyData.Key = Key::Nine;
					break;

				case 0x41:
					data.KeyData.Key = Key::A;
					break;

				case 0x42:
					data.KeyData.Key = Key::B;
					break;

				case 0x43:
					data.KeyData.Key = Key::C;
					break;

				case 0x44:
					data.KeyData.Key = Key::D;
					break;

				case 0x45:
					data.KeyData.Key = Key::E;
					break;

				case 0x46:
					data.KeyData.Key = Key::F;
					break;

				case 0x47:
					data.KeyData.Key = Key::G;
					break;

				case 0x48:
					data.KeyData.Key = Key::H;
					break;

				case 0x49:
					data.KeyData.Key = Key::I;
					break;

				case 0x4A:
					data.KeyData.Key = Key::J;
					break;

				case 0x4B:
					data.KeyData.Key = Key::K;
					break;

				case 0x4C:
					data.KeyData.Key = Key::L;
					break;

				case 0x4D:
					data.KeyData.Key = Key::M;
					break;

				case 0x4E:
					data.KeyData.Key = Key::N;
					break;

				case 0x4F:
					data.KeyData.Key = Key::O;
					break;

				case 0x50:
					data.KeyData.Key = Key::P;
					break;

				case 0x51:
					data.KeyData.Key = Key::Q;
					break;

				case 0x52:
					data.KeyData.Key = Key::R;
					break;

				case 0x53:
					data.KeyData.Key = Key::S;
					break;

				case 0x54:
					data.KeyData.Key = Key::T;
					break;

				case 0x55:
					data.KeyData.Key = Key::U;
					break;

				case 0x56:
					data.KeyData.Key = Key::V;
					break;

				case 0x57:
					data.KeyData.Key = Key::W;
					break;

				case 0x58:
					data.KeyData.Key = Key::X;
					break;

				case 0x59:
					data.KeyData.Key = Key::Y;
					break;

				case 0x5A:
					data.KeyData.Key = Key::Z;
					break;

				case VK_LWIN:
					data.KeyData.Key = Key::LeftWindows;
					break;

				case VK_RWIN:
					data.KeyData.Key = Key::RightWindows;
					break;

				case VK_NUMPAD0:
					data.KeyData.Key = Key::Keypad0;
					break;

				case VK_NUMPAD1:
					data.KeyData.Key = Key::Keypad1;
					break;

				case VK_NUMPAD2:
					data.KeyData.Key = Key::Keypad2;
					break;

				case VK_NUMPAD3:
					data.KeyData.Key = Key::Keypad3;
					break;

				case VK_NUMPAD4:
					data.KeyData.Key = Key::Keypad4;
					break;

				case VK_NUMPAD5:
					data.KeyData.Key = Key::Keypad5;
					break;

				case VK_NUMPAD6:
					data.KeyData.Key = Key::Keypad6;
					break;

				case VK_NUMPAD7:
					data.KeyData.Key = Key::Keypad7;
					break;

				case VK_NUMPAD8:
					data.KeyData.Key = Key::Keypad8;
					break;

				case VK_NUMPAD9:
					data.KeyData.Key = Key::Keypad9;
					break;

				case VK_MULTIPLY:
					data.KeyData.Key = Key::Multiply;
					break;

				case VK_ADD:
					data.KeyData.Key = Key::Add;
					break;

				case VK_SUBTRACT:
					data.KeyData.Key = Key::Subtract;
					break;

				case VK_DIVIDE:
					data.KeyData.Key = Key::Divide;
					break;

				case VK_F1:
					data.KeyData.Key = Key::F1;
					break;

				case VK_F2:
					data.KeyData.Key = Key::F2;
					break;

				case VK_F3:
					data.KeyData.Key = Key::F3;
					break;

				case VK_F4:
					data.KeyData.Key = Key::F4;
					break;

				case VK_F5:
					data.KeyData.Key = Key::F5;
					break;

				case VK_F6:
					data.KeyData.Key = Key::F6;
					break;

				case VK_F7:
					data.KeyData.Key = Key::F7;
					break;

				case VK_F8:
					data.KeyData.Key = Key::F8;
					break;

				case VK_F9:
					data.KeyData.Key = Key::F9;
					break;

				case VK_F10:
					data.KeyData.Key = Key::F10;
					break;

				case VK_F11:
					data.KeyData.Key = Key::F11;
					break;

				case VK_F12:
					data.KeyData.Key = Key::F12;
					break;

				case VK_F13:
					data.KeyData.Key = Key::F13;
					break;

				case VK_F14:
					data.KeyData.Key = Key::F14;
					break;

				case VK_F15:
					data.KeyData.Key = Key::F15;
					break;

				case VK_F16:
					data.KeyData.Key = Key::F16;
					break;

				case VK_F17:
					data.KeyData.Key = Key::F17;
					break;

				case VK_F18:
					data.KeyData.Key = Key::F18;
					break;

				case VK_F19:
					data.KeyData.Key = Key::F19;
					break;

				case VK_F20:
					data.KeyData.Key = Key::F20;
					break;

				case VK_F21:
					data.KeyData.Key = Key::F21;
					break;

				case VK_F22:
					data.KeyData.Key = Key::F22;
					break;

				case VK_F23:
					data.KeyData.Key = Key::F23;
					break;

				case VK_F24:
					data.KeyData.Key = Key::F24;
					break;

				case VK_NUMLOCK:
					data.KeyData.Key = Key::NumLock;
					break;

				case VK_SCROLL:
					data.KeyData.Key = Key::ScrollLock;
					break;

				case VK_LSHIFT:
					data.KeyData.Key = Key::LeftShift;
					break;

				case VK_RSHIFT:
					data.KeyData.Key = Key::RightShift;
					break;

				case VK_LCONTROL:
					data.KeyData.Key = Key::LeftControl;
					break;

				case VK_RCONTROL:
					data.KeyData.Key = Key::RightControl;
					break;

				case VK_LMENU:
					data.KeyData.Key = Key::LeftAlt;
					break;

				case VK_RMENU:
					data.KeyData.Key = Key::RightAlt;
					break;
				}

				EventSystem::Dispatch(EventType::KeyReleased, data);
				return 0;

			case WM_LBUTTONDOWN:
			case WM_MBUTTONDOWN:
			case WM_RBUTTONDOWN:
				switch (wParam)
				{
					case MK_LBUTTON:
						data.MouseButtonData.MouseButton = MouseButton::LeftMouseButton;
						break;

					case MK_MBUTTON:
						data.MouseButtonData.MouseButton = MouseButton::MiddleMouseButton;
						break;

					case MK_RBUTTON:
						data.MouseButtonData.MouseButton = MouseButton::RightMouseButton;
						break;
				}

				EventSystem::Dispatch(EventType::MouseButtonPressed, data);
				return 0;

			case WM_LBUTTONUP:
			case WM_MBUTTONUP:
			case WM_RBUTTONUP:
				switch (wParam)
				{
				case MK_LBUTTON:
					data.MouseButtonData.MouseButton = MouseButton::LeftMouseButton;
					break;

				case MK_MBUTTON:
					data.MouseButtonData.MouseButton = MouseButton::MiddleMouseButton;
					break;

				case MK_RBUTTON:
					data.MouseButtonData.MouseButton = MouseButton::RightMouseButton;
					break;
				}

				EventSystem::Dispatch(EventType::MouseButtonReleased, data);
				return 0;

			case WM_MOUSEMOVE:
				UINT x = GET_X_LPARAM(lParam);
				UINT y = GET_Y_LPARAM(lParam);
				data.MouseMovedData.X = x;
				data.MouseMovedData.Y = y;
				EventSystem::Dispatch(EventType::MouseMoved, data);
				return 0;
		}

		return DefWindowProcA(hwnd, msg, wParam, lParam);
	}
}

// --- Private static members ---
// https://stackoverflow.com/questions/185844/how-to-initialize-private-static-data-members-in-a-header-file
	// https://stackoverflow.com/questions/70054587/why-c-static-data-members-are-needed-to-define-but-non-static-data-members-do