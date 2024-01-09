#include "Shader.h"

#include <GL/glew.h>

#include <glm/gtc/type_ptr.hpp>

namespace Pong
{
	Shader::Shader(const char* vertexSrc, const char* fragmentSrc)
	{

		// Compile vertex shader
		int32_t vertexShader = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShader, 1, &vertexSrc, nullptr);
		glCompileShader(vertexShader);

		// Check the vertex shader was compiled successfully
		int32_t isCompiled = NULL;
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &isCompiled);
		if (isCompiled == GL_FALSE)
		{
			int32_t messageLength = 0;
			glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &messageLength);

			std::vector<char> message(messageLength);
			glGetShaderInfoLog(vertexShader, messageLength, &messageLength, &message[0]);

			fprintf(stderr, "Vertex shader compilation failed: %s", message.data());

			glDeleteShader(vertexShader);
			return;
		}

		// Compile fragment/pixel shader
		int32_t fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, 1, &fragmentSrc, nullptr);
		glCompileShader(fragmentShader);

		// Check the fragment shader was compiled successfully
		isCompiled = NULL;
		glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &isCompiled);
		if (isCompiled == GL_FALSE)
		{
			int32_t messageLength = 0;
			glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &messageLength);

			std::vector<char> message(messageLength);
			glGetShaderInfoLog(fragmentShader, messageLength, &messageLength, &message[0]);

			fprintf(stderr, "Fragment shader compilation failed: %s", message.data());

			glDeleteShader(fragmentShader);
			return;
		}

		// Create and link shader program
		m_ID = glCreateProgram();

		glAttachShader(m_ID, vertexShader);
		glAttachShader(m_ID, fragmentShader);

		glLinkProgram(m_ID);

		// Check if the shader program linked successfully
		int32_t isLinked = NULL;
		glGetProgramiv(m_ID, GL_LINK_STATUS, &isLinked);
		if (isLinked == GL_FALSE)
		{
			int32_t messageLength = 0;
			glGetProgramiv(m_ID, GL_INFO_LOG_LENGTH, &messageLength);

			std::vector<char> message(messageLength);
			glGetProgramInfoLog(m_ID, messageLength, &messageLength, &message[0]);

			fprintf(stderr, "Fragment shader compilation failed: %s", message.data());

			glDeleteProgram(m_ID);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			return;
		}

		// After linking shaders are not needed anymore
		glDetachShader(m_ID, vertexShader);
		glDetachShader(m_ID, fragmentShader);

		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
	}

	Shader::~Shader()
	{
		glDeleteProgram(m_ID);
	}

	void Shader::Bind() const
	{
		glUseProgram(m_ID);
	}

	void Shader::UploadUniformMat4(const char* name, const glm::mat4 value)
	{
		int32_t location = glGetUniformLocation(m_ID, name);
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}
}