#pragma once

#include "CameraController.h"

class FPSCameraController : public CameraController 
{
public:
	explicit FPSCameraController(Camera& camera);

	void ProcessKeyboard(CameraMovement direction, float delta_time) override;
	void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrain_pitch = true) override;
	void ProcessMouseScroll(float yoffset) override;

	void SetSpeed(float speed);
	float Speed() const;

private:
	float m_movement_speed = 5.0f;
	float m_mouse_sensitivity = 0.1f;
};
