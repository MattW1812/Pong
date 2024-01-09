#include "Application.h"

#include "Platform.h"

#include "Renderer/Renderer.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// TODO: Remove
#include <GL/glew.h>

namespace Pong
{
	Application::Application()
	{
		Platform::Init();

		m_Surface = Platform::CreateSurface({ "Pong", m_SurfaceWidth, m_SurfaceHeight });

		Platform::SetEventCallback(OnEvent);

		m_VAO = std::make_shared<VertexArray>();

		float vertices[] = {
			// X       Y      LX     LY
			 0.5f,   0.5f,   1.0f,  1.0f,  // TR
			 0.5f,  -0.5f,   1.0f, -1.0f,  // BR
			-0.5f,  -0.5f,  -1.0f, -1.0f,  // BL
			-0.5f,   0.5f,  -1.0f,  1.0f   // TL
		};

		m_VBO = std::make_shared<VertexBuffer>(sizeof(vertices), vertices);
		//m_PaddleVBO->SetLayout(VertexBuffer::Layout(BufferElementType::Float2, "a_Position"}));
		m_VAO->SetVertexBuffer(m_VBO);

		// TODO: Move to VertexArray
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (const void*)(2 * sizeof(float)));
		glEnableVertexAttribArray(1);

		uint32_t indices[] = {
			0, 1, 2,
			2, 3, 0
		};
		m_IBO = std::make_shared<IndexBuffer>(sizeof(indices) / sizeof(indices[0]), indices);
		m_VAO->SetIndexBuffer(m_IBO);

		// Paddles 
		const char* paddleVertexSrc = R"(
			#version 450 core

			layout (location = 0) in vec2 a_Position;

			uniform mat4 u_MVP;

			void main()
			{
				gl_Position = u_MVP * vec4(a_Position, 0.0, 1.0);
			}
		)";

		const char* paddleFragmentSrc = R"(
			#version 450 core

			out vec4 fragColor;

			void main()
			{
				fragColor = vec4(1.0);
			}
		)";

		// Ball
		const char* ballVertexSrc = R"(
			#version 450 core

			layout (location = 0) in vec2 a_WorldPosition;
			layout (location = 1) in vec2 a_LocalPosition;

			out vec2 v_LocalPosition;

			uniform mat4 u_MVP;

			void main()
			{
				gl_Position = u_MVP * vec4(a_WorldPosition, 0.0, 1.0);
				v_LocalPosition = a_LocalPosition;
			}
		)";

		const char* ballFragmentSrc = R"(
			#version 450 core

			in vec2 v_LocalPosition;

			out vec4 o_Color;

			void main()
			{
				// TODO: Make uniforms or vertex attributes 
				float u_Thickness = 1.0;
				float u_Fade = 0.001;

				float distance = 1.0 - length(v_LocalPosition);
				float alpha = smoothstep(0.0, u_Fade, distance);
				alpha *= smoothstep(u_Thickness + u_Fade, u_Thickness, distance);

				//o_Color = vec4(alpha);  // Makes cirlce
				//o_Color = vec4(1.0, 1.0, 1.0, alpha);  // Makes square
				o_Color = vec4(1.0);  // Makes square
				o_Color.a *= alpha;  // Makes square
			}
		)";

		m_PaddleShader = std::make_shared<Shader>(paddleVertexSrc, paddleFragmentSrc);
		m_BallShader = std::make_shared<Shader>(ballVertexSrc, ballFragmentSrc);

		m_Camera = std::make_shared<Camera>(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
	}

	Application::~Application()
	{

	}

	void Application::Run()
	{
		glm::mat4 mvp = glm::mat4(1.0f);

		while (m_IsRunning)
		{
			float time = Platform::GetTime();
			m_DeltaTime = time - m_LastFrameTime;
			m_LastFrameTime = time;

			Platform::PollEvents();

			m_LeftPaddlePosition.y += m_PaddleSpeed * m_DeltaTime;
			printf("%f\n", m_DeltaTime);
			m_RightPaddlePosition.y -= m_PaddleSpeed * m_DeltaTime;
			printf("%f\n", m_DeltaTime);

			//printf("Left.y %f\n", m_LeftPaddlePosition.y);
			//printf("Right.y %f\n", m_RightPaddlePosition.y);

			if (m_LeftPaddlePosition.y > 0.8125)
			{
				m_LeftPaddlePosition.y = 0.8125;
				m_RightPaddlePosition.y = -0.8125;
				m_PaddleSpeed = -m_PaddleSpeed;
			}

			if (m_LeftPaddlePosition.y < -0.8125)
			{
				m_LeftPaddlePosition.y = -0.8125;
				m_RightPaddlePosition.y = 0.8125;
				m_PaddleSpeed = -m_PaddleSpeed;
			}

			if (Renderer::BeginFrame())
			{
				m_VAO->Bind();

				m_PaddleShader->Bind();
				mvp = m_Camera->GetViewProjectionMatrix() * glm::translate(glm::mat4(1.0f), m_LeftPaddlePosition) * glm::scale(glm::mat4(1.0f), m_PaddleScale);
				m_PaddleShader->UploadUniformMat4("u_MVP", mvp);
				Renderer::Draw(m_IBO->GetCount());

				mvp = m_Camera->GetViewProjectionMatrix() * glm::translate(glm::mat4(1.0f), m_RightPaddlePosition) * glm::scale(glm::mat4(1.0f), m_PaddleScale);
				m_PaddleShader->UploadUniformMat4("u_MVP", mvp);
				Renderer::Draw(m_IBO->GetCount());

				m_BallShader->Bind();
				mvp = m_Camera->GetViewProjectionMatrix() * glm::translate(glm::mat4(1.0f), m_BallPosition) * glm::scale(glm::mat4(1.0f), m_BallScale);
				m_BallShader->UploadUniformMat4("u_MVP", mvp);
				Renderer::Draw(m_IBO->GetCount());

				Renderer::EndFrame();

				// TODO: Proabably abstract Window and Application class so this call can be made from Renderer
				m_Surface->Present();

			}
		}
	}
}