#pragma once

#include "Common.h"

#include "Surface.h"

#include "Event.h"

#include "Renderer/VertexArray.h"
#include "Renderer/Shader.h"
#include "Renderer/Camera.h"

#include <glm/glm.hpp>

namespace Pong
{
	class Application
	{
	public:
		Application();
		~Application();

		void Run();

		bool OnEvent(Event event);
	private:
		bool m_IsRunning = true;
		float m_LastFrameTime = 0.0f;
		float m_DeltaTime = 0.0f;

		const uint32_t m_SurfaceWidth = 640;
		const uint32_t m_SurfaceHeight = 640;
		std::unique_ptr<Surface> m_Surface;

		std::shared_ptr<VertexArray> m_VAO;
		std::shared_ptr<VertexBuffer> m_VBO;
		std::shared_ptr<IndexBuffer> m_IBO;

		std::shared_ptr<Shader> m_PaddleShader;
		std::shared_ptr<Shader> m_BallShader;

		std::shared_ptr<Camera> m_Camera;

		glm::vec3 m_LeftPaddlePosition  = { -0.975f,  0.0f,  0.0f };
		glm::vec3 m_RightPaddlePosition = {  0.975f,  0.0f,  0.0f };

		glm::vec3 m_BallPosition = { 0.0, 0.0f, 0.0f };

		const glm::vec3 m_PaddleScale = { 0.05f, 0.375f, 0.1f };  // Paddles are 16x120 pixels at 640x640 resolution
		const glm::vec3 m_BallScale = { 0.1f, 0.1f, 0.1f };  // Ball is 32x32 pixels at 640x640 resolution

		float m_PaddleSpeed = 0.001f;
		float m_BallSpeed = 0.01f;
	};
}