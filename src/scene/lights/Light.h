#pragma once

#include <glm/glm.hpp>

#include "../SceneObject.h"

struct Light : public SceneObject
{
	Light(const std::string& name, std::shared_ptr<Model> model = nullptr, const Transform& transform = {})
		: SceneObject(name, std::move(model), transform) 
	{
	}

	ObjectType GetType() const override = 0;

	glm::vec3 ambient{ 0.2f };
	glm::vec3 diffuse{ 0.8f };
	glm::vec3 specular{ 1.0f };
};
