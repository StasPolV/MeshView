#include "SceneObject.h"

SceneObject::SceneObject(const std::string& name, std::shared_ptr<Model> model, const Transform& transform)
	: m_name(name), m_model(std::move(model)), m_transform(transform)
{
	m_id = 0;
}

void SceneObject::SetId(uint32_t id) 
{
	m_id = id;
}

void SceneObject::SetTransform(const Transform& t) 
{
	m_transform = t;
}

void SceneObject::SetName(const std::string& name) 
{
	m_name = name;
}

uint32_t SceneObject::Id() const 
{
	return m_id;
}

bool SceneObject::IsVisible() const
{
	return m_visible;
}

Transform SceneObject::GetTransform() const 
{
	return m_transform;
}

std::shared_ptr<Model> SceneObject::GetModel() const
{
	return m_model;
}

std::string_view SceneObject::GetName() const 
{
	return m_name;
}

ObjectType SceneObject::GetType() const 
{
	return ObjectType::Mesh;
}
