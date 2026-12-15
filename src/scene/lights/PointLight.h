#pragma once

#include <glm/glm.hpp>
#include "Light.h"

struct PointLight final : public Light
{
	PointLight(const std::string& name = "PointLight", std::shared_ptr<Model> model = nullptr, const Transform& transform = {})
		: Light(name, std::move(model), transform)
	{
	}

	ObjectType GetType() const override { return ObjectType::PointLight; }

	float constant{ 1.0f };
	float linear{ 0.09f };
	float quadratic{ 0.032f };
};
