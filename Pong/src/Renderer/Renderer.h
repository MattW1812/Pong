#pragma once

#include "Common.h"

#include "VertexArray.h"
#include "Shader.h"

namespace Pong
{
	struct RenderData
	{
		const std::shared_ptr<VertexArray>& VertexArray;
		const std::shared_ptr<Shader>& Shader;
	};

	class Renderer
	{
	public:
		static bool BeginFrame();
		static void EndFrame();

		// TODO: Change/Make better
		static void Draw(uint32_t indicesCount);

	private:
		static std::vector<RenderData> s_RenderData;
	};
}