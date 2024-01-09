#pragma once

#include "Common.h"

namespace Pong
{
	class IndexBuffer
	{
	public:
		IndexBuffer(uint32_t count);
		IndexBuffer(uint32_t count, uint32_t* indices);
		~IndexBuffer();

		void Bind() const;

		void SetData(uint32_t count, uint32_t* indices);

		inline uint32_t GetCount() const { return m_Count; }

	private:
		uint32_t m_ID = NULL;
		uint32_t m_Count = NULL;
	};
}

// Can also use uint16 for the data if we have less than 2^16 indices