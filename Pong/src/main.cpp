#include "Platform.h"
#include "EventSystem.h"
#include "Window.h"

using namespace Pong;

static bool isRunning = true;

bool OnWindowCloseEvent(EventData data)
{
	isRunning = false;
	return false;
}

bool OnMouseMovedEvent(EventData data)
{
	printf("X: %i, Y: %i\n", data.MouseMovedData.X, data.MouseMovedData.Y);
	return false;
}

int main(void)
{
	if (Window::Create())
	{
		EventSystem::Listen(EventType::WindowClose, OnWindowCloseEvent);
		EventSystem::Listen(EventType::MouseMoved, OnMouseMovedEvent);

		while (isRunning)
			Platform::PollEvents();

		EventSystem::StopListening(EventType::MouseMoved, OnMouseMovedEvent);
		EventSystem::StopListening(EventType::WindowClose, OnWindowCloseEvent);

		Window::Destory();
	}
	else
		return -1;
}