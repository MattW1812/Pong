#pragma once

#include "Common.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"

namespace Pong
{
	class VertexArray
	{
	public:
		VertexArray();
		~VertexArray();

		void Bind() const;

		void SetVertexBuffer(const std::shared_ptr<VertexBuffer> vertexBuffer);
		void SetIndexBuffer(const std::shared_ptr<IndexBuffer> indexBuffer);
		inline const std::shared_ptr<IndexBuffer>& GetIndexBuffer() { return m_IndexBuffer;  }

	private:
		uint32_t m_ID = NULL;
		std::shared_ptr<VertexBuffer> m_VertexBuffer;
		std::shared_ptr<IndexBuffer> m_IndexBuffer;
	};
}