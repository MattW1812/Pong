#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace Pong
{
	Camera::Camera(float FOV, float aspectRatio, float near, float far)
		:m_Type(Type::Perspective),
		m_Position(glm::vec3(0.0f, 0.0f, 0.0f)),
		m_ForwardDirection(glm::vec3(0.0f, 0.0f, -1.0f)),
		m_UpDirection(glm::vec3(0.0f, 1.0f, 0.0f))
	{
		m_ProjectionMatrix = glm::perspective(FOV, aspectRatio, near, far);
		CalculateViewMatrix();
	}

	Camera::Camera(float left, float right, float bottom, float top, float near, float far)
		:m_Type(Type::Orthographic),
		m_Position(glm::vec3(0.0f, 0.0f, 0.0f)),
		m_ForwardDirection(glm::vec3(0.0f, 0.0f, -1.0f)),
		m_UpDirection(glm::vec3(0.0f, 1.0f, 0.0f))
	{
		m_ProjectionMatrix = glm::ortho(left, right, bottom, top, near, far);
		CalculateViewMatrix();
	}

	void Camera::SetPosition(const glm::vec3& position)
	{
		m_Position = position;
		CalculateViewMatrix();
	}

	void Camera::CalculateViewMatrix()
	{
		m_ViewMatrix = glm::lookAt(
			m_Position,
			m_Position + m_ForwardDirection,
			m_UpDirection
		);
		m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
	}
}