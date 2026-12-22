#pragma once

#include <glad/glad.h>

#include "Camera.h"

enum CameraMovement
{
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT,
	SHIFT
};

class CameraController 
{
public:
	explicit CameraController(Camera& camera) : m_camera(camera)
	{}

	virtual ~CameraController() = default;

	virtual void ProcessKeyboard(CameraMovement direction, float delta_time) = 0;
	virtual void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrain_pitch = true) = 0;
	virtual void ProcessMouseScroll(float yoffset) = 0;
protected:
	Camera& m_camera;
};
