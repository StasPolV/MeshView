#include "FPSCameraController.h"

#include <algorithm>

FPSCameraController::FPSCameraController(Camera& camera) : CameraController(camera) 
{

}

void FPSCameraController::ProcessKeyboard(CameraMovement direction, float delta_time)
{
	float velocity = m_movement_speed * delta_time;
	if (direction == CameraMovement::FORWARD) 
	{
		m_camera.SetPosition(m_camera.Position() + (m_camera.Front() * velocity));
	}
	else if (direction == CameraMovement::BACKWARD) 
	{
		m_camera.SetPosition(m_camera.Position() - (m_camera.Front() * velocity));
	}
	else if (direction == CameraMovement::RIGHT) 
	{
		m_camera.SetPosition(m_camera.Position() + (m_camera.Right() * velocity));
	}
	else if (direction == CameraMovement::LEFT) 
	{
		m_camera.SetPosition(m_camera.Position() - (m_camera.Right() * velocity));
	}
}

void FPSCameraController::SetSpeed(float speed) 
{
	m_movement_speed = std::clamp(speed, 2.5f, 5.0f);
}

float FPSCameraController::Speed() const 
{
	return m_movement_speed;
}

void FPSCameraController::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrain_pitch) 
{
	xoffset *= m_mouse_sensitivity;
	yoffset *= m_mouse_sensitivity;

	m_camera.SetYaw(m_camera.Yaw() + xoffset);
	m_camera.SetPitch(m_camera.Pitch() + yoffset);

	if (constrain_pitch) 
	{
		if (m_camera.Pitch() > 89.0f) 
		{
			m_camera.SetPitch(89.0f);
		}

		if (m_camera.Pitch() < -89.0f) 
		{
			m_camera.SetPitch(-89.0f);
		}
	}

	m_camera.UpdateCameraVectors();
}

void FPSCameraController::ProcessMouseScroll(float yoffset) 
{
	m_camera.SetZoom(m_camera.Zoom() - yoffset);
	if (m_camera.Zoom() < 1.0f) 
	{
		m_camera.SetZoom(1.0f);
	}
	if (m_camera.Zoom() > 45.0f) 
	{
		m_camera.SetZoom(45.0f);
	}
}
