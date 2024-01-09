#include "VertexArray.h"

#include <GL/glew.h>

namespace Pong
{
	VertexArray::VertexArray()
	{
		glGenVertexArrays(1, &m_ID);
		Bind();
	}

	VertexArray::~VertexArray()
	{
		glDeleteVertexArrays(1, &m_ID);
	}

	void VertexArray::Bind() const
	{
		glBindVertexArray(m_ID);
	}

	void VertexArray::SetVertexBuffer(const std::shared_ptr<VertexBuffer> vertexBuffer)
	{
		Bind();
		vertexBuffer->Bind();
		m_VertexBuffer = vertexBuffer;
	}

	void VertexArray::SetIndexBuffer(const std::shared_ptr<IndexBuffer> indexBuffer)
	{
		Bind();
		indexBuffer->Bind();
		m_IndexBuffer = indexBuffer;
	}
}