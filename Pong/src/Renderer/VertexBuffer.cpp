#include "VertexBuffer.h"

#include <GL/glew.h>

namespace Pong
{
	VertexBuffer::VertexBuffer(uint64_t size)
	{
		glGenBuffers(1, &m_ID);
		Bind();
		glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
	}

	VertexBuffer::VertexBuffer(uint64_t size, float* vertices)
	{
		glGenBuffers(1, &m_ID);
		Bind();
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
	}

	VertexBuffer::~VertexBuffer()
	{
		glDeleteBuffers(1, &m_ID);
	}

	void VertexBuffer::Bind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, m_ID);
	}

	void VertexBuffer::SetData(uint64_t size, float* vertices)
	{
		Bind();
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_DYNAMIC_DRAW);
	}
}