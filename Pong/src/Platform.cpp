#include "Platform.h"

#include "EventSystem.h"

namespace Pong
{
	void Platform::PollEvents()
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

// --- PeekMessage vs GetMessage ---
// GetMessage and PeekMessage do two different things.
// GetMessage gets the message at the top of the queue or waits until there is one to get.
// PeekMessage with PM_REMOVE option looks to see if there is a message if there is, it gets it otherwise it re,se.
// We use PeekMessage with PM_REMOVE option so we don't sit and wait around for a message to appear.
// We also don't PeekMessage first and then GetMessage if PeekMessage is true because using PeekMessage with PM_REMOVE option is one 
// function call and therefore faster :).
// We pass NULL so we get all messages on the thread rather than the one just for our window because WM_QUIT does not have a specific window
// so we pass NULL so we can still get that message
// https://www.gamedev.net/forums/topic/580218-peekmessage-and-getmessage-not-quitting-the-message-loop/