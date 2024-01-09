#pragma once

#include "Common.h"

#include <glm/glm.hpp>

namespace Pong
{
	class Shader
	{
	public:
		Shader(const char* vertexSrc, const char* fragmentSrc);
		~Shader();

		void Bind() const;

		void UploadUniformMat4(const char* name, const glm::mat4 value);

	private:
		uint32_t m_ID = NULL;

	};
}