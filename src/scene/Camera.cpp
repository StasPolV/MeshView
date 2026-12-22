#include "Camera.h"

#include <algorithm>

Camera::Camera(const glm::vec3& position, const glm::vec3& up, float yaw, float pitch)
	: m_position(position), m_world_up(up), m_yaw(yaw), m_pitch(pitch), 
	  m_zoom(ZOOM)
{
	UpdateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix() const 
{
	return glm::lookAt(m_position, m_position + m_front, m_up);
}

float Camera::Zoom() const
{
	return m_zoom;
}

glm::vec3 Camera::Position() const
{
	return m_position;
}

glm::vec3 Camera::Front() const
{
	return m_front;
}

glm::vec3 Camera::Right() const 
{
	return m_right;
}

float Camera::Yaw() const 
{
	return m_yaw;
}

float Camera::Pitch() const 
{
	return m_pitch;
}

void Camera::SetYaw(float yaw) 
{
	m_yaw = yaw;
}

void Camera::SetPitch(float pitch) 
{
	m_pitch = pitch;
}

void Camera::SetPosition(const glm::vec3& position)
{
	m_position = position;
}

void Camera::SetZoom(float zoom) 
{
	m_zoom = zoom;
}

void Camera::UpdateCameraVectors() 
{
	glm::vec3 front;
	front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
	front.y = sin(glm::radians(m_pitch));
	front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));

	m_front = front;
	m_right = glm::normalize(glm::cross(m_front, m_world_up));
	m_up = glm::normalize(glm::cross(m_right, m_front));
}
