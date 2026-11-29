#include "SceneObject.h"

SceneObject::SceneObject(const std::string& name, std::shared_ptr<Model> model)
	: m_name(name), m_model(std::move(model))
{
	m_id = 0; // TODO: Delegate assignment to the Scene class
}

void SceneObject::SetId(uint32_t id) 
{
	m_id = id;
}

uint32_t SceneObject::Id() const 
{
	return m_id;
}