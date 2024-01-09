#pragma once

#include "Common.h"

#include <glm/glm.hpp>

namespace Pong
{
	class VertexBuffer
	{
	public:
		VertexBuffer(uint64_t size);
		VertexBuffer(uint64_t size, float* vertices);
		~VertexBuffer();

		void Bind() const;

		void SetData(uint64_t size, float* vertices);

	private:
		uint32_t m_ID = NULL;
	};
}