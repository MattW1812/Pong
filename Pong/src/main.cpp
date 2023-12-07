#include "Window.h"

#include <iostream>

using namespace Pong;

int main(void)
{
	if (Window::Create())
	{
		while (true)
			Window::PollEvents();

		Window::Destory();
	}
}
