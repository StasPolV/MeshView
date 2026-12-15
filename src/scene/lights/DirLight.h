#pragma once

#include <glm/glm.hpp>
#include "Light.h"

struct DirLight final : public Light
{
	DirLight(const std::string& name = "DirLight", std::shared_ptr<Model> model = nullptr, const Transform& transform = {})
		: Light(name, std::move(model), transform)
	{
	}
	
	ObjectType GetType() const override { return ObjectType::DirectionalLight; }

	glm::vec3 direction{ -0.2f, -1.0f, -0.3f };
};
