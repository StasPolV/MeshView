#pragma once

#include <cstdlib>
#include <string>
#include <memory>
#include "Transform.h"
#include "Model.h"
#include <string_view>

enum class ObjectType 
{
	Mesh,
	DirectionalLight,
	PointLight,
	SpotLight
};

class SceneObject 
{
public:
	SceneObject(const std::string& name, std::shared_ptr<Model> model, const Transform& transform = {});

	void SetTransform(const Transform& t);
	void SetId(uint32_t id);
	void SetName(const std::string& name);
	uint32_t Id() const;

	bool IsVisible() const;

	Transform GetTransform() const;
	std::shared_ptr<Model> GetModel() const;
	std::string_view GetName() const;

	virtual ~SceneObject() = default;
	virtual ObjectType GetType() const;

private:
	uint32_t m_id;
	std::string m_name;

	Transform m_transform;

	std::shared_ptr<Model> m_model;
	bool m_visible = true;
};
