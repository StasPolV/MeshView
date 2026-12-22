#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

const float YAW = -90.0f;
const float PITCH = 0.0f;
const float ZOOM = 45.0f;

class Camera 
{
public:
	Camera(const glm::vec3& position, const glm::vec3& up = glm::vec3(0, 1, 0), float yaw = YAW, float pitch = PITCH);

	glm::mat4 GetViewMatrix() const;

	float Zoom() const;
	glm::vec3 Position() const;
	glm::vec3 Front() const;
	glm::vec3 Right() const;
	float Yaw() const;
	float Pitch() const;

	void SetPosition(const glm::vec3& position);
	void SetYaw(float yaw);
	void SetPitch(float pitch);
	void SetZoom(float zoom);

	void UpdateCameraVectors();
private:

	glm::vec3 m_position;
	glm::vec3 m_up;
	glm::vec3 m_front;
	glm::vec3 m_right;
	glm::vec3 m_world_up;

	float m_yaw;
	float m_pitch;
	float m_zoom;
};
