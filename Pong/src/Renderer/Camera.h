#pragma once

#include "Common.h"

#include <glm/glm.hpp>

namespace Pong
{
	class Camera
	{
	public:
		enum class Type
		{
			Perspective,
			Orthographic
		};

	public:
		Camera(float FOV, float aspectRatio, float near, float far);  // Perspective
		Camera(float left, float right, float bottom, float top, float near, float far);  // Orthographic

		inline Type GetType() const { return m_Type; }
		
		inline const glm::mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }
		inline const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
		inline const glm::mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }

		inline const glm::vec3& GetPosition() const { return m_Position; }
		void SetPosition(const glm::vec3& positiion);
		

	private:
		void CalculateViewMatrix();

	private:
		Type m_Type;

		glm::mat4 m_ProjectionMatrix;
		glm::mat4 m_ViewMatrix;
		glm::mat4 m_ViewProjectionMatrix;

		glm::vec3 m_Position;
		glm::vec3 m_ForwardDirection;
		glm::vec3 m_UpDirection;
	};
}