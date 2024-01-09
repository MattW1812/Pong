#pragma once

#include "Common.h"

namespace Pong
{
	struct SurfaceProperties
	{
		const char* Title;
		uint32_t Width;
		uint32_t Height;
	};

	// Abstract class / Interface to be defined per platform
	// Surface = Window, Surface is more cross-platform as mobile devices generally dont have windows they have surfaces
	class Surface
	{
	public:
		virtual ~Surface() = default;

		// Should be a GraphicsContext func but as our Surface holds the GraphicsContext were just gonna make it the Surfaces responsibility
		virtual void Present() const = 0;

		inline virtual uint32_t GetWidth() const = 0;
		inline virtual uint32_t GetHeight() const = 0;
	};
}